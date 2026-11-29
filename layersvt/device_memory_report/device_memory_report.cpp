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

#include "device_memory_report.h"
#include "device_memory_report_perfetto.h"
#include "perfetto/perfetto.h"
#include <algorithm>
#include <cassert>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace {

// Returns the number of bytes of [offset, offset + size) that lie within an allocation of total_size bytes.
VkDeviceSize ClampToAllocation(VkDeviceSize offset, VkDeviceSize size, VkDeviceSize total_size) {
    return offset < total_size ? std::min(size, total_size - offset) : 0;
}

using Event = perfetto::protos::pbzero::VulkanMemoryEvent;

bool IsCreateEvent(VkDeviceMemoryReportEventTypeEXT type) {
    return type == VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT || type == VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_IMPORT_EXT;
}

bool IsDestroyEvent(VkDeviceMemoryReportEventTypeEXT type) {
    return type == VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT || type == VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_UNIMPORT_EXT;
}

// This layer's vkAllocateMemory call in progress on the current thread, if any.
thread_local DeviceMemoryReport::ScopedAllocateMemoryCall* t_allocate_memory_call = nullptr;

// An event for a VkDeviceMemory allocation (application) or a driver-internal allocation.
VulkanMemoryEventData AllocationEvent(Event::Operation operation, bool is_driver, uint64_t memory_object_id, VkDeviceSize size,
                                      VkObjectType object_type, uint64_t object_handle, const char* cluster) {
    return {
        .source = is_driver ? Event::SOURCE_DRIVER : Event::SOURCE_DEVICE_MEMORY,
        .operation = operation,
        .device_memory = memory_object_id,
        .object_handle = object_handle,
        .memory_size = size,
        .object_type = object_type,
        .cluster = cluster,
    };
}

// An event for a buffer or image bound into a VkDeviceMemory allocation.
VulkanMemoryEventData BindingEvent(Event::Operation operation, VkObjectType object_type, uint64_t resource_handle,
                                   uint64_t memory_handle, VkDeviceSize size, VkDeviceSize offset, const char* cluster) {
    return {
        .source = object_type == VK_OBJECT_TYPE_IMAGE ? Event::SOURCE_IMAGE : Event::SOURCE_BUFFER,
        .operation = operation,
        .device_memory = memory_handle,
        .object_handle = resource_handle,
        .memory_size = size,
        .offset = offset,
        .object_type = object_type,
        .cluster = cluster,
    };
}

}  // namespace

DeviceMemoryReport::ScopedAllocateMemoryCall::ScopedAllocateMemoryCall() : previous_(t_allocate_memory_call) {
    t_allocate_memory_call = this;
}

DeviceMemoryReport::ScopedAllocateMemoryCall::~ScopedAllocateMemoryCall() { t_allocate_memory_call = previous_; }

DeviceMemoryReport& DeviceMemoryReport::Get() {
    static DeviceMemoryReport instance;
    return instance;
}

void DeviceMemoryReport::SetVkInstance(VkPhysicalDevice phys_dev, VkInstance instance) {
    std::lock_guard<std::mutex> lock(map_mutex_);
    vk_instance_map_[phys_dev] = instance;
}

VkInstance DeviceMemoryReport::GetVkInstance(VkPhysicalDevice phys_dev) {
    if (phys_dev == VK_NULL_HANDLE) return VK_NULL_HANDLE;
    std::lock_guard<std::mutex> lock(map_mutex_);
    auto it = vk_instance_map_.find(phys_dev);
    if (it != vk_instance_map_.end()) return it->second;

    // Fallback: If only a single VkInstance exists in the process, any valid physical device
    // must belong to that instance.
    if (vk_instance_map_.size() == 1) {
        return vk_instance_map_.begin()->second;
    }
    return VK_NULL_HANDLE;
}

void DeviceMemoryReport::SetDeviceMemoryProperties(VkDevice device, const VkPhysicalDeviceMemoryProperties& props) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    device_memory_properties_map_[device] = props;
}

void DeviceMemoryReport::SetAllocationMemoryProperties(uint64_t memory_handle, VkMemoryPropertyFlags property_flags) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    const AllocationKey key = AllocationKey::App(memory_handle);
    memory_allocations_[key].mem_flags = property_flags;
}

void DeviceMemoryReport::OnDestroyDevice(VkDevice device) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    has_callback_map_.erase(device);
    device_memory_properties_map_.erase(device);
}

void VKAPI_PTR DeviceMemoryReport::MemoryReportCallback(const VkDeviceMemoryReportCallbackDataEXT* pCallbackData, void* pUserData) {
    DeviceMemoryReport::Get().OnMemoryReportEvent(pCallbackData);
}

const char* GetBufferCluster(VkBufferUsageFlags usage, VkMemoryPropertyFlags memFlags) {
    const VkBufferUsageFlags kFunctionalBufferUsageFlags =
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT |
        VK_BUFFER_USAGE_INDEX_BUFFER_BIT |
        VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT |
        VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
        VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT |
        VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT |
        VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT |
        VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR |
        VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR |
        VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR |
        VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT |
        VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT |
        VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT;

    // 1. Host staging: Must be host-visible and not a primary GPU functional buffer
    if ((memFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) &&
        (usage & (VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT)) &&
        !(usage & kFunctionalBufferUsageFlags)) {
        return "staging_transfer";
    }
    // 2. Ray tracing acceleration structures & shader binding tables
    if (usage & (VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR |
                 VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR |
                 VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR)) {
        return "ray_tracing";
    }
    // 3. Indirect draw / dispatch commands & conditional rendering
    if (usage & (VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT | VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT)) {
        return "indirect_gpu_driven";
    }
    // 4. Compute storage buffers (SSBOs & Storage Texel Buffers)
    if (usage & (VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT)) {
        return "compute_storage";
    }
    // 5. Uniform buffers & uniform texel buffers
    if (usage & (VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT)) {
        return "uniform_constants";
    }
    // 6. Geometry & mesh data (Vertex + Index)
    if (usage & (VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT)) {
        return "geometry_mesh";
    }
    // 7. Transform feedback stream-out
    if (usage & (VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT | VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT)) {
        return "transform_feedback";
    }
    return "general_buffer";
}

const char* GetImageCluster(VkImageUsageFlags usage, VkMemoryPropertyFlags memFlags) {
    // 1. Mobile TBDR on-chip tile memoryless attachments
    if ((usage & VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT) || 
        (memFlags & VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT)) {
        return "transient_memoryless";
    }
    // 2. Compute storage write targets (UAVs)
    if (usage & VK_IMAGE_USAGE_STORAGE_BIT) {
        return "storage_compute_image";
    }
    // 3. Depth / stencil render targets
    if (usage & VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT) {
        return "depth_stencil_target";
    }
    // 4. Color render targets
    if (usage & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) {
        return "color_render_target";
    }
    // 5. Sampled textures
    if (usage & VK_IMAGE_USAGE_SAMPLED_BIT) {
        return "static_texture";
    }
    return "general_image";
}

void DeviceMemoryReport::ResolveDriverCluster(MemoryAllocation& allocation) {
    assert(allocation.is_driver);
    const char* cluster_name = "driver";
    if (allocation.object_type == VK_OBJECT_TYPE_IMAGE || allocation.object_type == VK_OBJECT_TYPE_BUFFER) {
        auto res_it = resources_.find({allocation.object_type, allocation.object_handle});
        // If the memory object has an associated resource of the matching type, use its cluster.
        if (res_it != resources_.end()) {
            cluster_name = res_it->second.GetCluster(allocation.mem_flags);
        }
    }
    allocation.cluster_name = cluster_name;
}

void DeviceMemoryReport::RemoveResourceBinding(const ObjectKey& resource_key, Resource& resource) {
    if (resource.bound_memory == 0) return;

    const uint64_t memory_handle = resource.bound_memory;
    resource.bound_memory = 0;

    auto allocation_it = memory_allocations_.find(AllocationKey::App(memory_handle));
    if (allocation_it == memory_allocations_.end()) return;

    auto& allocation = allocation_it->second;
    const auto& [object_type, object_handle] = resource_key;
    const char* cluster_name = resource.GetCluster(allocation.mem_flags);

    auto& suballocations = allocation.sub_allocations;
    // Search by resource key to identify which specific suballocation to remove,
    // since a single memory block can have multiple resources bound to it.
    for (auto it = suballocations.begin(); it != suballocations.end(); ++it) {
        if (it->object_type == object_type && it->resource_handle == object_handle) {
            const VkDeviceSize suballocation_size = it->size;
            const VkDeviceSize suballocation_offset = it->offset;
            suballocations.erase(it);

            EmitVulkanMemoryEvent(BindingEvent(Event::OP_DESTROY_BOUND, object_type, object_handle, memory_handle,
                                               suballocation_size, suballocation_offset, cluster_name));
            break;
        }
    }
}

void DeviceMemoryReport::BindResourceMemory(VkObjectType object_type, uint64_t resource_handle, uint64_t memory_handle, VkDeviceSize memory_offset) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    const ObjectKey resource_key = {object_type, resource_handle};
    auto res_it = resources_.find(resource_key);
    if (res_it == resources_.end() || res_it->second.size == 0) return;

    // If the same resource handle is passed more than once, remove stale bindings first.
    RemoveResourceBinding(resource_key, res_it->second);
    BindResourceMemoryLocked(resource_key, res_it->second, memory_handle, memory_offset);
}

void DeviceMemoryReport::BindResourceMemoryLocked(const ObjectKey& resource_key, Resource& resource, uint64_t memory_handle, VkDeviceSize memory_offset) {
    const auto& [object_type, resource_handle] = resource_key;
    const AllocationKey key = AllocationKey::App(memory_handle);
    auto& allocation = memory_allocations_[key];
    VkDeviceSize res_size = resource.size;
    // Clamp the bound resource size to the backing VkDeviceMemory allocation when its size is known,
    // so drivers returning a worst-case requirement (e.g. for imported AHardwareBuffers) or out-of-range
    // bindings do not inflate BIND records beyond the physical allocation (b/578430447).
    if (allocation.total_size > 0) {
        res_size = ClampToAllocation(memory_offset, res_size, allocation.total_size);
        if (res_size == 0) return;
    }
    // Suballocations represent individual resources (like buffers or images) that are bound 
    // to specific offset regions within a single large memory allocation. 
    // We add a record here to track this specific resource's footprint within the larger memory block.
    allocation.sub_allocations.push_back({object_type, resource_handle, memory_offset, res_size});
    resource.bound_memory = memory_handle;

    const char* cluster_name = resource.GetCluster(allocation.mem_flags);
    EmitVulkanMemoryEvent(BindingEvent(Event::OP_BIND, object_type, resource_handle, memory_handle, res_size, memory_offset,
                                       cluster_name));
}

void DeviceMemoryReport::ClampSubAllocationsToAllocation(const AllocationKey& key) {
    auto allocation_it = memory_allocations_.find(key);
    if (allocation_it == memory_allocations_.end() || allocation_it->second.total_size == 0) return;
    const MemoryAllocation& allocation = allocation_it->second;

    struct Overhang {
        ObjectKey resource_key;
        Resource* resource;
        VkDeviceSize offset;
    };
    std::vector<Overhang> overhangs;
    for (const auto& suballocation : allocation.sub_allocations) {
        if (ClampToAllocation(suballocation.offset, suballocation.size, allocation.total_size) == suballocation.size) continue;
        const ObjectKey resource_key = {suballocation.object_type, suballocation.resource_handle};
        auto res_it = resources_.find(resource_key);
        // Resources are unbound before they are erased, so every binding has a tracked resource.
        assert(res_it != resources_.end());
        if (res_it != resources_.end()) {
            overhangs.push_back({resource_key, &res_it->second, suballocation.offset});
        }
    }
    // Unbind every overhanging resource before re-binding any, so all the DESTROY_BOUND events
    // precede the corrective BIND events.
    for (const auto& overhang : overhangs) {
        RemoveResourceBinding(overhang.resource_key, *overhang.resource);
    }
    for (const auto& overhang : overhangs) {
        BindResourceMemoryLocked(overhang.resource_key, *overhang.resource, key.id, overhang.offset);
    }
}

void DeviceMemoryReport::OnBindBufferMemory(uint64_t buffer_handle, uint64_t memory_handle, VkDeviceSize memory_offset) {
    BindResourceMemory(VK_OBJECT_TYPE_BUFFER, buffer_handle, memory_handle, memory_offset);
}

void DeviceMemoryReport::OnBindImageMemory(uint64_t image_handle, uint64_t memory_handle, VkDeviceSize memory_offset) {
    BindResourceMemory(VK_OBJECT_TYPE_IMAGE, image_handle, memory_handle, memory_offset);
}

void DeviceMemoryReport::RemoveAllocationTracking(const AllocationKey& key) {
    auto allocation_it = memory_allocations_.find(key);
    if (allocation_it == memory_allocations_.end()) return;

    auto& allocation = allocation_it->second;
    for (const auto& suballocation : allocation.sub_allocations) {
        auto resource_iterator = resources_.find({suballocation.object_type, suballocation.resource_handle});
        const char* cluster_name = "unbound_memory";
        if (resource_iterator != resources_.end()) {
            cluster_name = resource_iterator->second.GetCluster(allocation.mem_flags);
            resource_iterator->second.bound_memory = 0;
        }
        EmitVulkanMemoryEvent(BindingEvent(Event::OP_DESTROY_BOUND, suballocation.object_type, suballocation.resource_handle,
                                           key.id, suballocation.size, suballocation.offset, cluster_name));
    }
    if (allocation.reported_handle.has_value()) {
        // Only forget the mapping if it still points here: a later allocation that the driver
        // reported with the same handle replaces it.
        auto handle_it = app_memory_handles_by_reported_handle_.find(*allocation.reported_handle);
        if (handle_it != app_memory_handles_by_reported_handle_.end() && handle_it->second == key.id) {
            app_memory_handles_by_reported_handle_.erase(handle_it);
        }
    }
    memory_allocations_.erase(allocation_it);
}

void DeviceMemoryReport::OnRecordResourceSize(VkObjectType object_type, uint64_t resource_handle, VkDeviceSize size) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    auto& res = resources_[{object_type, resource_handle}];
    res.is_image = (object_type == VK_OBJECT_TYPE_IMAGE);
    res.size = size;
}

VkDeviceSize DeviceMemoryReport::GetRecordedResourceSize(VkObjectType object_type, uint64_t resource_handle) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    auto it = resources_.find({object_type, resource_handle});
    return it != resources_.end() ? it->second.size : 0;
}

void DeviceMemoryReport::Reset() {
    std::scoped_lock lock(map_mutex_, state_mutex_);
    vk_instance_map_.clear();
    has_callback_map_.clear();
    device_memory_properties_map_.clear();
    resources_.clear();
    memory_allocations_.clear();
    app_memory_handles_by_reported_handle_.clear();
}

void DeviceMemoryReport::ReattributeDriverAllocations(uint64_t object_handle, VkObjectType object_type) {
    for (auto& pair : memory_allocations_) {
        const AllocationKey& key = pair.first;
        MemoryAllocation& allocation = pair.second;
        if (!key.is_driver || allocation.object_type != object_type || allocation.object_handle != object_handle) {
            continue;
        }
        const char* old_cluster_name = allocation.cluster_name;
        ResolveDriverCluster(allocation);
        if (allocation.total_size == 0 || std::string_view(old_cluster_name) == allocation.cluster_name) {
            continue;
        }
        // Re-attribution is published as DESTROY (old cluster) + CREATE (new cluster) so that
        // consumers summing CREATE/DESTROY sizes per memory_type stay balanced.
        EmitVulkanMemoryEvent(AllocationEvent(Event::OP_DESTROY, /*is_driver=*/true, key.id, allocation.total_size,
                                              allocation.object_type, allocation.object_handle, old_cluster_name));
        EmitVulkanMemoryEvent(AllocationEvent(Event::OP_CREATE, /*is_driver=*/true, key.id, allocation.total_size,
                                              allocation.object_type, allocation.object_handle, allocation.cluster_name));
    }
}

void DeviceMemoryReport::OnCreateImage(uint64_t image_handle, VkImageUsageFlags usage) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    auto& res = resources_[{VK_OBJECT_TYPE_IMAGE, image_handle}];
    res.is_image = true;
    res.image_usage = usage;
    ReattributeDriverAllocations(image_handle, VK_OBJECT_TYPE_IMAGE);
}

void DeviceMemoryReport::OnCreateBuffer(uint64_t buffer_handle, VkBufferUsageFlags usage, VkDeviceSize size) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    auto& res = resources_[{VK_OBJECT_TYPE_BUFFER, buffer_handle}];
    res.is_image = false;
    res.buffer_usage = usage;
    res.size = size;
    ReattributeDriverAllocations(buffer_handle, VK_OBJECT_TYPE_BUFFER);
}

void DeviceMemoryReport::OnDestroyObject(uint64_t object_handle, VkObjectType object_type) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    auto res_it = resources_.find({object_type, object_handle});
    if (res_it != resources_.end()) {
        RemoveResourceBinding(res_it->first, res_it->second);
        resources_.erase(res_it);
    }
}

void DeviceMemoryReport::ReplayLiveAllocations(uint32_t instance_index) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    // Every replayed event carries the same timestamp, so consumers see the state at session start
    // as a single point in time.
    const uint64_t timestamp = GetVulkanMemoryTraceTimeNs();
    for (const auto& pair : memory_allocations_) {
        uint64_t memory_handle = pair.first.id;
        const auto& allocation = pair.second;
        // A placeholder (size not known yet) has no CREATE, but bindings recorded against it were
        // published when bound, so they are replayed too.
        if (allocation.total_size > 0) {
            const char* cluster_name = allocation.is_driver ? allocation.cluster_name : "unbound_memory";
            VulkanMemoryEventData create =
                AllocationEvent(Event::OP_CREATE, allocation.is_driver, memory_handle, allocation.total_size,
                                allocation.object_type, allocation.object_handle, cluster_name);
            create.timestamp = timestamp;
            EmitVulkanMemoryEvent(create, instance_index);
        }

        for (const auto& suballocation : allocation.sub_allocations) {
            auto resource_iterator = resources_.find({suballocation.object_type, suballocation.resource_handle});
            const char* binding_cluster_name = (resource_iterator != resources_.end())
                                                   ? resource_iterator->second.GetCluster(allocation.mem_flags)
                                                   : "unbound_memory";

            VulkanMemoryEventData bind = BindingEvent(Event::OP_BIND, suballocation.object_type, suballocation.resource_handle,
                                                      memory_handle, suballocation.size, suballocation.offset,
                                                      binding_cluster_name);
            bind.timestamp = timestamp;
            EmitVulkanMemoryEvent(bind, instance_index);
        }
    }
    // Live events are held back from the instance until now, and are emitted with state_mutex_
    // held, so none of them is written before the replay or duplicated by it.
    MarkVulkanMemoryReplayDone(instance_index);
}

void DeviceMemoryReport::OnMemoryReportEvent(const VkDeviceMemoryReportCallbackDataEXT* pCallbackData) {
    if (pCallbackData->objectType == VK_OBJECT_TYPE_DEVICE_MEMORY && t_allocate_memory_call != nullptr) {
        auto& held_report = t_allocate_memory_call->report_;
        if (IsCreateEvent(pCallbackData->type) && !held_report.has_value()) {
            // Hold the application allocation back until vkAllocateMemory returns the handle this layer
            // sees for it (see ScopedAllocateMemoryCall).
            held_report = *pCallbackData;
            held_report->pNext = nullptr;
            return;
        }
        if (IsDestroyEvent(pCallbackData->type) && held_report.has_value() &&
            held_report->objectHandle == pCallbackData->objectHandle &&
            held_report->memoryObjectId == pCallbackData->memoryObjectId) {
            // The allocation held back was freed within the same call (e.g. a temporary or retried
            // allocation by the driver or a lower layer), so it is not the one vkAllocateMemory returns.
            // Neither event was published, so both are dropped.
            held_report.reset();
            return;
        }
    }
    std::lock_guard<std::mutex> lock(state_mutex_);
    ProcessMemoryReportEventLocked(*pCallbackData, 0);
}

void DeviceMemoryReport::ProcessMemoryReportEventLocked(const VkDeviceMemoryReportCallbackDataEXT& data, uint64_t app_handle) {
    const VkDeviceMemoryReportCallbackDataEXT* pCallbackData = &data;
    // Per the VK_EXT_device_memory_report specification, VkDeviceMemoryReportFlagsEXT is reserved and always 0.
    // Explicit application allocations (vkAllocateMemory / memory imports) report VK_OBJECT_TYPE_DEVICE_MEMORY
    // with objectHandle set to the driver's VkDeviceMemory handle. They are keyed by the handle this layer
    // sees, so that Bind*Memory finds them: app_handle when the event was captured in vkAllocateMemory, the
    // handle recorded for the reported handle for a FREE/UNIMPORT, and otherwise the reported handle.
    // Driver-internal allocations report other objectTypes (or VK_OBJECT_TYPE_UNKNOWN) and a single object
    // (e.g. VkImage) may have multiple distinct memory allocations, so we use memoryObjectId as the key.
    const bool is_driver = pCallbackData->objectType != VK_OBJECT_TYPE_DEVICE_MEMORY;
    const bool is_create = IsCreateEvent(pCallbackData->type);
    const bool is_destroy = IsDestroyEvent(pCallbackData->type);
    const uint64_t reported_handle = pCallbackData->objectHandle;
    uint64_t app_key_handle = reported_handle;
    if (!is_driver) {
        if (is_create) {
            if (app_handle != 0) app_key_handle = app_handle;
        } else {
            auto handle_it = app_memory_handles_by_reported_handle_.find(reported_handle);
            if (handle_it != app_memory_handles_by_reported_handle_.end()) {
                app_key_handle = handle_it->second;
            }
        }
    }
    const AllocationKey key = is_driver ? AllocationKey::Driver(pCallbackData->memoryObjectId)
                                        : AllocationKey::App(app_key_handle);

    std::optional<Event::Operation> operation;
    const char* memory_type = "unbound_memory";
    VkDeviceSize event_size = pCallbackData->size;
    VkObjectType event_object_type = pCallbackData->objectType;
    uint64_t event_object_handle = is_driver ? pCallbackData->objectHandle : app_key_handle;
    if (is_create) {
        // An entry with total_size == 0 is a placeholder created ahead of the allocation (e.g. by
        // SetAllocationMemoryProperties or BindResourceMemory) and must be kept so its mem_flags and
        // bindings carry over. An entry with total_size > 0 is a live allocation for which no
        // FREE/UNIMPORT arrived; retire it (state and trace) so its bytes do not leak.
        auto existing_it = memory_allocations_.find(key);
        if (existing_it != memory_allocations_.end() && existing_it->second.total_size > 0) {
            const MemoryAllocation& stale = existing_it->second;
            const char* stale_memory_type = is_driver ? stale.cluster_name : "unbound_memory";
            const VkDeviceSize stale_size = stale.total_size;
            const VkObjectType stale_object_type = stale.object_type;
            const uint64_t stale_object_handle = stale.object_handle;
            RemoveAllocationTracking(key);
            EmitVulkanMemoryEvent(AllocationEvent(Event::OP_DESTROY, is_driver, key.id, stale_size, stale_object_type,
                                                  stale_object_handle, stale_memory_type));
        }
        auto& allocation = memory_allocations_[key];
        allocation.total_size = pCallbackData->size;
        allocation.is_driver = is_driver;
        allocation.object_type = pCallbackData->objectType;
        allocation.object_handle = event_object_handle;
        if (!is_driver) {
            // Remember the reported handle when it differs from the key, so that the FREE/UNIMPORT
            // (which reports it) finds the allocation. A reported handle is only reused after the
            // allocation it named was freed, so any earlier mapping from it is stale.
            if (app_key_handle != reported_handle) {
                app_memory_handles_by_reported_handle_[reported_handle] = app_key_handle;
                allocation.reported_handle = reported_handle;
            } else {
                app_memory_handles_by_reported_handle_.erase(reported_handle);
            }
        }
        if (is_driver) {
            // Resolves cluster_name for the CREATE event.
            ResolveDriverCluster(allocation);
        }
        operation = Event::OP_CREATE;
        memory_type = is_driver ? allocation.cluster_name : "unbound_memory";
    } else if (is_destroy) {
        auto allocation_iterator = memory_allocations_.find(key);
        if (allocation_iterator != memory_allocations_.end()) {
            memory_type = is_driver ? allocation_iterator->second.cluster_name : "unbound_memory";
            event_size = allocation_iterator->second.total_size;
            event_object_type = allocation_iterator->second.object_type;
            event_object_handle = allocation_iterator->second.object_handle;
            RemoveAllocationTracking(key);
            operation = Event::OP_DESTROY;
        }
    }

    if (operation.has_value()) {
        EmitVulkanMemoryEvent(AllocationEvent(*operation, is_driver, key.id, event_size, event_object_type,
                                              event_object_handle, memory_type));
    }

    if (!is_driver && is_create) {
        // Bindings recorded against a placeholder before its size was known are clamped after CREATE,
        // so the corrective DESTROY_BOUND/BIND events follow it in the trace.
        ClampSubAllocationsToAllocation(key);
    }
}

void DeviceMemoryReport::SetHasMemoryReportCallback(VkDevice device, bool has_callback) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    has_callback_map_[device] = has_callback;
}

void DeviceMemoryReport::OnAllocateMemory(VkDevice device, VkDeviceMemory memory, VkDeviceSize size, uint32_t memory_type_index, VkMemoryPropertyFlags property_flags) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    uint64_t handle = reinterpret_cast<uint64_t>(memory);
    const AllocationKey key = AllocationKey::App(handle);

    VkMemoryPropertyFlags mem_flags = property_flags;
    if (mem_flags == 0 && memory_type_index != UINT32_MAX) {
        auto prop_it = device_memory_properties_map_.find(device);
        if (prop_it != device_memory_properties_map_.end() && memory_type_index < prop_it->second.memoryTypeCount) {
            mem_flags = prop_it->second.memoryTypes[memory_type_index].propertyFlags;
        }
    }

    if (has_callback_map_[device] && t_allocate_memory_call != nullptr && t_allocate_memory_call->report_.has_value()) {
        // The driver reported this allocation from within vkAllocateMemory: record it under the
        // handle vkAllocateMemory returned.
        const VkDeviceMemoryReportCallbackDataEXT report = *t_allocate_memory_call->report_;
        t_allocate_memory_call->report_.reset();
        ProcessMemoryReportEventLocked(report, handle);
        memory_allocations_[key].mem_flags = mem_flags;
        return;
    }

    auto& allocation = memory_allocations_[key];
    allocation.mem_flags = mem_flags;
    if (!has_callback_map_[device]) {
        allocation.total_size = size;
        allocation.is_driver = false;
        allocation.object_type = VK_OBJECT_TYPE_DEVICE_MEMORY;
        allocation.object_handle = handle;

        EmitVulkanMemoryEvent(AllocationEvent(Event::OP_CREATE, /*is_driver=*/false, handle, size,
                                              VK_OBJECT_TYPE_DEVICE_MEMORY, handle, "unbound_memory"));

        // Clamp bindings recorded against a placeholder after CREATE (see OnMemoryReportEvent).
        ClampSubAllocationsToAllocation(key);
    }
}

void DeviceMemoryReport::OnFreeMemory(VkDevice device, VkDeviceMemory memory) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    if (has_callback_map_[device]) return;

    uint64_t handle = reinterpret_cast<uint64_t>(memory);
    const AllocationKey key = AllocationKey::App(handle);
    auto allocation_iterator = memory_allocations_.find(key);
    if (allocation_iterator != memory_allocations_.end()) {
        const VkDeviceSize freed_size = allocation_iterator->second.total_size;
        RemoveAllocationTracking(key);

        EmitVulkanMemoryEvent(AllocationEvent(Event::OP_DESTROY, /*is_driver=*/false, handle, freed_size,
                                              VK_OBJECT_TYPE_DEVICE_MEMORY, handle, "unbound_memory"));
    }
}
