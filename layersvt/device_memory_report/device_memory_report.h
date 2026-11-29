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

#pragma once

#include <vulkan/vulkan.h>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <string>
#include <utility>
#include <vector>

/**
 * @brief Categorizes buffer usage flags and memory property flags into a cluster category name.
 * @param usage The Vulkan buffer usage flags.
 * @param memFlags The physical memory property flags.
 * @return The name of the cluster category for buffer memory tracking.
 */
const char* GetBufferCluster(VkBufferUsageFlags usage, VkMemoryPropertyFlags memFlags = 0);

/**
 * @brief Categorizes image usage flags and memory property flags into a cluster category name.
 * @param usage The Vulkan image usage flags.
 * @param memFlags The physical memory property flags.
 * @return The name of the cluster category for image memory tracking.
 */
const char* GetImageCluster(VkImageUsageFlags usage, VkMemoryPropertyFlags memFlags = 0);

/**
 * The DeviceMemoryReport class is responsible for tracking Vulkan device memory
 * allocations and object associations, and reporting them to Perfetto traces.
 *
 * It tracks allocations per object handle, categorizing memory by usage
 * types (e.g., textures, surfaces, buffers).
 *
 * How it works:
 * The layer intercepts Vulkan memory allocation and object creation events, using either
 * VK_EXT_device_memory_report callbacks (when supported by the underlying driver) or falling back
 * to direct allocation intercepts (vkAllocateMemory/vkFreeMemory).
 * Object bindings (vkBindBufferMemory, vkBindImageMemory, vkBindBufferMemory2, vkBindImageMemory2)
 * are tracked to attribute memory allocations to usage categories. Debug object names are not
 * handled by this layer; VK_LAYER_GOOGLE_DebugMarker publishes them.
 *
 * What is emitted:
 * One VulkanMemoryEvent TracePacket per memory event on the "vulkan.memory_tracker" data source
 * (see VulkanMemoryEventData in device_memory_report_perfetto.h for the encoding):
 * - SOURCE_DEVICE_MEMORY: an application VkDeviceMemory. OP_CREATE on allocate or import,
 *   OP_DESTROY on free or unimport. Cluster "unbound_memory".
 * - SOURCE_BUFFER / SOURCE_IMAGE: a buffer or image bound into a VkDeviceMemory (device_memory).
 *   OP_BIND when bound, OP_DESTROY_BOUND when the binding goes away (the resource is unbound,
 *   re-bound, destroyed, its memory is freed, or the binding is clamped and re-bound). Cluster is
 *   the resource's usage cluster (GetBufferCluster / GetImageCluster).
 * - SOURCE_DRIVER: a driver-internal allocation reported by VK_EXT_device_memory_report
 *   (device_memory is its memoryObjectId). OP_CREATE / OP_DESTROY. Cluster is the usage cluster of
 *   the VkBuffer / VkImage it belongs to, or "driver". When a buffer or image is created after its
 *   driver allocations were reported, they are re-attributed with OP_DESTROY (old cluster) then
 *   OP_CREATE (new cluster).
 * When a session starts, OP_CREATE is replayed for every live allocation, each followed by OP_BIND
 * for its live bindings, all with the same timestamp.
 *
 * The layer emits no counters and no object names. Consumers derive per-cluster usage from the
 * events: application usage per cluster is the sum of the live bindings' sizes, unbound application
 * memory is each live VkDeviceMemory's size minus the size of the union of its live bindings'
 * ranges, and driver usage per cluster is the sum of the live driver allocations' sizes. Object
 * names come from VK_LAYER_GOOGLE_DebugMarker.
 *
 * This class is a singleton and provides thread-safe access to its state.
 */
class DeviceMemoryReport {
   public:
    /**
     * @brief Returns the singleton instance of the DeviceMemoryReport class.
     * @return Reference to the DeviceMemoryReport singleton.
     */
    static DeviceMemoryReport& Get();

    /**
     * @brief Associates a Vulkan physical device with its corresponding instance.
     * @param phys_dev The Vulkan physical device.
     * @param instance The Vulkan instance.
     */
    void SetVkInstance(VkPhysicalDevice phys_dev, VkInstance instance);

    /**
     * @brief Retrieves the Vulkan instance associated with a given physical device.
     * @param phys_dev The Vulkan physical device.
     * @return The associated Vulkan instance.
     */
    VkInstance GetVkInstance(VkPhysicalDevice phys_dev);

    /**
     * @brief Stores physical device memory properties for a logical device.
     * @param device The Vulkan device handle.
     * @param props The memory properties of the physical device.
     */
    void SetDeviceMemoryProperties(VkDevice device, const VkPhysicalDeviceMemoryProperties& props);

    /**
     * @brief Explicitly sets memory property flags for an allocation handle (useful for testing or overrides).
     * @param memory_handle The 64-bit handle of the Vulkan device memory.
     * @param property_flags The memory property flags.
     */
    void SetAllocationMemoryProperties(uint64_t memory_handle, VkMemoryPropertyFlags property_flags);

    /**
     * @brief Cleans up device-specific tracking state upon device destruction.
     * @param device The Vulkan device handle.
     */
    void OnDestroyDevice(VkDevice device);

    /**
     * @brief Static callback invoked by the VK_EXT_device_memory_report extension.
     * @param pCallbackData Pointer to the memory report callback data structure.
     * @param pUserData User data pointer (unused).
     */
    static void VKAPI_PTR MemoryReportCallback(const VkDeviceMemoryReportCallbackDataEXT* pCallbackData, void* pUserData);

    /**
     * @brief Processes a device memory report event received from the Vulkan driver callback.
     * @param pCallbackData Pointer to the memory report callback data structure.
     */
    void OnMemoryReportEvent(const VkDeviceMemoryReportCallbackDataEXT* pCallbackData);

    /**
     * @brief Sets whether a Vulkan device active callback is installed for VK_EXT_device_memory_report.
     * @param device The Vulkan device handle.
     * @param has_callback True if driver callback is active for the device, false otherwise.
     */
    void SetHasMemoryReportCallback(VkDevice device, bool has_callback);

    /**
     * @brief Records an application allocation from vkAllocateMemory.
     *
     * When a VK_EXT_device_memory_report callback is active for @p device, consumes the ALLOCATE/IMPORT
     * callback held back by the current ScopedAllocateMemoryCall (if any) and records it under
     * @p memory; otherwise, tracks the allocation directly. Either way, records its memory property flags.
     * @param device The Vulkan device handle.
     * @param memory The VkDeviceMemory handle being allocated.
     * @param size The size of the allocation in bytes.
     * @param memory_type_index The memory type index from VkMemoryAllocateInfo.
     * @param property_flags Optional explicit memory property flags (for testing or overrides).
     */
    void OnAllocateMemory(VkDevice device, VkDeviceMemory memory, VkDeviceSize size, uint32_t memory_type_index = UINT32_MAX, VkMemoryPropertyFlags property_flags = 0);

    /**
     * @brief Handles fallback memory free tracking when driver callback is unavailable.
     * @param device The Vulkan device handle.
     * @param memory The VkDeviceMemory handle being freed.
     */
    void OnFreeMemory(VkDevice device, VkDeviceMemory memory);

    /**
     * @brief Tracks binding of buffer memory to correlate buffer usage with memory allocations.
     * @param buffer_handle The 64-bit handle of the Vulkan buffer.
     * @param memory_handle The 64-bit handle of the Vulkan device memory.
     * @param memory_offset Offset into device memory where buffer is bound.
     */
    void OnBindBufferMemory(uint64_t buffer_handle, uint64_t memory_handle, VkDeviceSize memory_offset);

    /**
     * @brief Tracks binding of image memory to correlate image usage with memory allocations.
     * @param image_handle The 64-bit handle of the Vulkan image.
     * @param memory_handle The 64-bit handle of the Vulkan device memory.
     * @param memory_offset Offset into device memory where image is bound.
     */
    void OnBindImageMemory(uint64_t image_handle, uint64_t memory_handle, VkDeviceSize memory_offset);

    /**
     * @brief Records the size of a virtual resource (buffer or image) in bytes.
     * @param object_type The type of the Vulkan resource (VK_OBJECT_TYPE_BUFFER or VK_OBJECT_TYPE_IMAGE).
     * @param resource_handle The 64-bit handle of the Vulkan object.
     * @param size Size in bytes from memory requirements or create info.
     */
    void OnRecordResourceSize(VkObjectType object_type, uint64_t resource_handle, VkDeviceSize size);

    /**
     * @brief Retrieves the recorded size of a virtual resource (for testing).
     * @param object_type The type of the Vulkan resource (VK_OBJECT_TYPE_BUFFER or VK_OBJECT_TYPE_IMAGE).
     * @param resource_handle The 64-bit handle of the Vulkan object.
     * @return Size in bytes, or 0 if not tracked.
     */
    VkDeviceSize GetRecordedResourceSize(VkObjectType object_type, uint64_t resource_handle);

    /**
     * @brief Resets all tracked internal state (for testing).
     */
    void Reset();

    /**
     * @brief Tracks creation of a Vulkan image and its usage flags.
     * @param image_handle The 64-bit handle of the Vulkan image.
     * @param usage Usage flags for the created image.
     */
    void OnCreateImage(uint64_t image_handle, VkImageUsageFlags usage);

    /**
     * @brief Tracks creation of a Vulkan buffer, its usage flags, and requested size.
     * @param buffer_handle The 64-bit handle of the Vulkan buffer.
     * @param usage Usage flags for the created buffer.
     * @param size Size in bytes of the buffer allocation.
     */
    void OnCreateBuffer(uint64_t buffer_handle, VkBufferUsageFlags usage, VkDeviceSize size);

    /**
     * @brief Session-start replay for a vulkan.memory_tracker data source instance.
     *
     * Emits, to that instance only, OP_CREATE for every live allocation with a known size, each
     * followed by OP_BIND for each of its live bindings, all with one timestamp taken at the start of
     * the replay. Live events are held back from the instance until the replay is done. Invoked from
     * the data source's OnStart. Acquires state_mutex_, so it must not be called while that lock
     * is held.
     *
     * @param instance_index The data source instance index (StartArgs::internal_instance_index).
     */
    void ReplayLiveAllocations(uint32_t instance_index);

    /**
     * @brief Marks the current thread as inside this layer's vkAllocateMemory.
     *
     * Drivers deliver the VK_EXT_device_memory_report ALLOCATE/IMPORT callback for an application
     * allocation from within vkAllocateMemory, on the calling thread. That callback reports the
     * driver's own VkDeviceMemory handle, which differs from the one this layer and the application
     * see when a layer below wraps handles (e.g. the validation layer). While a scope is alive, the
     * first such callback on the thread is held back, and OnAllocateMemory records it under the
     * handle the downstream call returned, so that vkBind*Memory finds the allocation. A held-back
     * callback that OnAllocateMemory does not consume (e.g. because the call failed) is dropped when
     * the scope ends, and one whose FREE/UNIMPORT arrives within the scope (a temporary allocation)
     * is dropped with it. Callbacks delivered on other threads, or outside vkAllocateMemory, are keyed
     * by the reported handle as before.
     */
    class ScopedAllocateMemoryCall {
       public:
        ScopedAllocateMemoryCall();
        ~ScopedAllocateMemoryCall();
        ScopedAllocateMemoryCall(const ScopedAllocateMemoryCall&) = delete;
        ScopedAllocateMemoryCall& operator=(const ScopedAllocateMemoryCall&) = delete;

       private:
        friend class DeviceMemoryReport;
        ScopedAllocateMemoryCall* previous_;
        std::optional<VkDeviceMemoryReportCallbackDataEXT> report_;
    };

    /**
     * @brief Handles destruction of a Vulkan object, cleaning up tracked usage state.
     *
     * Handles are only unique within an object type, so @p object_type is required to find the
     * destroyed object without disturbing an unrelated live object that shares the handle value.
     *
     * @param object_handle The 64-bit handle of the destroyed Vulkan object.
     * @param object_type The type of the destroyed object, as a VkObjectType.
     */
    void OnDestroyObject(uint64_t object_handle, VkObjectType object_type);

   private:
    friend class DeviceMemoryReportTestPeer;

    /**
     * @brief Represents a sub-allocation of a Vulkan resource (buffer or image) bound within a physical memory allocation.
     */
    struct SubAllocation {
        VkObjectType object_type;  /**< Type of the bound Vulkan resource (VK_OBJECT_TYPE_BUFFER or VK_OBJECT_TYPE_IMAGE). */
        uint64_t resource_handle;  /**< Handle of the bound Vulkan resource (buffer or image). */
        VkDeviceSize offset;       /**< Offset in bytes within the physical memory allocation where the resource is bound. */
        VkDeviceSize size;         /**< Size in bytes of the sub-allocated resource. */
    };

    /**
     * @brief Identifies a Vulkan object as (object_type, handle).
     *
     * Non-dispatchable Vulkan handles (VkBuffer, VkImage, VkDeviceMemory) are only unique within
     * their own object type, so the type is part of the key to prevent colliding handles of
     * different types from overwriting each other's metadata or bindings.
     */
    using ObjectKey = std::pair<VkObjectType, uint64_t>;

    /**
     * @brief Tracks state and sub-allocations for a physical device memory allocation.
     */
    struct MemoryAllocation {
        VkDeviceSize total_size = 0;
        bool is_driver = false;
        VkObjectType object_type = VK_OBJECT_TYPE_UNKNOWN;
        VkMemoryPropertyFlags mem_flags = 0;
        std::vector<SubAllocation> sub_allocations;
        uint64_t object_handle = 0;
        const char* cluster_name = "unbound_memory";
        /**
         * The driver-reported VkDeviceMemory handle of an application allocation keyed by a different
         * handle (see app_memory_handles_by_reported_handle_).
         */
        std::optional<uint64_t> reported_handle;
    };

    /**
     * @brief Key identifying an entry in memory_allocations_.
     *
     * Application allocations are keyed by their VkDeviceMemory handle (so vkBind*Memory can find
     * them), while driver-internal allocations are keyed by the driver-reported memoryObjectId.
     * These are independent namespaces whose values can numerically collide, so is_driver is part
     * of the key to keep a driver allocation from clobbering a live application allocation.
     */
    struct AllocationKey {
        bool is_driver = false;
        uint64_t id = 0;

        static AllocationKey App(uint64_t memory_handle) { return {false, memory_handle}; }
        static AllocationKey Driver(uint64_t memory_object_id) { return {true, memory_object_id}; }

        bool operator==(const AllocationKey& other) const { return is_driver == other.is_driver && id == other.id; }
    };

    struct AllocationKeyHash {
        size_t operator()(const AllocationKey& key) const {
            return std::hash<uint64_t>{}(key.id) ^ (key.is_driver ? static_cast<size_t>(0x9e3779b97f4a7c15ull) : 0);
        }
    };

    /**
     * @brief Tracks metadata for a virtual resource (buffer or image).
     */
    struct Resource {
        bool is_image = false;
        VkImageUsageFlags image_usage = 0;
        VkBufferUsageFlags buffer_usage = 0;
        VkDeviceSize size = 0;
        uint64_t bound_memory = 0; /**< VkDeviceMemory handle the resource is bound to, or 0 if unbound. */

        const char* GetCluster(VkMemoryPropertyFlags mem_flags) const {
            if (is_image) {
                return GetImageCluster(image_usage, mem_flags);
            }
            return GetBufferCluster(buffer_usage, mem_flags);
        }
    };

    /**
     * @brief Helper to bind resource memory (buffers and images).
     */
    void BindResourceMemory(VkObjectType object_type, uint64_t resource_handle, uint64_t memory_handle, VkDeviceSize memory_offset);

    /**
     * @brief Records a binding of an already-unbound resource; caller must hold state_mutex_.
     * The bound size is clamped to the allocation when its size is known, and a binding that lies
     * entirely outside the allocation is dropped.
     */
    void BindResourceMemoryLocked(const ObjectKey& resource_key, Resource& resource, uint64_t memory_handle, VkDeviceSize memory_offset);

    /**
     * @brief Re-binds sub-allocations recorded against a placeholder (before total_size was known)
     * that extend past the allocation, so their sizes and trace events are clamped to it.
     */
    void ClampSubAllocationsToAllocation(const AllocationKey& key);

    /**
     * @brief Applies a VK_EXT_device_memory_report event. Called while state_mutex_ is held.
     * @param data The callback data.
     * @param app_handle For an application ALLOCATE/IMPORT, the VkDeviceMemory handle as seen by
     * this layer (from vkAllocateMemory), which then keys the allocation instead of the reported
     * objectHandle, and is remembered for the reported handle so its FREE/UNIMPORT finds it. 0 to
     * use the reported handle.
     */
    void ProcessMemoryReportEventLocked(const VkDeviceMemoryReportCallbackDataEXT& data, uint64_t app_handle);

    /**
     * @brief Sets the cluster of a driver allocation: the usage cluster of the VkBuffer / VkImage it
     * belongs to when that resource is known, otherwise "driver".
     */
    void ResolveDriverCluster(MemoryAllocation& allocation);

    /**
     * @brief Removes a sub-allocation of a resource from a physical memory slab if bound.
     */
    void RemoveResourceBinding(const ObjectKey& resource_key, Resource& resource);

    /**
     * @brief Removes all sub-allocations and tracking for a memory slab being freed, including its
     * entry in app_memory_handles_by_reported_handle_.
     */
    void RemoveAllocationTracking(const AllocationKey& key);

    /**
     * @brief Re-attributes driver allocations associated with a newly created image or buffer.
     *
     * Driver-internal allocations for a VkImage/VkBuffer are reported during the create call,
     * before the layer's post-call hook has recorded the resource's usage. Once the usage is
     * known, each matching allocation is moved to its resource cluster. When the cluster changes,
     * a DESTROY event for the old cluster followed by a CREATE event for the new cluster is
     * emitted so trace consumers can keep per-cluster accounting consistent.
     * Called while state_mutex_ is held.
     */
    void ReattributeDriverAllocations(uint64_t object_handle, VkObjectType object_type);

    /**
     * @brief Mutex protecting access to the physical device to instance mapping table.
     */
    std::mutex map_mutex_;

    /**
     * @brief Maps a physical device handle to its corresponding Vulkan instance handle.
     */
    std::unordered_map<VkPhysicalDevice, VkInstance> vk_instance_map_;

    /**
     * @brief Mutex protecting access to the memory tracking tables. Held while emitting events, so
     * that events are emitted in the order of the state changes they describe.
     */
    std::mutex state_mutex_;

    /**
     * @brief Maps a Vulkan device handle to a boolean indicating if driver memory report callback is active.
     */
    std::unordered_map<VkDevice, bool> has_callback_map_;

    /**
     * @brief Maps a Vulkan device handle to its physical device memory properties.
     */
    std::unordered_map<VkDevice, VkPhysicalDeviceMemoryProperties> device_memory_properties_map_;

    /**
     * @brief Maps a virtual resource (object type and handle) to its metadata and current binding.
     */
    std::map<ObjectKey, Resource> resources_;

    /**
     * @brief Maps an allocation key (application VkDeviceMemory handle or driver memoryObjectId)
     * to its allocation details and sub-allocations.
     */
    std::unordered_map<AllocationKey, MemoryAllocation, AllocationKeyHash> memory_allocations_;

    /**
     * @brief Maps the driver-reported VkDeviceMemory handle of an application allocation recorded
     * under a different handle (the one this layer sees, see ScopedAllocateMemoryCall) to that
     * handle, so that its FREE/UNIMPORT callback, which reports the driver's handle, resolves to the
     * same allocation. Keyed by the reported handle rather than memoryObjectId, which is shared by
     * every import of the same external memory and only unique per device. Entries are erased by
     * RemoveAllocationTracking.
     */
    std::unordered_map<uint64_t, uint64_t> app_memory_handles_by_reported_handle_;
};
