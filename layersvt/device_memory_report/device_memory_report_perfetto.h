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

#ifndef LAYERSVT_DEVICE_MEMORY_REPORT_PERFETTO_H
#define LAYERSVT_DEVICE_MEMORY_REPORT_PERFETTO_H

#include "perfetto/perfetto.h"
#include <vulkan/vulkan.h>
#include <cstdint>
#include <functional>
#include <string_view>

// Define categories used for Perfetto tracing in DeviceMemoryReport layer.
PERFETTO_DEFINE_CATEGORIES(
    perfetto::Category("VulkanDeviceMemoryReport").SetDescription("Vulkan Device Memory Report Counters")
);

/**
 * @brief Name of the Perfetto data source the layer emits VulkanMemoryEvent packets on.
 *
 * The name and its config (DataSourceConfig.vulkan_memory_config, a VulkanMemoryConfig) are
 * pre-existing in Perfetto: track_device_memory_usage enables the SOURCE_DEVICE_MEMORY,
 * SOURCE_BUFFER and SOURCE_IMAGE events, and track_driver_memory_usage the SOURCE_DRIVER events.
 */
inline constexpr const char* kVulkanMemoryTrackerDataSourceName = "vulkan.memory_tracker";

/**
 * @brief One VulkanMemoryEvent as the layer emits it, before it is serialized.
 *
 * Serialized as a TracePacket carrying a VulkanMemoryEvent with:
 *   - source, operation, device_memory, object_handle and memory_size as given here;
 *   - timestamp (also the packet timestamp) and pid;
 *   - interned annotations: "cluster" (string) always, "tid" (int) always, "offset" (int) on
 *     OP_BIND / OP_DESTROY_BOUND when non-zero, and "object_type" (int) on SOURCE_DRIVER only.
 */
struct VulkanMemoryEventData {
    using Event = perfetto::protos::pbzero::VulkanMemoryEvent;

    Event::Source source = Event::SOURCE_UNSPECIFIED;
    Event::Operation operation = Event::OP_UNSPECIFIED;
    /** Trace time in ns (see GetVulkanMemoryTraceTimeNs). 0 means "stamp with the current time". */
    uint64_t timestamp = 0;
    /** The VkDeviceMemory handle for application events and bindings, the memoryObjectId for driver events. */
    uint64_t device_memory = 0;
    uint64_t object_handle = 0;
    uint64_t memory_size = 0;
    /** Binding offset; only emitted on OP_BIND / OP_DESTROY_BOUND, and only when non-zero. */
    VkDeviceSize offset = 0;
    /** VkObjectType of the driver allocation; only emitted on SOURCE_DRIVER. */
    VkObjectType object_type = VK_OBJECT_TYPE_UNKNOWN;
    /** Cluster name. Must point to a string that outlives the call (in practice, a literal). */
    const char* cluster = "unbound_memory";
};

/** @brief Target for EmitVulkanMemoryEvent meaning "every active instance that finished its replay". */
inline constexpr uint32_t kAllVulkanMemoryTrackerInstances = UINT32_MAX;

/**
 * @brief Initializes Perfetto and registers the vulkan.memory_tracker data source. Idempotent.
 */
void InitializeDeviceMemoryReportPerfetto();

/**
 * @brief Returns the current time in the clock the events are timestamped with (boot time on
 * Linux and Android).
 */
uint64_t GetVulkanMemoryTraceTimeNs();

/**
 * @brief Emits one VulkanMemoryEvent.
 *
 * Costs one relaxed atomic load when no vulkan.memory_tracker session is active (and no test hook
 * is installed). Must be called with the DeviceMemoryReport lock held, which orders live events
 * against the session-start replay.
 *
 * @param event The event to emit.
 * @param instance_index kAllVulkanMemoryTrackerInstances for a live event, which goes to every
 * active instance whose session-start replay has been emitted; otherwise the single instance a
 * replayed event is for.
 */
void EmitVulkanMemoryEvent(const VulkanMemoryEventData& event,
                           uint32_t instance_index = kAllVulkanMemoryTrackerInstances);

/**
 * @brief Marks the session-start replay of a data source instance as emitted, so that live events
 * go to it from now on. Must be called with the DeviceMemoryReport lock held, right after the
 * replay.
 */
void MarkVulkanMemoryReplayDone(uint32_t instance_index);

/**
 * @brief Test hook invoked synchronously with every event passed to EmitVulkanMemoryEvent, whether
 * or not a session is active, with its timestamp filled in.
 */
using VulkanMemoryEventHook = std::function<void(const VulkanMemoryEventData&)>;

/**
 * @brief Installs (or, with an empty hook, removes) the test hook. Not thread-safe against
 * concurrent event emission; call it while no events are being emitted.
 */
void SetVulkanMemoryEventHookForTesting(VulkanMemoryEventHook hook);

/**
 * @brief Forgets that the replay of an instance was emitted, so that live events are held back
 * from it as they are between its start and its replay (for testing).
 */
void ClearVulkanMemoryReplayDoneForTesting(uint32_t instance_index);

perfetto::CounterTrack GetCounterTrack(std::string_view name);

#endif // LAYERSVT_DEVICE_MEMORY_REPORT_PERFETTO_H
