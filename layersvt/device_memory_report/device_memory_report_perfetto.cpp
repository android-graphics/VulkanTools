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
#include <condition_variable>
#include <deque>
#include <mutex>
#include <string_view>
#include <thread>
#include <utility>

namespace {

using perfetto::protos::pbzero::TracePacket;
using perfetto::protos::pbzero::VulkanMemoryEvent;

// Same clock as Perfetto's track events use by default.
#if defined(__APPLE__) || defined(_WIN32)
constexpr perfetto::protos::pbzero::BuiltinClock kTraceClock = perfetto::protos::pbzero::BUILTIN_CLOCK_MONOTONIC;
#else
constexpr perfetto::protos::pbzero::BuiltinClock kTraceClock = perfetto::protos::pbzero::BUILTIN_CLOCK_BOOTTIME;
#endif

constexpr uint32_t kMaxInstances = static_cast<uint32_t>(perfetto::internal::kMaxDataSourceInstances);
static_assert(kMaxInstances <= 32, "instance masks are 32-bit");

// Bit i is set while data source instance i is set up (from OnSetup to OnStop), and bit i of
// g_live_instances once its session-start replay has been queued (from MarkVulkanMemoryReplayDone
// to OnStop). They only let events that no instance can take skip the queue; which instance takes
// which event is decided on the emitter thread (see VulkanMemoryEventQueue).
std::atomic<uint32_t> g_setup_instances{0};
std::atomic<uint32_t> g_live_instances{0};

// The epoch of the instance set up in each slot. Every OnSetup takes a new epoch, so events queued
// for an instance can't be written to a later instance that reuses its slot.
std::array<std::atomic<uint64_t>, kMaxInstances> g_instance_epochs{};
std::atomic<uint64_t> g_next_epoch{0};

std::atomic<bool> g_event_hook_installed{false};

VulkanMemoryEventHook& EventHook() {
    static VulkanMemoryEventHook hook;
    return hook;
}

// Interning id of the "object_type" annotation key, the only string the events refer to.
constexpr uint64_t kObjectTypeKeyIid = 1;

// Per-sequence interning state. Perfetto destroys and recreates it whenever the incremental state
// is cleared (e.g. every TraceConfig.incremental_state_config.clear_period_ms).
struct VulkanMemoryTrackerIncrementalState {
    bool was_cleared = true;
    // Whether "object_type" has been interned on this sequence as kObjectTypeKeyIid.
    bool object_type_key_interned = false;
};

// Per-sequence state that survives incremental state clears: the instance's config and epoch,
// and the emitting process.
struct VulkanMemoryTrackerTlsState {
    template <typename TraceContext>
    explicit VulkanMemoryTrackerTlsState(TraceContext&& ctx) {
        auto data_source = ctx.GetDataSourceLocked();
        if (data_source) {
            track_device_memory_usage = data_source->track_device_memory_usage();
            track_driver_memory_usage = data_source->track_driver_memory_usage();
            epoch = data_source->epoch();
        }
    }

    bool track_device_memory_usage = false;
    bool track_driver_memory_usage = false;
    uint64_t epoch = 0;
    uint32_t pid = static_cast<uint32_t>(perfetto::base::GetProcessId());
};

struct VulkanMemoryTrackerTraits : public perfetto::DefaultDataSourceTraits {
    using IncrementalStateType = VulkanMemoryTrackerIncrementalState;
    using TlsStateType = VulkanMemoryTrackerTlsState;
};

class VulkanMemoryTrackerDataSource
    : public perfetto::DataSource<VulkanMemoryTrackerDataSource, VulkanMemoryTrackerTraits> {
   public:
    // OnStart() takes the DeviceMemoryReport lock, so the callbacks must not run under the data
    // source lock.
    static constexpr bool kRequiresCallbacksUnderLock = false;

    // Only the emitter thread writes (see VulkanMemoryEventQueue), never a Vulkan call or a thread
    // holding the DeviceMemoryReport lock, so it can wait for the service to free chunks rather than
    // drop: the session-start replay alone can fill the shared memory buffer.
    static constexpr perfetto::BufferExhaustedPolicy kBufferExhaustedPolicy = perfetto::BufferExhaustedPolicy::kStallThenDrop;

    void OnSetup(const SetupArgs& args) override;
    void OnStart(const StartArgs& args) override;
    void OnFlush(const FlushArgs& args) override;
    void OnStop(const StopArgs& args) override;

    bool track_device_memory_usage() const { return track_device_memory_usage_; }
    bool track_driver_memory_usage() const { return track_driver_memory_usage_; }
    uint64_t epoch() const { return epoch_.load(std::memory_order_acquire); }

   private:
    bool track_device_memory_usage_ = false;
    bool track_driver_memory_usage_ = false;
    std::atomic<uint64_t> epoch_{0};
};

void WriteVulkanMemoryEvent(VulkanMemoryTrackerDataSource::TraceContext& ctx, const VulkanMemoryEventData& event, uint32_t tid) {
    const uint64_t timestamp = event.timestamp;
    const bool is_driver = event.source == VulkanMemoryEvent::SOURCE_DRIVER;
    const VulkanMemoryTrackerTlsState& tls = *ctx.GetCustomTlsState();
    if (is_driver ? !tls.track_driver_memory_usage : !tls.track_device_memory_usage) return;

    VulkanMemoryTrackerIncrementalState& state = *ctx.GetIncrementalState();

    // Intern the "object_type" key before starting the packet, so that its definition, if new to
    // this sequence, goes into the same packet's interned_data.
    const bool intern_object_type = is_driver && !state.object_type_key_interned;
    if (intern_object_type) state.object_type_key_interned = true;
    const bool is_binding =
        event.operation == VulkanMemoryEvent::OP_BIND || event.operation == VulkanMemoryEvent::OP_DESTROY_BOUND;
    const bool has_offset = is_binding && event.offset != 0;

    auto packet = ctx.NewTracePacket();
    packet->set_timestamp(timestamp);
    packet->set_timestamp_clock_id(static_cast<uint32_t>(kTraceClock));
    if (state.was_cleared) {
        packet->set_sequence_flags(TracePacket::SEQ_INCREMENTAL_STATE_CLEARED);
        state.was_cleared = false;
    } else {
        packet->set_sequence_flags(TracePacket::SEQ_NEEDS_INCREMENTAL_STATE);
    }
    if (intern_object_type) {
        auto* interned_data = packet->set_interned_data();
        auto* interned_string = interned_data->add_vulkan_memory_keys();
        interned_string->set_iid(kObjectTypeKeyIid);
        constexpr std::string_view kObjectType = "object_type";
        interned_string->set_str(reinterpret_cast<const uint8_t*>(kObjectType.data()), kObjectType.size());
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
    if (has_offset) {
        memory_event->set_offset(event.offset);
    }
    if (tid > 0) {
        memory_event->set_tid(tid);
    }
    if (event.source == VulkanMemoryEvent::SOURCE_DEVICE_MEMORY && event.operation == VulkanMemoryEvent::OP_CREATE &&
        event.memory_property_flags != 0) {
        memory_event->set_memory_property_flags(event.memory_property_flags);
    }
    if (event.usage_flags.has_value()) {
        memory_event->set_usage_flags(*event.usage_flags);
    }

    if (is_driver) {
        auto* object_type = memory_event->add_annotations();
        object_type->set_key_iid(kObjectTypeKeyIid);
        object_type->set_int_value(static_cast<int64_t>(event.object_type));
    }
}

// One piece of work for the emitter thread.
struct QueuedItem {
    enum class Kind {
        kEvent,         // Write `event` (to `instance_index`, or to every instance whose replay is done).
        kReplayDone,    // Instance `instance_index` takes live events from now on.
        kReplayUndone,  // Instance `instance_index` no longer takes live events.
        kFlush,         // Flush instance `instance_index`, then call `done`.
        kStop,          // As kFlush, and the instance no longer takes live events.
    };
    Kind kind = Kind::kEvent;
    VulkanMemoryEventData event;  // With its timestamp filled in.
    uint32_t tid = 0;             // The thread that caused the event.
    uint32_t instance_index = kAllVulkanMemoryTrackerInstances;
    uint64_t epoch = 0;  // The epoch of `instance_index` when queued.
    std::function<void()> done;
};

// Writes the events on its own thread, in the order they were queued. Events are queued with the
// DeviceMemoryReport lock held, so the queue keeps the order of the layer's state changes (each
// session-start replay before the live events that follow it), while Trace() never runs on a
// Vulkan call or with that lock held: a full shared memory buffer then only stalls this thread.
class VulkanMemoryEventQueue {
   public:
    // Leaked, because the detached thread uses it until the process exits.
    static VulkanMemoryEventQueue& Get() {
        static VulkanMemoryEventQueue* queue = new VulkanMemoryEventQueue();
        return *queue;
    }

    void Push(QueuedItem item) {
        bool was_empty;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (item.kind == QueuedItem::Kind::kEvent) {
                // Bounds the memory held while the service can't keep up; past this, events are lost
                // as Perfetto loses them when its buffers are full.
                if (queued_events_ >= kMaxQueuedEvents) return;
                ++queued_events_;
            }
            was_empty = items_.empty();
            items_.push_back(std::move(item));
            if (!thread_started_) {
                thread_started_ = true;
                std::thread([this] { Run(); }).detach();
            }
        }
        // The emitter thread only waits while the queue is empty.
        if (was_empty) cv_.notify_one();
    }

   private:
    static constexpr size_t kMaxQueuedEvents = 1u << 18;

    void Run() {
        // Whether the previous item was an event still counted in queued_events_: an event keeps its
        // place in the bound until it has been written, so a stalled write doesn't let producers
        // queue more.
        bool event_in_progress = false;
        for (;;) {
            QueuedItem item;
            {
                std::unique_lock<std::mutex> lock(mutex_);
                if (event_in_progress) --queued_events_;
                cv_.wait(lock, [this] { return !items_.empty(); });
                item = std::move(items_.front());
                items_.pop_front();
            }
            Process(item);
            event_in_progress = item.kind == QueuedItem::Kind::kEvent;
        }
    }

    void Process(QueuedItem& item) {
        const uint32_t index = item.instance_index;
        switch (item.kind) {
            case QueuedItem::Kind::kEvent:
                VulkanMemoryTrackerDataSource::Trace([&](VulkanMemoryTrackerDataSource::TraceContext ctx) {
                    const uint32_t instance = ctx.instance_index();
                    const uint64_t epoch = ctx.GetCustomTlsState()->epoch;
                    if (index == kAllVulkanMemoryTrackerInstances) {
                        if (!live_[instance] || live_epochs_[instance] != epoch) return;
                    } else if (instance != index || item.epoch != epoch) {
                        return;
                    }
                    WriteVulkanMemoryEvent(ctx, item.event, item.tid);
                });
                break;
            case QueuedItem::Kind::kReplayDone:
                live_[index] = true;
                live_epochs_[index] = item.epoch;
                break;
            case QueuedItem::Kind::kReplayUndone:
                live_[index] = false;
                break;
            case QueuedItem::Kind::kStop:
                live_[index] = false;
                Flush(item);
                break;
            case QueuedItem::Kind::kFlush:
                Flush(item);
                break;
        }
    }

    void Flush(QueuedItem& item) {
        VulkanMemoryTrackerDataSource::Trace([&](VulkanMemoryTrackerDataSource::TraceContext ctx) {
            if (ctx.instance_index() != item.instance_index || ctx.GetCustomTlsState()->epoch != item.epoch) return;
            ctx.Flush();
        });
        // Not passed to Flush(), which drops its callback when the service has disconnected: the
        // instance would then never stop, and keep its slot. Both the flush's commit and the
        // acknowledgement are posted to the tracing thread in order, so the acknowledgement still
        // follows the commit.
        if (item.done) item.done();
    }

    std::mutex mutex_;
    std::condition_variable cv_;
    std::deque<QueuedItem> items_;
    size_t queued_events_ = 0;
    bool thread_started_ = false;

    // Emitter thread only: the instances taking live events, and their epochs when they started to.
    std::array<bool, kMaxInstances> live_{};
    std::array<uint64_t, kMaxInstances> live_epochs_{};
};

void PushControl(QueuedItem::Kind kind, uint32_t instance_index, std::function<void()> done = {}) {
    QueuedItem item;
    item.kind = kind;
    item.instance_index = instance_index;
    item.epoch = g_instance_epochs[instance_index].load(std::memory_order_relaxed);
    item.done = std::move(done);
    VulkanMemoryEventQueue::Get().Push(std::move(item));
}

void VulkanMemoryTrackerDataSource::OnSetup(const SetupArgs& args) {
    perfetto::protos::pbzero::VulkanMemoryConfig_Decoder config(args.config->vulkan_memory_config_raw());
    track_device_memory_usage_ = config.track_device_memory_usage();
    track_driver_memory_usage_ = config.track_driver_memory_usage();
    // Before the instance can be traced, so that its per-thread state sees the epoch.
    const uint32_t index = args.internal_instance_index;
    const uint64_t epoch = g_next_epoch.fetch_add(1, std::memory_order_relaxed) + 1;
    epoch_.store(epoch, std::memory_order_release);
    g_instance_epochs[index].store(epoch, std::memory_order_relaxed);
    g_setup_instances.fetch_or(1u << index, std::memory_order_relaxed);
}

void VulkanMemoryTrackerDataSource::OnStart(const StartArgs& args) {
    DeviceMemoryReport::Get().ReplayLiveAllocations(args.internal_instance_index);
}

void VulkanMemoryTrackerDataSource::OnFlush(const FlushArgs& args) {
    // Flushes the events queued so far, on the emitter thread that wrote them.
    PushControl(QueuedItem::Kind::kFlush, args.internal_instance_index, args.HandleFlushAsynchronously());
}

void VulkanMemoryTrackerDataSource::OnStop(const StopArgs& args) {
    const uint32_t index = args.internal_instance_index;
    g_live_instances.fetch_and(~(1u << index), std::memory_order_relaxed);
    // The instance (and its slot) stays until the emitter thread has written and flushed the events
    // queued before the stop.
    PushControl(QueuedItem::Kind::kStop, index, args.HandleStopAsynchronously());
    g_setup_instances.fetch_and(~(1u << index), std::memory_order_relaxed);
}

}  // namespace

void InitializeDeviceMemoryReportPerfetto() {
    static std::once_flag init_flag;
    std::call_once(init_flag, []() {
        // Construct the singleton before registering the data source, so that it is destroyed after
        // the data source can no longer call into it.
        (void)DeviceMemoryReport::Get();
        perfetto::TracingInitArgs args;
        args.backends = perfetto::kSystemBackend;
        perfetto::Tracing::Initialize(args);

        // A session that is already running when the data source is registered still calls
        // OnSetup / OnStart, which replays the live allocations.
        perfetto::DataSourceDescriptor descriptor;
        descriptor.set_name(kVulkanMemoryTrackerDataSourceName);
        VulkanMemoryTrackerDataSource::Register(descriptor);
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
    const bool hook = g_event_hook_installed.load(std::memory_order_relaxed);
    const bool queue = instance_index == kAllVulkanMemoryTrackerInstances
                           ? g_live_instances.load(std::memory_order_relaxed) != 0
                           : (g_setup_instances.load(std::memory_order_relaxed) & (1u << instance_index)) != 0;
    if (!hook && !queue) return;

    QueuedItem item;
    item.event = event;
    // Stamped here rather than when written, so that it is the time of the state change, and
    // concurrent sessions get the same timestamp for the same event.
    if (item.event.timestamp == 0) item.event.timestamp = GetVulkanMemoryTraceTimeNs();
    if (hook) EventHook()(item.event);
    if (!queue) return;
    // GetThreadId() can be a system call, so it is called once per thread.
    thread_local const uint32_t tid = static_cast<uint32_t>(perfetto::base::GetThreadId());
    item.tid = tid;
    item.instance_index = instance_index;
    if (instance_index != kAllVulkanMemoryTrackerInstances) {
        item.epoch = g_instance_epochs[instance_index].load(std::memory_order_relaxed);
    }
    VulkanMemoryEventQueue::Get().Push(std::move(item));
}

void MarkVulkanMemoryReplayDone(uint32_t instance_index) {
    if ((g_setup_instances.load(std::memory_order_relaxed) & (1u << instance_index)) == 0) return;
    PushControl(QueuedItem::Kind::kReplayDone, instance_index);
    g_live_instances.fetch_or(1u << instance_index, std::memory_order_relaxed);
}

void ClearVulkanMemoryReplayDoneForTesting(uint32_t instance_index) {
    g_live_instances.fetch_and(~(1u << instance_index), std::memory_order_relaxed);
    if ((g_setup_instances.load(std::memory_order_relaxed) & (1u << instance_index)) == 0) return;
    PushControl(QueuedItem::Kind::kReplayUndone, instance_index);
}

void SetVulkanMemoryEventHookForTesting(VulkanMemoryEventHook hook) {
    g_event_hook_installed.store(false, std::memory_order_relaxed);
    EventHook() = std::move(hook);
    g_event_hook_installed.store(static_cast<bool>(EventHook()), std::memory_order_relaxed);
}
