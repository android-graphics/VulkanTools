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

#include "limit_extensions.h"

#include <cassert>
#include <cctype>
#include <charconv>
#include <cstdio>
#include <cstring>
#include <string_view>
#include <system_error>
#include <unordered_map>
#include <utility>

#include <vulkan/layer/vk_layer_settings.hpp>

#include "common/dispatch_downstream.h"

namespace layersvt {

namespace {

const LayerManifest kManifest{
    .layer_name = "VK_LAYER_GOOGLE_LimitExtensions",
    .description = "Google Vulkan LimitExtensions Layer",
    .spec_version = VK_MAKE_VERSION(1, 4, VK_HEADER_VERSION),
    .implementation_version = 1,
    .instance_extensions = {
        {VK_EXT_LAYER_SETTINGS_EXTENSION_NAME, VK_EXT_LAYER_SETTINGS_SPEC_VERSION},
    },
    .device_extensions = {},
    .tool_properties = std::nullopt,
};

const std::unordered_map<std::string_view, uint32_t> kPromotedExtensions = {
    // Vulkan 1.1 Core
    {"VK_KHR_16bit_storage", VK_API_VERSION_1_1},
    {"VK_KHR_bind_memory2", VK_API_VERSION_1_1},
    {"VK_KHR_dedicated_allocation", VK_API_VERSION_1_1},
    {"VK_KHR_descriptor_update_template", VK_API_VERSION_1_1},
    {"VK_KHR_device_group", VK_API_VERSION_1_1},
    {"VK_KHR_device_group_creation", VK_API_VERSION_1_1},
    {"VK_KHR_external_fence", VK_API_VERSION_1_1},
    {"VK_KHR_external_fence_capabilities", VK_API_VERSION_1_1},
    {"VK_KHR_external_memory", VK_API_VERSION_1_1},
    {"VK_KHR_external_memory_capabilities", VK_API_VERSION_1_1},
    {"VK_KHR_external_semaphore", VK_API_VERSION_1_1},
    {"VK_KHR_external_semaphore_capabilities", VK_API_VERSION_1_1},
    {"VK_KHR_get_memory_requirements2", VK_API_VERSION_1_1},
    {"VK_KHR_get_physical_device_properties2", VK_API_VERSION_1_1},
    {"VK_KHR_maintenance1", VK_API_VERSION_1_1},
    {"VK_KHR_maintenance2", VK_API_VERSION_1_1},
    {"VK_KHR_maintenance3", VK_API_VERSION_1_1},
    {"VK_KHR_multiview", VK_API_VERSION_1_1},
    {"VK_KHR_relaxed_block_layout", VK_API_VERSION_1_1},
    {"VK_KHR_sampler_ycbcr_conversion", VK_API_VERSION_1_1},
    {"VK_KHR_shader_draw_parameters", VK_API_VERSION_1_1},
    {"VK_KHR_storage_buffer_storage_class", VK_API_VERSION_1_1},
    {"VK_KHR_variable_pointers", VK_API_VERSION_1_1},

    // Vulkan 1.2 Core
    {"VK_KHR_8bit_storage", VK_API_VERSION_1_2},
    {"VK_KHR_buffer_device_address", VK_API_VERSION_1_2},
    {"VK_KHR_create_renderpass2", VK_API_VERSION_1_2},
    {"VK_KHR_depth_stencil_resolve", VK_API_VERSION_1_2},
    {"VK_KHR_draw_indirect_count", VK_API_VERSION_1_2},
    {"VK_AMD_draw_indirect_count", VK_API_VERSION_1_2},  // Promoted through VK_KHR_draw_indirect_count.
    {"VK_KHR_driver_properties", VK_API_VERSION_1_2},
    {"VK_KHR_image_format_list", VK_API_VERSION_1_2},
    {"VK_KHR_imageless_framebuffer", VK_API_VERSION_1_2},
    {"VK_KHR_sampler_mirror_clamp_to_edge", VK_API_VERSION_1_2},
    {"VK_KHR_separate_depth_stencil_layouts", VK_API_VERSION_1_2},
    {"VK_KHR_shader_atomic_int64", VK_API_VERSION_1_2},
    {"VK_KHR_shader_float16_int8", VK_API_VERSION_1_2},
    {"VK_KHR_shader_float_controls", VK_API_VERSION_1_2},
    {"VK_KHR_shader_subgroup_extended_types", VK_API_VERSION_1_2},
    {"VK_KHR_spirv_1_4", VK_API_VERSION_1_2},
    {"VK_KHR_timeline_semaphore", VK_API_VERSION_1_2},
    {"VK_KHR_uniform_buffer_standard_layout", VK_API_VERSION_1_2},
    {"VK_KHR_vulkan_memory_model", VK_API_VERSION_1_2},
    {"VK_EXT_descriptor_indexing", VK_API_VERSION_1_2},
    {"VK_EXT_host_query_reset", VK_API_VERSION_1_2},
    {"VK_EXT_sampler_filter_minmax", VK_API_VERSION_1_2},
    {"VK_EXT_scalar_block_layout", VK_API_VERSION_1_2},
    {"VK_EXT_separate_stencil_usage", VK_API_VERSION_1_2},
    {"VK_EXT_shader_viewport_index_layer", VK_API_VERSION_1_2},

    // Vulkan 1.3 Core
    {"VK_KHR_copy_commands2", VK_API_VERSION_1_3},
    {"VK_KHR_dynamic_rendering", VK_API_VERSION_1_3},
    {"VK_KHR_format_feature_flags2", VK_API_VERSION_1_3},
    {"VK_KHR_maintenance4", VK_API_VERSION_1_3},
    {"VK_KHR_shader_integer_dot_product", VK_API_VERSION_1_3},
    {"VK_KHR_shader_non_semantic_info", VK_API_VERSION_1_3},
    {"VK_KHR_shader_terminate_invocation", VK_API_VERSION_1_3},
    {"VK_KHR_synchronization2", VK_API_VERSION_1_3},
    {"VK_KHR_zero_initialize_workgroup_memory", VK_API_VERSION_1_3},
    {"VK_EXT_4444_formats", VK_API_VERSION_1_3},
    {"VK_EXT_extended_dynamic_state", VK_API_VERSION_1_3},
    {"VK_EXT_extended_dynamic_state2", VK_API_VERSION_1_3},
    {"VK_EXT_image_robustness", VK_API_VERSION_1_3},
    {"VK_EXT_inline_uniform_block", VK_API_VERSION_1_3},
    {"VK_EXT_pipeline_creation_cache_control", VK_API_VERSION_1_3},
    {"VK_EXT_pipeline_creation_feedback", VK_API_VERSION_1_3},
    {"VK_EXT_private_data", VK_API_VERSION_1_3},
    {"VK_EXT_shader_demote_to_helper_invocation", VK_API_VERSION_1_3},
    {"VK_EXT_subgroup_size_control", VK_API_VERSION_1_3},
    {"VK_EXT_texel_buffer_alignment", VK_API_VERSION_1_3},
    {"VK_EXT_texture_compression_astc_hdr", VK_API_VERSION_1_3},
    {"VK_EXT_tooling_info", VK_API_VERSION_1_3},
    {"VK_EXT_ycbcr_2plane_444_formats", VK_API_VERSION_1_3},

    // Vulkan 1.4 Core
    {"VK_KHR_maintenance5", VK_API_VERSION_1_4},
    {"VK_KHR_maintenance6", VK_API_VERSION_1_4},
    {"VK_KHR_push_descriptor", VK_API_VERSION_1_4},
    {"VK_KHR_dynamic_rendering_local_read", VK_API_VERSION_1_4},
    {"VK_KHR_global_priority", VK_API_VERSION_1_4},
    {"VK_EXT_global_priority", VK_API_VERSION_1_4},
    {"VK_EXT_global_priority_query", VK_API_VERSION_1_4},
    {"VK_KHR_line_rasterization", VK_API_VERSION_1_4},
    {"VK_EXT_line_rasterization", VK_API_VERSION_1_4},
    {"VK_KHR_load_store_op_none", VK_API_VERSION_1_4},
    {"VK_EXT_load_store_op_none", VK_API_VERSION_1_4},
    {"VK_KHR_index_type_uint8", VK_API_VERSION_1_4},
    {"VK_EXT_index_type_uint8", VK_API_VERSION_1_4},
    {"VK_KHR_shader_subgroup_rotate", VK_API_VERSION_1_4},
    {"VK_KHR_shader_float_controls2", VK_API_VERSION_1_4},
    {"VK_KHR_shader_expect_assume", VK_API_VERSION_1_4},
    {"VK_EXT_host_image_copy", VK_API_VERSION_1_4},
    {"VK_EXT_pipeline_protected_access", VK_API_VERSION_1_4},
    {"VK_EXT_pipeline_robustness", VK_API_VERSION_1_4},
    {"VK_KHR_vertex_attribute_divisor", VK_API_VERSION_1_4},
    {"VK_EXT_vertex_attribute_divisor", VK_API_VERSION_1_4},
    {"VK_KHR_map_memory2", VK_API_VERSION_1_4},
};

std::string_view TrimAsciiWhitespace(std::string_view text) {
    while (!text.empty() && std::isspace(static_cast<unsigned char>(text.front()))) {
        text.remove_prefix(1);
    }
    while (!text.empty() && std::isspace(static_cast<unsigned char>(text.back()))) {
        text.remove_suffix(1);
    }
    return text;
}

bool ParseDottedVulkanVersion(std::string_view text, uint32_t& out_version) {
    if (text.empty()) {
        return false;
    }

    uint32_t components[3] = {0, 0, 0};
    const char* cursor = text.data();
    const char* const end = text.data() + text.size();

    for (int index = 0; index < 3; ++index) {
        if (cursor == end || *cursor < '0' || *cursor > '9') {
            return false;
        }
        auto [parsed_end, error] = std::from_chars(cursor, end, components[index], 10);
        if (error != std::errc() || parsed_end == cursor) {
            return false;
        }
        cursor = parsed_end;
        if (cursor == end) {
            break;
        }
        if (*cursor != '.' || index == 2) {
            return false;
        }
        ++cursor;
        if (cursor == end) {
            return false;
        }
    }

    if (cursor != end) {
        return false;
    }

    // Vulkan API version bitfield widths: major (7 bits), minor (10 bits), patch (12 bits).
    constexpr uint32_t kMaxMajor = 127u;
    constexpr uint32_t kMaxMinor = 1023u;
    constexpr uint32_t kMaxPatch = 4095u;
    if (components[0] > kMaxMajor || components[1] > kMaxMinor || components[2] > kMaxPatch) {
        return false;
    }

    out_version = VK_MAKE_API_VERSION(0, components[0], components[1], components[2]);
    return true;
}

VKAPI_ATTR void VKAPI_CALL Hook_vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice,
                                                              VkPhysicalDeviceProperties* pProperties) {
    DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceProperties>(physicalDevice, pProperties);
    const LimitExtensions::Settings settings = LimitExtensions::Get().GetSettings(physicalDevice);
    LimitExtensions::ClampPhysicalDeviceProperties(pProperties, settings.target_version);
}

VKAPI_ATTR void VKAPI_CALL Hook_vkGetPhysicalDeviceProperties2(VkPhysicalDevice physicalDevice,
                                                               VkPhysicalDeviceProperties2* pProperties) {
    // Fall back to the VK_KHR_get_physical_device_properties2 alias and then to the core 1.0
    // query so that the output properties are always initialized.
    DispatchDownstreamOr<&VkuInstanceDispatchTable::GetPhysicalDeviceProperties2>(
        [physicalDevice, pProperties]() {
            DispatchDownstreamOr<&VkuInstanceDispatchTable::GetPhysicalDeviceProperties2KHR>(
                [physicalDevice, pProperties]() {
                    DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceProperties>(physicalDevice,
                                                                                               &pProperties->properties);
                },
                physicalDevice, pProperties);
        },
        physicalDevice, pProperties);
    const LimitExtensions::Settings settings = LimitExtensions::Get().GetSettings(physicalDevice);
    LimitExtensions::ClampPhysicalDeviceProperties(&pProperties->properties, settings.target_version);
}

template <typename CreateInfo>
bool RequestsDisallowedExtension(const LimitExtensions::Settings& settings, const CreateInfo& create_info) {
    if (create_info.enabledExtensionCount == 0 || create_info.ppEnabledExtensionNames == nullptr) {
        return false;
    }
    for (uint32_t i = 0; i < create_info.enabledExtensionCount; ++i) {
        if (!LimitExtensions::IsExtensionAllowed(create_info.ppEnabledExtensionNames[i], settings)) {
            return true;
        }
    }
    return false;
}

}  // namespace

LimitExtensions& LimitExtensions::Get() {
    assert(LayerBase::Get() != nullptr && "LayerBase instance must be initialized");
    return *static_cast<LimitExtensions*>(LayerBase::Get());
}

const LayerManifest* LimitExtensions::GetLayerManifest() const { return &kManifest; }

LimitExtensions::Settings LimitExtensions::GetSettings(VkPhysicalDevice physical_device) const {
    const VkInstance instance = GetVkInstance(physical_device);
    if (instance == VK_NULL_HANDLE) {
        return Settings{};
    }
    std::lock_guard<std::mutex> lock(mutex_);
    const auto it = instance_settings_.find(instance);
    if (it == instance_settings_.end()) {
        return Settings{};
    }
    return it->second;
}

std::unordered_set<std::string> LimitExtensions::ParseExtensionList(std::string_view extension_list) {
    std::unordered_set<std::string> result;
    size_t position = 0;
    while (position < extension_list.size()) {
        while (position < extension_list.size() &&
               (extension_list[position] == ',' || extension_list[position] == ':' || extension_list[position] == ';' ||
                std::isspace(static_cast<unsigned char>(extension_list[position])))) {
            ++position;
        }
        size_t start = position;
        while (position < extension_list.size() && extension_list[position] != ',' && extension_list[position] != ':' &&
               extension_list[position] != ';' && !std::isspace(static_cast<unsigned char>(extension_list[position]))) {
            ++position;
        }
        if (position > start) {
            result.emplace(extension_list.substr(start, position - start));
        }
    }
    return result;
}

uint32_t LimitExtensions::GetExtensionPromotedVersion(const char* extension_name) {
    if (!extension_name) return 0;
    auto it = kPromotedExtensions.find(extension_name);
    if (it != kPromotedExtensions.end()) {
        return it->second;
    }
    return 0;
}

bool LimitExtensions::IsExtensionAllowed(const char* extension_name, const Settings& settings) {
    if (!extension_name) return false;
    if (settings.disabled_extensions.contains(extension_name)) {
        return false;
    }
    return IsExtensionAllowed(extension_name, settings.target_version);
}

bool LimitExtensions::IsExtensionAllowed(const char* extension_name, uint32_t target_version) {
    if (!extension_name) return false;
    if (target_version == 0) return true;

    uint32_t promoted_version = GetExtensionPromotedVersion(extension_name);
    if (promoted_version == 0) {
        // Standalone / unpromoted extension: preserve it
        return true;
    }

    uint32_t target_major = VK_API_VERSION_MAJOR(target_version);
    uint32_t target_minor = VK_API_VERSION_MINOR(target_version);
    uint32_t promoted_major = VK_API_VERSION_MAJOR(promoted_version);
    uint32_t promoted_minor = VK_API_VERSION_MINOR(promoted_version);

    if (promoted_major < target_major) return true;
    if (promoted_major == target_major && promoted_minor <= target_minor) return true;
    return false;
}

void LimitExtensions::ClampPhysicalDeviceProperties(VkPhysicalDeviceProperties* properties, uint32_t target_version) {
    if (!properties || target_version == 0) return;
    const uint32_t device_major = VK_API_VERSION_MAJOR(properties->apiVersion);
    const uint32_t device_minor = VK_API_VERSION_MINOR(properties->apiVersion);
    const uint32_t device_patch = VK_API_VERSION_PATCH(properties->apiVersion);
    const uint32_t target_major = VK_API_VERSION_MAJOR(target_version);
    const uint32_t target_minor = VK_API_VERSION_MINOR(target_version);
    const uint32_t target_patch = VK_API_VERSION_PATCH(target_version);

    if (device_major > target_major || (device_major == target_major && device_minor > target_minor) ||
        (device_major == target_major && device_minor == target_minor && target_patch != 0 && device_patch > target_patch)) {
        properties->apiVersion = VK_MAKE_API_VERSION(0, target_major, target_minor, target_patch);
    }
}

uint32_t LimitExtensions::ParseVulkanVersion(const std::string& version_string) {
    const std::string_view trimmed = TrimAsciiWhitespace(version_string);
    if (trimmed.empty()) {
        return VK_API_VERSION_1_3;
    }

    std::string normalized(trimmed);
    for (char& character : normalized) {
        // std::tolower has undefined behavior for a negative value that is not EOF.
        character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    }

    if (normalized == "none" || normalized == "max" || normalized == "all" || normalized == "0") {
        return 0;
    }

    if (normalized.starts_with("0x")) {
        uint32_t packed_version = 0;
        const char* hex_end = normalized.data() + normalized.size();
        auto [parsed_end, error] = std::from_chars(normalized.data() + 2, hex_end, packed_version, 16);
        const bool valid_packed =
            packed_version == 0 || (VK_API_VERSION_VARIANT(packed_version) == 0 && VK_API_VERSION_MAJOR(packed_version) != 0);
        if (error == std::errc() && parsed_end == hex_end && valid_packed) {
            return packed_version;
        }
    } else {
        std::string_view version_part = normalized;
        for (std::string_view prefix : {"vk_api_version_", "vk_version_", "vulkan "}) {
            if (version_part.starts_with(prefix)) {
                version_part.remove_prefix(prefix.size());
                break;
            }
        }
        std::string dotted(version_part);
        for (char& character : dotted) {
            if (character == '_') {
                character = '.';
            }
        }
        uint32_t parsed_version = 0;
        if (ParseDottedVulkanVersion(dotted, parsed_version) &&
            (parsed_version == 0 || VK_API_VERSION_MAJOR(parsed_version) != 0)) {
            return parsed_version;
        }
    }

    fprintf(stderr, "LimitExtensions: Invalid version '%s', limiting to Vulkan 1.3\n", version_string.c_str());
    return VK_API_VERSION_1_3;
}

PFN_vkVoidFunction LimitExtensions::GetLayerInstanceCommand(VkInstance /*instance*/, const char* name) {
    assert(name != nullptr);
    if (std::strcmp(name, "vkGetPhysicalDeviceProperties") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(Hook_vkGetPhysicalDeviceProperties);
    }
    if (std::strcmp(name, "vkGetPhysicalDeviceProperties2") == 0 || std::strcmp(name, "vkGetPhysicalDeviceProperties2KHR") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(Hook_vkGetPhysicalDeviceProperties2);
    }
    return nullptr;
}

LimitExtensions::Settings LimitExtensions::ReadSettings(const VkInstanceCreateInfo* create_info,
                                                        const VkAllocationCallbacks* allocator) {
    Settings settings;
    VkuLayerSettingSet setting_set = VK_NULL_HANDLE;
    const VkLayerSettingsCreateInfoEXT* settings_create_info =
        create_info != nullptr ? vkuFindLayerSettingsCreateInfo(create_info) : nullptr;
    vkuCreateLayerSettingSet(kManifest.layer_name, settings_create_info, allocator, nullptr, &setting_set);

    if (setting_set != VK_NULL_HANDLE) {
        constexpr const char* kSettingVersion = "version";
        if (vkuHasLayerSetting(setting_set, kSettingVersion)) {
            std::string version_string;
            vkuGetLayerSettingValue(setting_set, kSettingVersion, version_string);
            settings.target_version = ParseVulkanVersion(version_string);
        }

        constexpr const char* kSettingDisableExtensions = "disable_extensions";
        if (vkuHasLayerSetting(setting_set, kSettingDisableExtensions)) {
            std::vector<std::string> setting_values;
            vkuGetLayerSettingValues(setting_set, kSettingDisableExtensions, setting_values);
            for (const std::string& entry : setting_values) {
                for (const std::string& extension_name : ParseExtensionList(entry)) {
                    settings.disabled_extensions.insert(extension_name);
                }
            }
        }
        vkuDestroyLayerSettingSet(setting_set, allocator);
    }
    return settings;
}

VkResult LimitExtensions::CreateInstance(const VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator,
                                         VkInstance* instance) {
    if (!create_info || !instance) {
        return LayerBase::CreateInstance(create_info, allocator, instance);
    }
    const Settings settings = ReadSettings(create_info, allocator);
    if (RequestsDisallowedExtension(settings, *create_info)) {
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }
    return LayerBase::CreateInstance(create_info, allocator, instance);
}

VkResult LimitExtensions::CreateDevice(VkPhysicalDevice physical_device, const VkDeviceCreateInfo* create_info,
                                       const VkAllocationCallbacks* allocator, VkDevice* device) {
    if (physical_device == VK_NULL_HANDLE || !create_info || !device || GetVkInstance(physical_device) == VK_NULL_HANDLE) {
        return LayerBase::CreateDevice(physical_device, create_info, allocator, device);
    }
    const Settings settings = GetSettings(physical_device);
    if (RequestsDisallowedExtension(settings, *create_info)) {
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }
    return LayerBase::CreateDevice(physical_device, create_info, allocator, device);
}

void LimitExtensions::PostCreateInstance(VkInstance instance, const VkInstanceCreateInfo* create_info,
                                         const VkAllocationCallbacks* allocator) {
    Settings settings = ReadSettings(create_info, allocator);
    std::lock_guard<std::mutex> lock(mutex_);
    instance_settings_.insert_or_assign(instance, std::move(settings));
}

void LimitExtensions::PreDestroyInstance(VkInstance instance, const VkAllocationCallbacks* /*allocator*/) {
    std::lock_guard<std::mutex> lock(mutex_);
    instance_settings_.erase(instance);
}

void LimitExtensions::ProcessDeviceExtensions(VkPhysicalDevice physical_device, const char* layer_name,
                                              std::vector<VkExtensionProperties>& extensions) const {
    if (layer_name != nullptr) {
        return;
    }
    const Settings settings = GetSettings(physical_device);
    if (settings.target_version != 0 || !settings.disabled_extensions.empty()) {
        std::erase_if(extensions,
                      [&settings](const VkExtensionProperties& ext) { return !IsExtensionAllowed(ext.extensionName, settings); });
    }
}

}  // namespace layersvt
