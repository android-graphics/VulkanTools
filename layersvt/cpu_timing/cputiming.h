/* Copyright (c) 2015-2023 The Khronos Group Inc.
 * Copyright (c) 2015-2023 Valve Corporation
 * Copyright (c) 2015-2023 LunarG, Inc.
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

#include "common/layer_base.h"

class CpuTiming : public layersvt::LayerBase {
   public:
    CpuTiming();
    ~CpuTiming() override = default;

   protected:
    const layersvt::LayerManifest* GetLayerManifest() const override;

    PFN_vkVoidFunction GetInstanceProcAddr(VkInstance instance, const char* command_name) override;
    PFN_vkVoidFunction GetDeviceProcAddr(VkDevice device, const char* command_name) override;
    VkResult CreateInstance(const VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator,
                            VkInstance* instance) override;
    void DestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator) override;
    VkResult CreateDevice(VkPhysicalDevice physical_device, const VkDeviceCreateInfo* create_info,
                          const VkAllocationCallbacks* allocator, VkDevice* device) override;
    void DestroyDevice(VkDevice device, const VkAllocationCallbacks* allocator) override;
    VkResult EnumerateInstanceLayerProperties(uint32_t* property_count, VkLayerProperties* properties) override;
    VkResult EnumerateInstanceExtensionProperties(const char* layer_name, uint32_t* property_count,
                                                  VkExtensionProperties* properties) override;
    VkResult EnumerateDeviceLayerProperties(VkPhysicalDevice physical_device, uint32_t* property_count,
                                            VkLayerProperties* properties) override;
    VkResult EnumerateDeviceExtensionProperties(VkPhysicalDevice physical_device, const char* layer_name,
                                                uint32_t* property_count,
                                                VkExtensionProperties* properties) override;
    VkResult GetPhysicalDeviceToolProperties(VkPhysicalDevice physical_device, uint32_t* tool_count,
                                             VkPhysicalDeviceToolPropertiesEXT* tool_properties) override;

    PFN_vkVoidFunction GetLayerInstanceCommand(VkInstance instance, const char* name) override;
    PFN_vkVoidFunction GetLayerDeviceCommand(VkDevice device, const char* name) override;

   private:
    static void EnsurePerfettoInitialized();
};
