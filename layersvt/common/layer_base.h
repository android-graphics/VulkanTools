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

#include "dispatch_table_manager.h"
#include <vulkan/utility/vk_dispatch_table.h>
#include <vulkan/vk_layer.h>
#include <vulkan/vulkan.h>
#include <vector>
#include <cstdint>

namespace layersvt {

struct LayerManifest;
struct LayerEntrypoints;
class LayerBaseTestPeer;

/**
 * Base class providing common infrastructure for Vulkan layer implementations.
 *
 * Implements the Template Method pattern for Vulkan API routing, centralizing loader
 * negotiation, dispatch table tracking, handle mapping, and property enumeration:
 *
 * - Singleton Lifecycle: A single LayerBase instance is created at library load time
 *   (typically as a file-scope static object in the layer's translation unit).
 * - Thread Safety: Internal registries (DispatchTableManager) are thread-safe.
 *   Overridden hooks called concurrently by Vulkan applications must maintain their
 *   own thread safety for layer-specific state.
 * - Command Routing: Built-in lifecycle, proc-addr, and enumeration commands route to
 *   virtual methods on LayerBase via static C ABI thunks; layer-owned commands return
 *   unconditionally via GetProvided{Instance,Device}Command; downstream-intercepted
 *   commands return via GetLayer{Instance,Device}Command and are gated centrally on
 *   downstream proc-addr availability; unhandled commands forward downstream.
 * - Property Enumeration: Serves layer extensions and tool properties automatically
 *   from GetLayerManifest(), merging layer properties with downstream capabilities.
 * - Lifecycle Hooks: PreCreate* / PostCreate* / PreDestroy* hooks bracket instance and
 *   device creation and destruction. PreDestroy* hooks are guaranteed non-null handles
 *   (null handle calls return immediately per Vulkan Spec 2.7). No PostDestroy* hooks
 *   exist because downstream destruction frees and invalidates handles before returning.
 *
 * For authoring guides, CMake build setup, and downstream dispatch examples,
 * see layersvt/common/README.md.
 */
class LayerBase {
   public:
    LayerBase();
    virtual ~LayerBase();

    LayerBase(const LayerBase&) = delete;
    LayerBase& operator=(const LayerBase&) = delete;
    LayerBase(LayerBase&&) = delete;
    LayerBase& operator=(LayerBase&&) = delete;

    // Layer singleton management
    /**
     * Retrieves the currently active LayerBase singleton instance.
     * Returns a pointer to the active LayerBase instance, or nullptr if no layer is initialized.
     */
    [[nodiscard]] static LayerBase* Get() noexcept { return layer_; }

    /**
     * Retrieves the parent VkInstance associated with a physical device.
     * Returns the parent VkInstance on success, or VK_NULL_HANDLE if unregistered or invalid.
     */
    [[nodiscard]] static VkInstance GetVkInstance(VkPhysicalDevice physical_device);

    /**
     * Retrieves the loader data callback for initializing dispatchable handles created by layers.
     * Returns the registered PFN_vkSetDeviceLoaderData callback on success, or nullptr if unset.
     */
    [[nodiscard]] static PFN_vkSetDeviceLoaderData GetDeviceLoaderDataCallback(VkDevice device);

   protected:
    /**
     * Override to provide the layer's metadata, supported extensions, and tool properties.
     * Enables automatic handling of layer and extension property enumeration queries.
     * Returns the layer's LayerManifest, or nullptr if none is configured.
     */
    [[nodiscard]] virtual const LayerManifest* GetLayerManifest() const { return nullptr; }

    // Extension and tooling hooks

    /**
     * Customizes or filters instance extensions during vkEnumerateInstanceExtensionProperties.
     */
    virtual void ProcessInstanceExtensions(const char* layer_name,
                                           std::vector<VkExtensionProperties>& extensions) const;

    /**
     * Customizes or filters device extensions during vkEnumerateDeviceExtensionProperties.
     */
    virtual void ProcessDeviceExtensions(VkPhysicalDevice physical_device, const char* layer_name,
                                         std::vector<VkExtensionProperties>& extensions) const;

    /**
     * Customizes or filters tool properties during vkGetPhysicalDeviceToolProperties.
     */
    virtual void ProcessToolProperties(VkPhysicalDevice physical_device,
                                       std::vector<VkPhysicalDeviceToolPropertiesEXT>& tools) const;

    /**
     * Indicates whether this layer intercepts physical device tool properties.
     * Default implementation returns true if the layer manifest defines tool_properties.
     * Returns true if tool properties queries should be intercepted, or false to dispatch downstream.
     */
    [[nodiscard]] virtual bool HasToolProperties() const;

    // Built-in Vulkan commands

    /**
     * Built-in vkGetInstanceProcAddr implementation.
     * Arguments arrive unchecked from the loader (instance can be VK_NULL_HANDLE and command_name can be null).
     * Prefer GetLayerInstanceCommand to add command intercepts; override GetInstanceProcAddr only to change
     * lookup behavior itself.
     */
    virtual PFN_vkVoidFunction GetInstanceProcAddr(VkInstance instance, const char* command_name);

    /**
     * Built-in vkGetDeviceProcAddr implementation.
     * Arguments arrive unchecked from the loader (device can be VK_NULL_HANDLE and command_name can be null).
     * Prefer GetLayerDeviceCommand to add command intercepts; override GetDeviceProcAddr only to change
     * lookup behavior itself.
     */
    virtual PFN_vkVoidFunction GetDeviceProcAddr(VkDevice device, const char* command_name);

    /**
     * Built-in vkCreateInstance implementation.
     * Arguments arrive unchecked from the loader (pointers can be null).
     * Overrides must call LayerBase::CreateInstance so the instance dispatch table is registered and
     * PreCreateInstance/PostCreateInstance hooks run.
     */
    virtual VkResult CreateInstance(const VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator,
                                    VkInstance* instance);

    /**
     * Built-in vkDestroyInstance implementation.
     * Arguments arrive unchecked from the loader (instance can be VK_NULL_HANDLE and allocator can be null).
     * Overrides must call LayerBase::DestroyInstance so PreDestroyInstance runs and the instance dispatch
     * table is released.
     */
    virtual void DestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator);

    /**
     * Built-in vkCreateDevice implementation.
     * Arguments arrive unchecked from the loader (physical_device can be VK_NULL_HANDLE and pointers can be null).
     * Overrides must call LayerBase::CreateDevice so the device dispatch table is registered and
     * PreCreateDevice/PostCreateDevice hooks run.
     */
    virtual VkResult CreateDevice(VkPhysicalDevice physical_device, const VkDeviceCreateInfo* create_info,
                                  const VkAllocationCallbacks* allocator, VkDevice* device);

    /**
     * Built-in vkDestroyDevice implementation.
     * Arguments arrive unchecked from the loader (device can be VK_NULL_HANDLE and allocator can be null).
     * Overrides must call LayerBase::DestroyDevice so PreDestroyDevice runs and the device dispatch
     * table is released.
     */
    virtual void DestroyDevice(VkDevice device, const VkAllocationCallbacks* allocator);

    /**
     * Built-in vkEnumerateInstanceLayerProperties implementation.
     * Arguments arrive unchecked from the loader (pointers can be null).
     */
    virtual VkResult EnumerateInstanceLayerProperties(uint32_t* property_count, VkLayerProperties* properties);

    /**
     * Built-in vkEnumerateInstanceExtensionProperties implementation.
     * Arguments arrive unchecked from the loader (pointers can be null).
     */
    virtual VkResult EnumerateInstanceExtensionProperties(const char* layer_name, uint32_t* property_count,
                                                          VkExtensionProperties* properties);

    /**
     * Built-in vkEnumerateDeviceLayerProperties implementation.
     * Arguments arrive unchecked from the loader (physical_device can be VK_NULL_HANDLE and pointers can be null).
     */
    virtual VkResult EnumerateDeviceLayerProperties(VkPhysicalDevice physical_device, uint32_t* property_count,
                                                    VkLayerProperties* properties);

    /**
     * Built-in vkEnumerateDeviceExtensionProperties implementation.
     * Arguments arrive unchecked from the loader (physical_device can be VK_NULL_HANDLE and pointers can be null).
     */
    virtual VkResult EnumerateDeviceExtensionProperties(VkPhysicalDevice physical_device, const char* layer_name,
                                                        uint32_t* property_count, VkExtensionProperties* properties);

    /**
     * Built-in vkGetPhysicalDeviceToolProperties / vkGetPhysicalDeviceToolPropertiesEXT implementation.
     * Arguments arrive unchecked from the loader (physical_device can be VK_NULL_HANDLE and pointers can be null).
     * Overriding GetPhysicalDeviceToolProperties takes effect only when HasToolProperties() returns true
     * (which defaults to checking manifest->tool_properties.has_value()).
     */
    virtual VkResult GetPhysicalDeviceToolProperties(VkPhysicalDevice physical_device, uint32_t* tool_count,
                                                     VkPhysicalDeviceToolPropertiesEXT* tool_properties);

    // Layer-provided vs downstream-gated command hooks

    /**
     * Override to return instance-level Vulkan commands implemented by the layer itself
     * (e.g. VK_EXT_debug_utils). Evaluated after built-in LayerBase commands and returned
     * regardless of whether the downstream exposes command_name.
     *
     * instance is VK_NULL_HANDLE for global commands (vkGetInstanceProcAddr(NULL, ...)).
     */
    virtual PFN_vkVoidFunction GetProvidedInstanceCommand(VkInstance instance, const char* command_name);

    /**
     * Override to return device-level Vulkan commands implemented by the layer itself
     * (e.g. VK_EXT_debug_marker, VK_EXT_debug_utils). Evaluated after built-in LayerBase
     * commands and returned regardless of whether the downstream exposes command_name.
     *
     * device is VK_NULL_HANDLE when queried via vkGetInstanceProcAddr.
     */
    virtual PFN_vkVoidFunction GetProvidedDeviceCommand(VkDevice device, const char* command_name);

    /**
     * Override to intercept downstream instance-level Vulkan commands.
     *
     * Evaluated after built-in LayerBase commands and GetProvided*Command. When instance is
     * non-null, LayerBase::GetInstanceProcAddr gates this hook centrally by requiring the
     * downstream vkGetInstanceProcAddr(instance, command_name) to return non-null.
     *
     * instance is VK_NULL_HANDLE for global commands (vkGetInstanceProcAddr(NULL, ...)).
     */
    virtual PFN_vkVoidFunction GetLayerInstanceCommand(VkInstance instance, const char* command_name);

    /**
     * Override to intercept downstream device-level Vulkan commands.
     *
     * Evaluated after built-in LayerBase commands and GetProvided*Command. LayerBase gates
     * this hook centrally: via vkGetInstanceProcAddr(instance, ...) when instance is non-null
     * by requiring downstream vkGetInstanceProcAddr(instance, command_name) != nullptr, and
     * via vkGetDeviceProcAddr(device, ...) by requiring downstream
     * vkGetDeviceProcAddr(device, command_name) != nullptr.
     *
     * device is VK_NULL_HANDLE when queried via vkGetInstanceProcAddr.
     */
    virtual PFN_vkVoidFunction GetLayerDeviceCommand(VkDevice device, const char* command_name);

    // Instance and device lifecycle hooks (template method pattern)

    /**
     * Hook called immediately before vkCreateInstance dispatches downstream.
     * Allows inspecting or modifying create_info (e.g. injecting extensions or pNext structs).
     */
    virtual void PreCreateInstance(VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator);

    /**
     * Hook called immediately after vkCreateInstance succeeds downstream.
     * Use to initialize instance state, settings, or tracing. The instance dispatch table is ready.
     */
    virtual void PostCreateInstance(VkInstance instance, const VkInstanceCreateInfo* create_info,
                                    const VkAllocationCallbacks* allocator);

    /**
     * Hook called immediately before vkDestroyInstance dispatches downstream.
     * Guaranteed to receive a valid, non-null VkInstance handle.
     */
    virtual void PreDestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator);

    /**
     * Hook called immediately before vkCreateDevice dispatches downstream.
     * Allows inspecting or modifying create_info (e.g. injecting device extensions or pNext structs).
     */
    virtual void PreCreateDevice(VkPhysicalDevice physical_device, VkDeviceCreateInfo* create_info,
                                 const VkAllocationCallbacks* allocator);

    /**
     * Hook called immediately after vkCreateDevice succeeds downstream.
     * Use to initialize per-device state or allocate layer resources. The device dispatch table is ready.
     */
    virtual void PostCreateDevice(VkDevice device, VkPhysicalDevice physical_device, const VkDeviceCreateInfo* create_info,
                                  const VkAllocationCallbacks* allocator);

    /**
     * Hook called immediately before vkDestroyDevice dispatches downstream.
     * Guaranteed to receive a valid, non-null VkDevice handle.
     */
    virtual void PreDestroyDevice(VkDevice device, const VkAllocationCallbacks* allocator);

   private:
    [[nodiscard]] DispatchTableManager& GetDispatchTableManager() noexcept { return dispatch_table_manager_; }
    [[nodiscard]] const DispatchTableManager& GetDispatchTableManager() const noexcept { return dispatch_table_manager_; }

    [[nodiscard]] static VkuInstanceDispatchTable* GetInstanceDispatchTable(VkInstance instance);
    [[nodiscard]] static VkuInstanceDispatchTable* GetInstanceDispatchTable(VkPhysicalDevice physical_device);
    [[nodiscard]] static VkuDeviceDispatchTable* GetDeviceDispatchTable(const void* object);

    // Internal subsystems
    // Managed automatically by LayerBase; derived layers access downstream
    // dispatch via DispatchDownstream instead of querying these tables directly.
    DispatchTableManager dispatch_table_manager_;

    static inline LayerBase* layer_ = nullptr;

    friend struct LayerEntrypoints;
    friend class LayerBaseTestPeer;

    template <auto MemberPointer, typename Handle>
    friend auto GetDownstream(Handle handle);

    // Static C ABI dispatch thunks forwarding to the active singleton's virtual methods
    static VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL DispatchGetInstanceProcAddr(VkInstance instance, const char* command_name);
    static VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL DispatchGetDeviceProcAddr(VkDevice device, const char* command_name);
    static VKAPI_ATTR VkResult VKAPI_CALL DispatchCreateInstance(const VkInstanceCreateInfo* create_info,
                                                                 const VkAllocationCallbacks* allocator, VkInstance* instance);
    static VKAPI_ATTR void VKAPI_CALL DispatchDestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator);
    static VKAPI_ATTR VkResult VKAPI_CALL DispatchCreateDevice(VkPhysicalDevice physical_device,
                                                               const VkDeviceCreateInfo* create_info,
                                                               const VkAllocationCallbacks* allocator, VkDevice* device);
    static VKAPI_ATTR void VKAPI_CALL DispatchDestroyDevice(VkDevice device, const VkAllocationCallbacks* allocator);
    static VKAPI_ATTR VkResult VKAPI_CALL DispatchEnumerateInstanceLayerProperties(uint32_t* property_count,
                                                                                   VkLayerProperties* properties);
    static VKAPI_ATTR VkResult VKAPI_CALL DispatchEnumerateInstanceExtensionProperties(const char* layer_name,
                                                                                       uint32_t* property_count,
                                                                                       VkExtensionProperties* properties);
    static VKAPI_ATTR VkResult VKAPI_CALL DispatchEnumerateDeviceLayerProperties(VkPhysicalDevice physical_device,
                                                                                 uint32_t* property_count,
                                                                                 VkLayerProperties* properties);
    static VKAPI_ATTR VkResult VKAPI_CALL DispatchEnumerateDeviceExtensionProperties(VkPhysicalDevice physical_device,
                                                                                     const char* layer_name,
                                                                                     uint32_t* property_count,
                                                                                     VkExtensionProperties* properties);
    static VKAPI_ATTR VkResult VKAPI_CALL DispatchGetPhysicalDeviceToolProperties(
        VkPhysicalDevice physical_device, uint32_t* tool_count, VkPhysicalDeviceToolPropertiesEXT* tool_properties);

    VkResult EnumerateDeviceExtensionPropertiesWithDownstream(
        VkPhysicalDevice physical_device, const char* layer_name, uint32_t* property_count,
        VkExtensionProperties* properties, PFN_vkEnumerateDeviceExtensionProperties downstream_function);
    VkResult GetPhysicalDeviceToolPropertiesWithDownstream(
        VkPhysicalDevice physical_device, uint32_t* tool_count, VkPhysicalDeviceToolPropertiesEXT* tool_properties,
        PFN_vkGetPhysicalDeviceToolPropertiesEXT downstream_function);

    PFN_vkVoidFunction GetBuiltInInstanceCommand(const char* command_name) const;
    static PFN_vkVoidFunction GetBuiltInDeviceCommand(const char* command_name);

    PFN_vkVoidFunction GetUngatedInstanceCommand(VkInstance instance, const char* command_name);
    PFN_vkVoidFunction GetUngatedDeviceCommand(VkDevice device, const char* command_name);

    PFN_vkVoidFunction GetGlobalInstanceCommand(const char* command_name);
};

}  // namespace layersvt
