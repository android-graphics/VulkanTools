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

#include "layer_base.h"
#include "dispatch_downstream.h"
#include "dispatch_table_manager.h"
#include "layer_manifest.h"

#include <algorithm>
#include <cassert>
#include <cstring>

namespace layersvt {

namespace {

inline void AssertLayerInitialized() {
    assert(LayerBase::Get() != nullptr && "LayerBase instance must be initialized");
}

bool IsGlobalCommand(const char* command_name) {
    return std::strcmp(command_name, "vkGetInstanceProcAddr") == 0 ||
           std::strcmp(command_name, "vkCreateInstance") == 0 ||
           std::strcmp(command_name, "vkEnumerateInstanceExtensionProperties") == 0 ||
           std::strcmp(command_name, "vkEnumerateInstanceLayerProperties") == 0 ||
           std::strcmp(command_name, "vkEnumerateInstanceVersion") == 0;
}

VkLayerInstanceCreateInfo* GetChainInfo(const VkInstanceCreateInfo& create_info, VkLayerFunction function) {
    auto* chain_info = static_cast<const VkLayerInstanceCreateInfo*>(create_info.pNext);
    while (chain_info && (chain_info->sType != VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO || chain_info->function != function)) {
        chain_info = static_cast<const VkLayerInstanceCreateInfo*>(chain_info->pNext);
    }
    return const_cast<VkLayerInstanceCreateInfo*>(chain_info);
}

VkLayerDeviceCreateInfo* GetChainInfo(const VkDeviceCreateInfo& create_info, VkLayerFunction function) {
    auto* chain_info = static_cast<const VkLayerDeviceCreateInfo*>(create_info.pNext);
    while (chain_info && (chain_info->sType != VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO || chain_info->function != function)) {
        chain_info = static_cast<const VkLayerDeviceCreateInfo*>(chain_info->pNext);
    }
    return const_cast<VkLayerDeviceCreateInfo*>(chain_info);
}

template <typename T>
VkResult CopyEnumerationProperties(const std::vector<T>& items, uint32_t* property_count, T* properties) {
    assert(property_count != nullptr);

    const uint32_t total = static_cast<uint32_t>(items.size());
    if (properties == nullptr) {
        *property_count = total;
        return VK_SUCCESS;
    }

    const uint32_t copy_count = std::min(*property_count, total);
    if (copy_count > 0) {
        std::copy_n(items.begin(), copy_count, properties);
    }
    *property_count = copy_count;

    return (copy_count < total) ? VK_INCOMPLETE : VK_SUCCESS;
}

}  // namespace

LayerBase::LayerBase() { layer_ = this; }

LayerBase::~LayerBase() {
    if (layer_ == this) {
        layer_ = nullptr;
    }
}

VkInstance LayerBase::GetVkInstance(VkPhysicalDevice physical_device) {
    AssertLayerInitialized();
    return layer_->dispatch_table_manager_.GetVkInstance(physical_device);
}

VkuInstanceDispatchTable* LayerBase::GetInstanceDispatchTable(VkInstance instance) {
    AssertLayerInitialized();
    return layer_->dispatch_table_manager_.GetInstanceDispatchTable(instance);
}

VkuInstanceDispatchTable* LayerBase::GetInstanceDispatchTable(VkPhysicalDevice physical_device) {
    AssertLayerInitialized();
    return layer_->dispatch_table_manager_.GetInstanceDispatchTable(physical_device);
}

VkuDeviceDispatchTable* LayerBase::GetDeviceDispatchTable(const void* object) {
    AssertLayerInitialized();
    return layer_->dispatch_table_manager_.GetDeviceDispatchTable(object);
}

PFN_vkSetDeviceLoaderData LayerBase::GetDeviceLoaderDataCallback(VkDevice device) {
    AssertLayerInitialized();
    return layer_->dispatch_table_manager_.GetDeviceLoaderDataCallback(device);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL LayerBase::DispatchGetInstanceProcAddr(VkInstance instance, const char* command_name) {
    AssertLayerInitialized();
    return Get()->GetInstanceProcAddr(instance, command_name);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL LayerBase::DispatchGetDeviceProcAddr(VkDevice device, const char* command_name) {
    AssertLayerInitialized();
    return Get()->GetDeviceProcAddr(device, command_name);
}

VKAPI_ATTR VkResult VKAPI_CALL LayerBase::DispatchCreateInstance(const VkInstanceCreateInfo* create_info,
                                                                 const VkAllocationCallbacks* allocator, VkInstance* instance) {
    AssertLayerInitialized();
    return Get()->CreateInstance(create_info, allocator, instance);
}

VKAPI_ATTR void VKAPI_CALL LayerBase::DispatchDestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator) {
    AssertLayerInitialized();
    Get()->DestroyInstance(instance, allocator);
}

VKAPI_ATTR VkResult VKAPI_CALL LayerBase::DispatchCreateDevice(VkPhysicalDevice physical_device,
                                                               const VkDeviceCreateInfo* create_info,
                                                               const VkAllocationCallbacks* allocator, VkDevice* device) {
    AssertLayerInitialized();
    return Get()->CreateDevice(physical_device, create_info, allocator, device);
}

VKAPI_ATTR void VKAPI_CALL LayerBase::DispatchDestroyDevice(VkDevice device, const VkAllocationCallbacks* allocator) {
    AssertLayerInitialized();
    Get()->DestroyDevice(device, allocator);
}

VKAPI_ATTR VkResult VKAPI_CALL LayerBase::DispatchEnumerateInstanceLayerProperties(uint32_t* property_count,
                                                                                   VkLayerProperties* properties) {
    AssertLayerInitialized();
    return Get()->EnumerateInstanceLayerProperties(property_count, properties);
}

VKAPI_ATTR VkResult VKAPI_CALL LayerBase::DispatchEnumerateInstanceExtensionProperties(const char* layer_name,
                                                                                       uint32_t* property_count,
                                                                                       VkExtensionProperties* properties) {
    AssertLayerInitialized();
    return Get()->EnumerateInstanceExtensionProperties(layer_name, property_count, properties);
}

VKAPI_ATTR VkResult VKAPI_CALL LayerBase::DispatchEnumerateDeviceLayerProperties(VkPhysicalDevice physical_device,
                                                                                 uint32_t* property_count,
                                                                                 VkLayerProperties* properties) {
    AssertLayerInitialized();
    return Get()->EnumerateDeviceLayerProperties(physical_device, property_count, properties);
}

VKAPI_ATTR VkResult VKAPI_CALL LayerBase::DispatchEnumerateDeviceExtensionProperties(VkPhysicalDevice physical_device,
                                                                                     const char* layer_name,
                                                                                     uint32_t* property_count,
                                                                                     VkExtensionProperties* properties) {
    AssertLayerInitialized();
    return Get()->EnumerateDeviceExtensionProperties(physical_device, layer_name, property_count, properties);
}

VKAPI_ATTR VkResult VKAPI_CALL LayerBase::DispatchGetPhysicalDeviceToolProperties(
    VkPhysicalDevice physical_device, uint32_t* tool_count, VkPhysicalDeviceToolPropertiesEXT* tool_properties) {
    AssertLayerInitialized();
    return Get()->GetPhysicalDeviceToolProperties(physical_device, tool_count, tool_properties);
}

VkResult LayerBase::CreateInstance(const VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator,
                                   VkInstance* instance) {
    if (!create_info || !instance) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    VkInstanceCreateInfo modified_create_info = *create_info;
    VkLayerInstanceCreateInfo* chain_info = GetChainInfo(modified_create_info, VK_LAYER_LINK_INFO);
    if (!chain_info || !chain_info->u.pLayerInfo || !chain_info->u.pLayerInfo->pfnNextGetInstanceProcAddr) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }
    PFN_vkGetInstanceProcAddr get_instance_proc_addr = chain_info->u.pLayerInfo->pfnNextGetInstanceProcAddr;
    auto create_instance = reinterpret_cast<PFN_vkCreateInstance>(get_instance_proc_addr(VK_NULL_HANDLE, "vkCreateInstance"));
    if (create_instance == nullptr) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    PreCreateInstance(&modified_create_info, allocator);

    chain_info->u.pLayerInfo = chain_info->u.pLayerInfo->pNext;
    VkResult result = create_instance(&modified_create_info, allocator, instance);
    if (result == VK_SUCCESS) {
        dispatch_table_manager_.InitInstanceTable(*instance, get_instance_proc_addr);
        PostCreateInstance(*instance, &modified_create_info, allocator);
    }
    return result;
}

void LayerBase::DestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator) {
    if (instance == VK_NULL_HANDLE) {
        return;
    }

    PreDestroyInstance(instance, allocator);

    auto key = DispatchTableManager::GetDispatchKey(instance);
    DispatchDownstream<&VkuInstanceDispatchTable::DestroyInstance>(instance, allocator);
    dispatch_table_manager_.DestroyInstanceTable(key);
}

VkResult LayerBase::CreateDevice(VkPhysicalDevice physical_device, const VkDeviceCreateInfo* create_info,
                                 const VkAllocationCallbacks* allocator, VkDevice* device) {
    if (physical_device == VK_NULL_HANDLE || !create_info || !device) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    VkInstance instance = dispatch_table_manager_.GetVkInstance(physical_device);
    if (instance == VK_NULL_HANDLE) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    VkDeviceCreateInfo modified_create_info = *create_info;
    VkLayerDeviceCreateInfo* chain_info = GetChainInfo(modified_create_info, VK_LAYER_LINK_INFO);
    if (!chain_info || !chain_info->u.pLayerInfo || !chain_info->u.pLayerInfo->pfnNextGetInstanceProcAddr ||
        !chain_info->u.pLayerInfo->pfnNextGetDeviceProcAddr) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }
    PFN_vkGetInstanceProcAddr get_instance_proc_addr = chain_info->u.pLayerInfo->pfnNextGetInstanceProcAddr;
    PFN_vkGetDeviceProcAddr get_device_proc_addr = chain_info->u.pLayerInfo->pfnNextGetDeviceProcAddr;

    auto create_device = reinterpret_cast<PFN_vkCreateDevice>(get_instance_proc_addr(instance, "vkCreateDevice"));
    if (create_device == nullptr) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    // Check for loader callback to initialize dispatchable handles created internally by the layer
    PFN_vkSetDeviceLoaderData loader_callback = nullptr;
    VkLayerDeviceCreateInfo* callback_info = GetChainInfo(modified_create_info, VK_LOADER_DATA_CALLBACK);
    if (callback_info && callback_info->u.pfnSetDeviceLoaderData) {
        loader_callback = callback_info->u.pfnSetDeviceLoaderData;
    }

    PreCreateDevice(physical_device, &modified_create_info, allocator);

    chain_info->u.pLayerInfo = chain_info->u.pLayerInfo->pNext;

    VkResult result = create_device(physical_device, &modified_create_info, allocator, device);
    if (result == VK_SUCCESS) {
        dispatch_table_manager_.InitDeviceTable(*device, get_device_proc_addr);
        if (loader_callback) {
            dispatch_table_manager_.SetDeviceLoaderDataCallback(*device, loader_callback);
        }
        PostCreateDevice(*device, physical_device, &modified_create_info, allocator);
    }
    return result;
}

void LayerBase::DestroyDevice(VkDevice device, const VkAllocationCallbacks* allocator) {
    if (device == VK_NULL_HANDLE) {
        return;
    }

    PreDestroyDevice(device, allocator);

    auto key = DispatchTableManager::GetDispatchKey(device);
    DispatchDownstream<&VkuDeviceDispatchTable::DestroyDevice>(device, allocator);
    dispatch_table_manager_.DestroyDeviceTable(key);
}

VkResult LayerBase::EnumerateInstanceExtensionProperties(const char* layer_name, uint32_t* property_count,
                                                         VkExtensionProperties* properties) {
    assert(property_count != nullptr);

    const LayerManifest* manifest = GetLayerManifest();
    if (!manifest) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }
    const char* my_layer_name = (manifest->layer_name != nullptr) ? manifest->layer_name : "";

    if (layer_name == nullptr || my_layer_name[0] == '\0' || std::strcmp(layer_name, my_layer_name) != 0) {
        *property_count = 0;
        return VK_ERROR_LAYER_NOT_PRESENT;
    }

    std::vector<VkExtensionProperties> extensions = manifest->instance_extensions;
    ProcessInstanceExtensions(layer_name, extensions);

    return CopyEnumerationProperties(extensions, property_count, properties);
}

VkResult LayerBase::EnumerateInstanceLayerProperties(uint32_t* property_count, VkLayerProperties* properties) {
    assert(property_count != nullptr);

    const LayerManifest* manifest = GetLayerManifest();
    if (!manifest) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    if (properties == nullptr) {
        *property_count = 1;
        return VK_SUCCESS;
    }

    if (*property_count < 1) {
        return VK_INCOMPLETE;
    }

    *properties = manifest->GetLayerProperties();
    *property_count = 1;
    return VK_SUCCESS;
}

VkResult LayerBase::EnumerateDeviceLayerProperties(VkPhysicalDevice physical_device, uint32_t* property_count,
                                                   VkLayerProperties* properties) {
    (void)physical_device;
    // Device layer properties mirror the instance list, including derived overrides.
    return EnumerateInstanceLayerProperties(property_count, properties);
}

VkResult LayerBase::EnumerateDeviceExtensionProperties(VkPhysicalDevice physical_device, const char* layer_name,
                                                       uint32_t* property_count, VkExtensionProperties* properties) {
    return EnumerateDeviceExtensionPropertiesWithDownstream(
        physical_device, layer_name, property_count, properties,
        GetDownstream<&VkuInstanceDispatchTable::EnumerateDeviceExtensionProperties>(physical_device));
}

VkResult LayerBase::EnumerateDeviceExtensionPropertiesWithDownstream(
    VkPhysicalDevice physical_device, const char* layer_name, uint32_t* property_count,
    VkExtensionProperties* properties, PFN_vkEnumerateDeviceExtensionProperties downstream_function) {
    assert(property_count != nullptr);

    const LayerManifest* manifest = GetLayerManifest();
    const char* my_layer_name = (manifest && manifest->layer_name) ? manifest->layer_name : "";

    // When explicitly querying this layer's device extensions:
    if (layer_name != nullptr && my_layer_name[0] != '\0' && std::strcmp(layer_name, my_layer_name) == 0) {
        std::vector<VkExtensionProperties> extensions = manifest->device_extensions;
        ProcessDeviceExtensions(physical_device, layer_name, extensions);
        return CopyEnumerationProperties(extensions, property_count, properties);
    }

    // If another layer is being queried, forward downstream or return VK_ERROR_LAYER_NOT_PRESENT
    if (layer_name != nullptr) {
        if (downstream_function) {
            return downstream_function(physical_device, layer_name, property_count, properties);
        }
        *property_count = 0;
        return VK_ERROR_LAYER_NOT_PRESENT;
    }

    // layer_name is nullptr: query downstream extensions and merge with layer device extensions
    std::vector<VkExtensionProperties> extensions;
    if (downstream_function) {
        uint32_t downstream_count = 0;
        VkResult result = downstream_function(physical_device, nullptr, &downstream_count, nullptr);
        if (result != VK_SUCCESS && result != VK_INCOMPLETE) {
            return result;
        }
        if (downstream_count > 0) {
            uint32_t allocated_count = downstream_count;
            extensions.resize(allocated_count);
            result = downstream_function(physical_device, nullptr, &downstream_count, extensions.data());
            if (result != VK_SUCCESS && result != VK_INCOMPLETE) {
                return result;
            }
            extensions.resize(std::min(downstream_count, allocated_count));
        }
    }

    if (manifest) {
        for (const auto& layer_extension : manifest->device_extensions) {
            bool duplicate = false;
            for (const auto& existing : extensions) {
                if (std::strcmp(existing.extensionName, layer_extension.extensionName) == 0) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate) {
                extensions.push_back(layer_extension);
            }
        }
    }

    ProcessDeviceExtensions(physical_device, layer_name, extensions);

    return CopyEnumerationProperties(extensions, property_count, properties);
}

VkResult LayerBase::GetPhysicalDeviceToolProperties(VkPhysicalDevice physical_device, uint32_t* tool_count,
                                                    VkPhysicalDeviceToolPropertiesEXT* tool_properties) {
    PFN_vkGetPhysicalDeviceToolPropertiesEXT downstream =
        GetDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceToolPropertiesEXT>(physical_device);
    if (!downstream) {
        downstream = GetDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceToolProperties>(physical_device);
    }
    return GetPhysicalDeviceToolPropertiesWithDownstream(physical_device, tool_count, tool_properties, downstream);
}

VkResult LayerBase::GetPhysicalDeviceToolPropertiesWithDownstream(
    VkPhysicalDevice physical_device, uint32_t* tool_count, VkPhysicalDeviceToolPropertiesEXT* tool_properties,
    PFN_vkGetPhysicalDeviceToolPropertiesEXT downstream_function) {
    assert(tool_count != nullptr);

    const LayerManifest* manifest = GetLayerManifest();

    std::vector<VkPhysicalDeviceToolPropertiesEXT> tools;
    if (downstream_function) {
        uint32_t downstream_count = 0;
        VkResult result = downstream_function(physical_device, &downstream_count, nullptr);
        if (result != VK_SUCCESS && result != VK_INCOMPLETE) {
            return result;
        }
        if (downstream_count > 0) {
            uint32_t allocated_count = downstream_count;
            tools.resize(allocated_count);
            for (auto& tool : tools) {
                tool.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TOOL_PROPERTIES_EXT;
                tool.pNext = nullptr;
            }
            result = downstream_function(physical_device, &downstream_count, tools.data());
            if (result != VK_SUCCESS && result != VK_INCOMPLETE) {
                return result;
            }
            tools.resize(std::min(downstream_count, allocated_count));
        }
    }

    if (manifest && manifest->tool_properties.has_value()) {
        tools.push_back(*manifest->tool_properties);
    }

    ProcessToolProperties(physical_device, tools);

    return CopyEnumerationProperties(tools, tool_count, tool_properties);
}

void LayerBase::ProcessInstanceExtensions(const char*, std::vector<VkExtensionProperties>&) const {}

void LayerBase::ProcessDeviceExtensions(VkPhysicalDevice, const char*, std::vector<VkExtensionProperties>&) const {}

void LayerBase::ProcessToolProperties(VkPhysicalDevice, std::vector<VkPhysicalDeviceToolPropertiesEXT>&) const {}

bool LayerBase::HasToolProperties() const {
    const LayerManifest* manifest = GetLayerManifest();
    return manifest && manifest->tool_properties.has_value();
}

void LayerBase::PreCreateInstance(VkInstanceCreateInfo*, const VkAllocationCallbacks*) {}
void LayerBase::PostCreateInstance(VkInstance, const VkInstanceCreateInfo*, const VkAllocationCallbacks*) {}
void LayerBase::PreDestroyInstance(VkInstance, const VkAllocationCallbacks*) {}

void LayerBase::PreCreateDevice(VkPhysicalDevice, VkDeviceCreateInfo*, const VkAllocationCallbacks*) {}
void LayerBase::PostCreateDevice(VkDevice, VkPhysicalDevice, const VkDeviceCreateInfo*, const VkAllocationCallbacks*) {}
void LayerBase::PreDestroyDevice(VkDevice, const VkAllocationCallbacks*) {}

PFN_vkVoidFunction LayerBase::GetProvidedInstanceCommand(VkInstance, const char*) { return nullptr; }

PFN_vkVoidFunction LayerBase::GetProvidedDeviceCommand(VkDevice, const char*) { return nullptr; }

PFN_vkVoidFunction LayerBase::GetLayerInstanceCommand(VkInstance, const char*) { return nullptr; }

PFN_vkVoidFunction LayerBase::GetLayerDeviceCommand(VkDevice, const char*) { return nullptr; }

PFN_vkVoidFunction LayerBase::GetBuiltInInstanceCommand(const char* command_name) const {
    if (std::strcmp(command_name, "vkGetInstanceProcAddr") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchGetInstanceProcAddr);
    }
    if (std::strcmp(command_name, "vkCreateInstance") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchCreateInstance);
    }
    if (std::strcmp(command_name, "vkDestroyInstance") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchDestroyInstance);
    }
    if (std::strcmp(command_name, "vkCreateDevice") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchCreateDevice);
    }
    if (std::strcmp(command_name, "vkEnumerateInstanceExtensionProperties") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchEnumerateInstanceExtensionProperties);
    }
    if (std::strcmp(command_name, "vkEnumerateInstanceLayerProperties") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchEnumerateInstanceLayerProperties);
    }
    if (std::strcmp(command_name, "vkEnumerateDeviceLayerProperties") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchEnumerateDeviceLayerProperties);
    }
    if (std::strcmp(command_name, "vkEnumerateDeviceExtensionProperties") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchEnumerateDeviceExtensionProperties);
    }
    if (std::strcmp(command_name, "vkGetPhysicalDeviceToolPropertiesEXT") == 0 ||
        std::strcmp(command_name, "vkGetPhysicalDeviceToolProperties") == 0) {
        if (HasToolProperties()) {
            return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchGetPhysicalDeviceToolProperties);
        }
    }
    return nullptr;
}

PFN_vkVoidFunction LayerBase::GetBuiltInDeviceCommand(const char* command_name) {
    if (std::strcmp(command_name, "vkGetDeviceProcAddr") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchGetDeviceProcAddr);
    }
    if (std::strcmp(command_name, "vkDestroyDevice") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&LayerBase::DispatchDestroyDevice);
    }
    return nullptr;
}

PFN_vkVoidFunction LayerBase::GetUngatedInstanceCommand(VkInstance instance, const char* command_name) {
    assert(command_name != nullptr);
    if (PFN_vkVoidFunction builtin = GetBuiltInInstanceCommand(command_name)) {
        return builtin;
    }
    return GetProvidedInstanceCommand(instance, command_name);
}

PFN_vkVoidFunction LayerBase::GetUngatedDeviceCommand(VkDevice device, const char* command_name) {
    assert(command_name != nullptr);
    if (PFN_vkVoidFunction builtin = GetBuiltInDeviceCommand(command_name)) {
        return builtin;
    }
    return GetProvidedDeviceCommand(device, command_name);
}

PFN_vkVoidFunction LayerBase::GetGlobalInstanceCommand(const char* command_name) {
    assert(command_name != nullptr);
    if (PFN_vkVoidFunction command = GetUngatedInstanceCommand(VK_NULL_HANDLE, command_name)) {
        return command;
    }
    return GetLayerInstanceCommand(VK_NULL_HANDLE, command_name);
}

PFN_vkVoidFunction LayerBase::GetInstanceProcAddr(VkInstance instance, const char* command_name) {
    if (!command_name) {
        return nullptr;
    }

    if (instance == VK_NULL_HANDLE) {
        if (!IsGlobalCommand(command_name)) {
            return nullptr;
        }
        return GetGlobalInstanceCommand(command_name);
    }

    if (PFN_vkVoidFunction command = GetUngatedInstanceCommand(instance, command_name)) {
        return command;
    }
    if (PFN_vkVoidFunction command = GetUngatedDeviceCommand(VK_NULL_HANDLE, command_name)) {
        return command;
    }

    PFN_vkVoidFunction downstream =
        DispatchDownstreamOr<&VkuInstanceDispatchTable::GetInstanceProcAddr>(nullptr, instance, command_name);
    if (downstream == nullptr) {
        return nullptr;
    }
    if (PFN_vkVoidFunction command = GetLayerInstanceCommand(instance, command_name)) {
        return command;
    }
    if (PFN_vkVoidFunction command = GetLayerDeviceCommand(VK_NULL_HANDLE, command_name)) {
        return command;
    }
    return downstream;
}

PFN_vkVoidFunction LayerBase::GetDeviceProcAddr(VkDevice device, const char* command_name) {
    if (!command_name || device == VK_NULL_HANDLE) {
        return nullptr;
    }

    if (PFN_vkVoidFunction command = GetUngatedDeviceCommand(device, command_name)) {
        return command;
    }

    PFN_vkVoidFunction downstream =
        DispatchDownstreamOr<&VkuDeviceDispatchTable::GetDeviceProcAddr>(nullptr, device, command_name);
    if (downstream == nullptr) {
        return nullptr;
    }
    if (PFN_vkVoidFunction command = GetLayerDeviceCommand(device, command_name)) {
        return command;
    }
    return downstream;
}

}  // namespace layersvt
