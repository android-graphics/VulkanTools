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

#include "common/layer_base.h"
#include <vulkan/vulkan.h>
#include <cassert>
#include <cstdint>

namespace layersvt {

class LayerBaseTestPeer {
   public:
    static PFN_vkVoidFunction GetKnownInstanceCommand(const char* command_name) {
        LayerBase* layer = LayerBase::Get();
        assert(layer != nullptr);
        assert(command_name != nullptr);
        if (PFN_vkVoidFunction command = layer->GetUngatedInstanceCommand(VK_NULL_HANDLE, command_name)) {
            return command;
        }
        return layer->GetLayerInstanceCommand(VK_NULL_HANDLE, command_name);
    }
    static PFN_vkVoidFunction GetKnownDeviceCommand(const char* command_name) {
        LayerBase* layer = LayerBase::Get();
        assert(layer != nullptr);
        assert(command_name != nullptr);
        if (PFN_vkVoidFunction command = layer->GetUngatedDeviceCommand(VK_NULL_HANDLE, command_name)) {
            return command;
        }
        return layer->GetLayerDeviceCommand(VK_NULL_HANDLE, command_name);
    }

    static VkResult CreateDevice(VkPhysicalDevice physical_device, const VkDeviceCreateInfo* create_info,
                                 const VkAllocationCallbacks* allocator, VkDevice* device) {
        return LayerBase::DispatchCreateDevice(physical_device, create_info, allocator, device);
    }

    static void DestroyDevice(VkDevice device, const VkAllocationCallbacks* allocator) {
        LayerBase::DispatchDestroyDevice(device, allocator);
    }

    static VkResult EnumerateInstanceExtensionProperties(const char* layer_name, uint32_t* property_count,
                                                         VkExtensionProperties* properties) {
        return LayerBase::DispatchEnumerateInstanceExtensionProperties(layer_name, property_count, properties);
    }
    static VkResult EnumerateInstanceLayerProperties(uint32_t* property_count, VkLayerProperties* properties) {
        return LayerBase::DispatchEnumerateInstanceLayerProperties(property_count, properties);
    }
    static VkResult EnumerateDeviceLayerProperties(VkPhysicalDevice physical_device, uint32_t* property_count,
                                                   VkLayerProperties* properties) {
        return LayerBase::DispatchEnumerateDeviceLayerProperties(physical_device, property_count, properties);
    }
    static VkResult EnumerateDeviceExtensionProperties(
        VkPhysicalDevice physical_device, const char* layer_name, uint32_t* property_count,
        VkExtensionProperties* properties,
        PFN_vkEnumerateDeviceExtensionProperties downstream_function = nullptr) {
        if (downstream_function != nullptr) {
            assert(LayerBase::Get() != nullptr);
            return LayerBase::Get()->EnumerateDeviceExtensionPropertiesWithDownstream(
                physical_device, layer_name, property_count, properties, downstream_function);
        }
        return LayerBase::DispatchEnumerateDeviceExtensionProperties(
            physical_device, layer_name, property_count, properties);
    }
    static VkResult GetPhysicalDeviceToolProperties(
        VkPhysicalDevice physical_device, uint32_t* tool_count,
        VkPhysicalDeviceToolPropertiesEXT* tool_properties,
        PFN_vkGetPhysicalDeviceToolPropertiesEXT downstream_function = nullptr) {
        if (downstream_function != nullptr) {
            assert(LayerBase::Get() != nullptr);
            return LayerBase::Get()->GetPhysicalDeviceToolPropertiesWithDownstream(
                physical_device, tool_count, tool_properties, downstream_function);
        }
        return LayerBase::DispatchGetPhysicalDeviceToolProperties(
            physical_device, tool_count, tool_properties);
    }
    static const LayerManifest* GetLayerManifest(const LayerBase& layer) { return layer.GetLayerManifest(); }
    static DispatchTableManager& GetDispatchTableManager(LayerBase& layer) { return layer.GetDispatchTableManager(); }
    static const DispatchTableManager& GetDispatchTableManager(const LayerBase& layer) { return layer.GetDispatchTableManager(); }

    static VkInstance GetVkInstance(VkPhysicalDevice physical_device) { return LayerBase::GetVkInstance(physical_device); }

    static VkuInstanceDispatchTable* GetInstanceDispatchTable(VkInstance instance) {
        return LayerBase::GetInstanceDispatchTable(instance);
    }
    static VkuInstanceDispatchTable* GetInstanceDispatchTable(VkPhysicalDevice physical_device) {
        return LayerBase::GetInstanceDispatchTable(physical_device);
    }

    static VkuDeviceDispatchTable* GetDeviceDispatchTable(const void* object) { return LayerBase::GetDeviceDispatchTable(object); }

    static PFN_vkVoidFunction GetInstanceProcAddr(VkInstance instance, const char* command_name) {
        return LayerBase::DispatchGetInstanceProcAddr(instance, command_name);
    }
    static PFN_vkVoidFunction GetDeviceProcAddr(VkDevice device, const char* command_name) {
        return LayerBase::DispatchGetDeviceProcAddr(device, command_name);
    }

    static VkResult CreateInstance(const VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator,
                                   VkInstance* instance) {
        return LayerBase::DispatchCreateInstance(create_info, allocator, instance);
    }

    static void DestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator) {
        LayerBase::DispatchDestroyInstance(instance, allocator);
    }
};

}  // namespace layersvt
