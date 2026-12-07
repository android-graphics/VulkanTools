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

#include "cputiming.h"

#include <cassert>
#include <mutex>

#include "common/layer_manifest.h"
#include "generated/cputiming_dispatch.h"
#include "perfetto/perfetto_helpers.h"
#include "timer.h"

#if defined(__ANDROID__)
#include <android/log.h>

__attribute__((constructor)) static void cputiming_layer_init() {
    __android_log_print(ANDROID_LOG_WARN, "CPUTiming", "dlopen: CPUTiming library");
}

__attribute__((destructor)) static void cputiming_layer_finish() {
    __android_log_print(ANDROID_LOG_WARN, "CPUTiming", "dlclose: CPUTiming library");
}
#endif

const layersvt::LayerManifest* CpuTiming::GetLayerManifest() const {
    static const layersvt::LayerManifest manifest{
        .layer_name = "VK_LAYER_GOOGLE_CPUTiming",
        .description = "layer: CPUTiming",
        .spec_version = VK_MAKE_VERSION(1, 4, VK_HEADER_VERSION),
        .implementation_version = VK_MAKE_VERSION(0, 2, 0),
        .instance_extensions = {},
        .device_extensions =
            {
                {VK_EXT_TOOLING_INFO_EXTENSION_NAME, VK_EXT_TOOLING_INFO_SPEC_VERSION},
            },
        .tool_properties =
            VkPhysicalDeviceToolPropertiesEXT{
                VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TOOL_PROPERTIES_EXT,
                nullptr,
                "CPUTiming",
                "1",
                VK_TOOL_PURPOSE_PROFILING_BIT_EXT | VK_TOOL_PURPOSE_TRACING_BIT_EXT,
                "The CPUTiming utility layer measures the timing of API calls.",
                "VK_LAYER_GOOGLE_CPUTiming",
            },
    };
    return &manifest;
}

void CpuTiming::EnsurePerfettoInitialized() {
    static std::once_flag perfetto_init_flag;
    std::call_once(perfetto_init_flag, []() { InitializePerfetto(); });
}

PFN_vkVoidFunction CpuTiming::GetInstanceProcAddr(VkInstance instance, const char* command_name) {
    Timer timer(CPUTimingCategory::VkInstance, "vkGetInstanceProcAddr");
    return LayerBase::GetInstanceProcAddr(instance, command_name);
}

PFN_vkVoidFunction CpuTiming::GetDeviceProcAddr(VkDevice device, const char* command_name) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceProcAddr");
    return LayerBase::GetDeviceProcAddr(device, command_name);
}

VkResult CpuTiming::CreateInstance(const VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator,
                                   VkInstance* instance) {
    EnsurePerfettoInitialized();
    Timer timer(CPUTimingCategory::Other, "vkCreateInstance");
    return LayerBase::CreateInstance(create_info, allocator, instance);
}

void CpuTiming::DestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator) {
    Timer timer(CPUTimingCategory::VkInstance, "vkDestroyInstance");
    LayerBase::DestroyInstance(instance, allocator);
}

VkResult CpuTiming::CreateDevice(VkPhysicalDevice physical_device, const VkDeviceCreateInfo* create_info,
                                 const VkAllocationCallbacks* allocator, VkDevice* device) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkCreateDevice");
    return LayerBase::CreateDevice(physical_device, create_info, allocator, device);
}

void CpuTiming::DestroyDevice(VkDevice device, const VkAllocationCallbacks* allocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyDevice");
    LayerBase::DestroyDevice(device, allocator);
}

VkResult CpuTiming::EnumerateInstanceLayerProperties(uint32_t* property_count, VkLayerProperties* properties) {
    Timer timer(CPUTimingCategory::Other, "vkEnumerateInstanceLayerProperties");
    return LayerBase::EnumerateInstanceLayerProperties(property_count, properties);
}

VkResult CpuTiming::EnumerateInstanceExtensionProperties(const char* layer_name, uint32_t* property_count,
                                                         VkExtensionProperties* properties) {
    Timer timer(CPUTimingCategory::Other, "vkEnumerateInstanceExtensionProperties");
    return LayerBase::EnumerateInstanceExtensionProperties(layer_name, property_count, properties);
}

VkResult CpuTiming::EnumerateDeviceLayerProperties(VkPhysicalDevice /*physical_device*/, uint32_t* property_count,
                                                   VkLayerProperties* properties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkEnumerateDeviceLayerProperties");
    // LayerBase::EnumerateDeviceLayerProperties calls the virtual EnumerateInstanceLayerProperties, which
    // would start a second timer for a command the application did not call.
    return LayerBase::EnumerateInstanceLayerProperties(property_count, properties);
}

VkResult CpuTiming::EnumerateDeviceExtensionProperties(VkPhysicalDevice physical_device, const char* layer_name,
                                                       uint32_t* property_count,
                                                       VkExtensionProperties* properties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkEnumerateDeviceExtensionProperties");
    return LayerBase::EnumerateDeviceExtensionProperties(physical_device, layer_name, property_count, properties);
}

VkResult CpuTiming::GetPhysicalDeviceToolProperties(VkPhysicalDevice physical_device, uint32_t* tool_count,
                                                    VkPhysicalDeviceToolPropertiesEXT* tool_properties) {
    // LayerBase routes both vkGetPhysicalDeviceToolProperties and its vkGetPhysicalDeviceToolPropertiesEXT
    // alias through this single override, so both entry points are intentionally timed under the core name
    // "vkGetPhysicalDeviceToolProperties".
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceToolProperties");
    return LayerBase::GetPhysicalDeviceToolProperties(physical_device, tool_count, tool_properties);
}

PFN_vkVoidFunction CpuTiming::GetLayerInstanceCommand(VkInstance /*instance*/, const char* name) {
    assert(name != nullptr);
    return cputiming::cputiming_known_instance_functions(name);
}

PFN_vkVoidFunction CpuTiming::GetLayerDeviceCommand(VkDevice /*device*/, const char* name) {
    assert(name != nullptr);
    return cputiming::cputiming_known_device_functions(name);
}
