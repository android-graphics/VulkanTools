/* Copyright (C) 2026 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "device_memory_report_perfetto.h"
#include "device_memory_report.h"
#include <array>
#include <atomic>
#include <map>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>

PERFETTO_TRACK_EVENT_STATIC_STORAGE();

namespace {

using perfetto::protos::pbzero::TracePacket;
using perfetto::protos::pbzero::VulkanMemoryEvent;

// Same clock as Perfetto's track events use by default.
#if defined(__APPLE__) || defined(_WIN32)
constexpr perfetto::protos::pbzero::BuiltinClock kTraceClock = perfetto::protos::pbzero::BUILTIN_CLOCK_MONOTONIC;
#else
constexpr perfetto::protos::pbzero::BuiltinClock kTraceClock = perfetto::protos::pbzero::BUILTIN_CLOCK_BOOTTIME;
#endif

// Bit i is set once the session-start replay for data source instance i has been emitted. Live
// events are only written to instances whose bit is set, so that an event racing with the start
// of a session is neither written before the replay nor duplicated by it. Set and tested with the
// DeviceMemoryReport lock held.
std::atomic<uint32_t> g_replayed_instances{0};

std::atomic<bool> g_event_hook_installed{false};

VulkanMemoryEventHook& EventHook() {
    static VulkanMemoryEventHook hook;
    return hook;
}

// Per-sequence interning state. Perfetto destroys and recreates it whenever the incremental state
// is cleared (e.g. every TraceConfig.incremental_state_config.clear_period_ms).
struct VulkanMemoryTrackerIncrementalState {
    bool was_cleared = true;
    uint64_t next_iid = 1;
    // Keys and string values share one iid space, as in InternedData.vulkan_memory_keys.
    std::map<std::string, uint64_t, std::less<>> iids;
};

// Per-sequence state that survives incremental state clears: the instance's config and the
// emitting process and thread.
struct VulkanMemoryTrackerTlsState {
    template <typename TraceContext>
    explicit VulkanMemoryTrackerTlsState(TraceContext&& ctx) {
        auto data_source = ctx.GetDataSourceLocked();
        if (data_source) {
            track_device_memory_usage = data_source->track_device_memory_usage();
            track_driver_memory_usage = data_source->track_driver_memory_usage();
        }
    }

    bool track_device_memory_usage = false;
    bool track_driver_memory_usage = false;
    uint32_t pid = static_cast<uint32_t>(perfetto::base::GetProcessId());
    int64_t tid = static_cast<int64_t>(perfetto::base::GetThreadId());
};

struct VulkanMemoryTrackerTraits : public perfetto::DefaultDataSourceTraits {
    using IncrementalStateType = VulkanMemoryTrackerIncrementalState;
    using TlsStateType = VulkanMemoryTrackerTlsState;
};

class VulkanMemoryTrackerDataSource
    : public perfetto::DataSource<VulkanMemoryTrackerDataSource, VulkanMemoryTrackerTraits> {
   public:
    // OnStart() takes the DeviceMemoryReport lock, which is held while emitting events; emitting can
    // take the data source lock (to create the per-thread state), so the callbacks must not run
    // under the data source lock.
    static constexpr bool kRequiresCallbacksUnderLock = false;

    void OnSetup(const SetupArgs& args) override {
        perfetto::protos::pbzero::VulkanMemoryConfig_Decoder config(args.config->vulkan_memory_config_raw());
        track_device_memory_usage_ = config.track_device_memory_usage();
        track_driver_memory_usage_ = config.track_driver_memory_usage();
        ClearVulkanMemoryReplayDoneForTesting(args.internal_instance_index);
    }

    void OnStart(const StartArgs& args) override {
        DeviceMemoryReport::Get().ReplayLiveAllocations(args.internal_instance_index);
    }

    void OnStop(const StopArgs& args) override { ClearVulkanMemoryReplayDoneForTesting(args.internal_instance_index); }

    bool track_device_memory_usage() const { return track_device_memory_usage_; }
    bool track_driver_memory_usage() const { return track_driver_memory_usage_; }

   private:
    bool track_device_memory_usage_ = false;
    bool track_driver_memory_usage_ = false;
};

void WriteVulkanMemoryEvent(VulkanMemoryTrackerDataSource::TraceContext& ctx, const VulkanMemoryEventData& event,
                            uint64_t timestamp) {
    const bool is_driver = event.source == VulkanMemoryEvent::SOURCE_DRIVER;
    const VulkanMemoryTrackerTlsState& tls = *ctx.GetCustomTlsState();
    if (is_driver ? !tls.track_driver_memory_usage : !tls.track_device_memory_usage) return;

    VulkanMemoryTrackerIncrementalState& state = *ctx.GetIncrementalState();

    // Intern every string the event refers to before starting the packet, so that the definitions
    // of strings new to this sequence go into the same packet's interned_data.
    struct NewString {
        uint64_t iid;
        std::string_view str;
    };
    std::array<NewString, 5> new_strings;
    size_t new_string_count = 0;
    auto intern = [&](std::string_view str) {
        auto it = state.iids.find(str);
        if (it != state.iids.end()) return it->second;
        const uint64_t iid = state.next_iid++;
        state.iids.emplace(std::string(str), iid);
        new_strings[new_string_count++] = {iid, str};
        return iid;
    };
    const bool is_binding =
        event.operation == VulkanMemoryEvent::OP_BIND || event.operation == VulkanMemoryEvent::OP_DESTROY_BOUND;
    const bool has_offset = is_binding && event.offset != 0;
    const uint64_t cluster_key = intern("cluster");
    const uint64_t cluster_value = intern(event.cluster != nullptr ? event.cluster : "unbound_memory");
    const uint64_t tid_key = intern("tid");
    const uint64_t offset_key = has_offset ? intern("offset") : 0;
    const uint64_t object_type_key = is_driver ? intern("object_type") : 0;

    auto packet = ctx.NewTracePacket();
    packet->set_timestamp(timestamp);
    packet->set_timestamp_clock_id(static_cast<uint32_t>(kTraceClock));
    if (state.was_cleared) {
        packet->set_sequence_flags(TracePacket::SEQ_INCREMENTAL_STATE_CLEARED);
        state.was_cleared = false;
    } else {
        packet->set_sequence_flags(TracePacket::SEQ_NEEDS_INCREMENTAL_STATE);
    }
    if (new_string_count > 0) {
        auto* interned_data = packet->set_interned_data();
        for (size_t i = 0; i < new_string_count; ++i) {
            auto* interned_string = interned_data->add_vulkan_memory_keys();
            interned_string->set_iid(new_strings[i].iid);
            interned_string->set_str(reinterpret_cast<const uint8_t*>(new_strings[i].str.data()), new_strings[i].str.size());
        }
    }

    auto* memory_event = packet->set_vulkan_memory_event();
    memory_event->set_source(event.source);
    memory_event->set_operation(event.operation);
    // Trace Processor reads the event's own timestamp, not the packet's.
    memory_event->set_timestamp(static_cast<int64_t>(timestamp));
    memory_event->set_pid(tls.pid);
    memory_event->set_device_memory(event.device_memory);
    memory_event->set_object_handle(event.object_handle);
    memory_event->set_memory_size(event.memory_size);

    auto* cluster = memory_event->add_annotations();
    cluster->set_key_iid(cluster_key);
    cluster->set_string_iid(cluster_value);
    if (has_offset) {
        auto* offset = memory_event->add_annotations();
        offset->set_key_iid(offset_key);
        offset->set_int_value(static_cast<int64_t>(event.offset));
    }
    if (is_driver) {
        auto* object_type = memory_event->add_annotations();
        object_type->set_key_iid(object_type_key);
        object_type->set_int_value(static_cast<int64_t>(event.object_type));
    }
    auto* tid = memory_event->add_annotations();
    tid->set_key_iid(tid_key);
    tid->set_int_value(tls.tid);
}

class DeviceMemoryReportSessionObserver : public perfetto::TrackEventSessionObserver {
public:
    DeviceMemoryReportSessionObserver() {
        // Touch the singleton during observer construction so DeviceMemoryReport
        // completes construction first and is destroyed after this observer unregisters.
        (void)DeviceMemoryReport::Get();
    }

    ~DeviceMemoryReportSessionObserver() override {
        perfetto::TrackEvent::RemoveSessionObserver(this);
    }

    void OnStart(const perfetto::DataSourceBase::StartArgs&) override {
        DeviceMemoryReport::Get().DumpCurrentCounters();
    }
};

}  // namespace

void InitializeDeviceMemoryReportPerfetto() {
    static std::once_flag init_flag;
    std::call_once(init_flag, []() {
        // Construct the singleton before registering the data source, so that it is destroyed after
        // the data source can no longer call into it.
        (void)DeviceMemoryReport::Get();
        static DeviceMemoryReportSessionObserver session_observer;
        perfetto::TracingInitArgs args;
        args.backends = perfetto::kSystemBackend;
        perfetto::Tracing::Initialize(args);
        perfetto::TrackEvent::Register();
        perfetto::TrackEvent::AddSessionObserver(&session_observer);

        perfetto::DataSourceDescriptor descriptor;
        descriptor.set_name(kVulkanMemoryTrackerDataSourceName);
        VulkanMemoryTrackerDataSource::Register(descriptor);

        if (TRACE_EVENT_CATEGORY_ENABLED("VulkanDeviceMemoryReport")) {
            DeviceMemoryReport::Get().DumpCurrentCounters();
        }
    });
}

uint64_t GetVulkanMemoryTraceTimeNs() {
    if constexpr (kTraceClock == perfetto::protos::pbzero::BUILTIN_CLOCK_BOOTTIME) {
        return static_cast<uint64_t>(perfetto::base::GetBootTimeNs().count());
    } else {
        return static_cast<uint64_t>(perfetto::base::GetWallTimeNs().count());
    }
}

void EmitVulkanMemoryEvent(const VulkanMemoryEventData& event, uint32_t instance_index) {
    uint64_t timestamp = event.timestamp;
    if (g_event_hook_installed.load(std::memory_order_relaxed)) {
        if (timestamp == 0) timestamp = GetVulkanMemoryTraceTimeNs();
        VulkanMemoryEventData stamped = event;
        stamped.timestamp = timestamp;
        EventHook()(stamped);
    }
    VulkanMemoryTrackerDataSource::Trace([&](VulkanMemoryTrackerDataSource::TraceContext ctx) {
        const uint32_t instance = ctx.instance_index();
        if (instance_index == kAllVulkanMemoryTrackerInstances) {
            if ((g_replayed_instances.load(std::memory_order_relaxed) & (1u << instance)) == 0) return;
        } else if (instance != instance_index) {
            return;
        }
        // Concurrent sessions get the same timestamp for the same event.
        if (timestamp == 0) timestamp = GetVulkanMemoryTraceTimeNs();
        WriteVulkanMemoryEvent(ctx, event, timestamp);
    });
}

void MarkVulkanMemoryReplayDone(uint32_t instance_index) {
    g_replayed_instances.fetch_or(1u << instance_index, std::memory_order_relaxed);
}

void ClearVulkanMemoryReplayDoneForTesting(uint32_t instance_index) {
    g_replayed_instances.fetch_and(~(1u << instance_index), std::memory_order_relaxed);
}

void SetVulkanMemoryEventHookForTesting(VulkanMemoryEventHook hook) {
    g_event_hook_installed.store(false, std::memory_order_relaxed);
    EventHook() = std::move(hook);
    g_event_hook_installed.store(static_cast<bool>(EventHook()), std::memory_order_relaxed);
}

perfetto::CounterTrack GetCounterTrack(std::string_view name) {
    static std::mutex tracks_mutex;
    // Declare track_names first so LIFO static destruction destroys tracks before the strings it views.
    static std::unordered_set<std::string> track_names;
    static std::unordered_map<std::string_view, perfetto::CounterTrack> tracks;
    std::lock_guard<std::mutex> lock(tracks_mutex);

    auto it = tracks.find(name);
    if (it != tracks.end()) {
        return it->second;
    }

    // CounterTrack captures ProcessTrack::Current().uuid at construction time; ensure tracing is
    // initialized before constructing the first track so it isn't parented to the null/global track.
    InitializeDeviceMemoryReportPerfetto();

    auto name_it = track_names.emplace(name).first;
    perfetto::CounterTrack track = perfetto::CounterTrack(perfetto::DynamicString(*name_it))
        .set_unit(perfetto::CounterTrack::Unit::UNIT_SIZE_BYTES);
    tracks.emplace(*name_it, track);
    return track;
}
