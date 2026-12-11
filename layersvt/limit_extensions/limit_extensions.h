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

#include <cstdint>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <vulkan/vulkan.h>

#include "common/layer_base.h"
#include "common/layer_manifest.h"

namespace layersvt {

/**
 * Vulkan layer that limits exposed extensions and apiVersion per VkInstance.
 *
 * Settings are read per instance through Vulkan Layer Settings (VK_EXT_layer_settings,
 * vk_layer_settings.txt, or environment variables such as VK_LIMITEXTENSIONS_VERSION and
 * VK_LIMITEXTENSIONS_DISABLE_EXTENSIONS).
 *
 * Extensions promoted to core versions higher than the instance's target version — including
 * vendor and EXT predecessors promoted through core or KHR equivalents (e.g.
 * VK_AMD_draw_indirect_count, VK_EXT_line_rasterization) — as well as extensions listed in
 * disable_extensions are removed from device extension enumeration. Requests to enable a
 * disallowed extension during vkCreateInstance or vkCreateDevice fail with
 * VK_ERROR_EXTENSION_NOT_PRESENT. pNext chains are not modified. Standalone and unpromoted
 * extensions that are not explicitly disabled are preserved.
 *
 * Additionally, VkPhysicalDeviceProperties::apiVersion is clamped to the instance's target version.
 */
class LimitExtensions : public LayerBase {
   public:
    struct Settings {
        uint32_t target_version = VK_API_VERSION_1_3;
        std::unordered_set<std::string> disabled_extensions;
    };

    LimitExtensions() = default;
    static LimitExtensions& Get();

    /**
     * Returns the effective settings for the VkInstance owning physical_device,
     * or default Settings if the instance is not registered.
     */
    Settings GetSettings(VkPhysicalDevice physical_device) const;

    /**
     * Parses a comma, colon, semicolon, or whitespace-separated list of extension names.
     */
    static std::unordered_set<std::string> ParseExtensionList(std::string_view extension_list);

    /**
     * Checks if an extension is allowed under the given per-instance settings.
     */
    static bool IsExtensionAllowed(const char* extension_name, const Settings& settings);

    /**
     * Checks if an extension is allowed under a given target version.
     * Standalone/unpromoted extensions always return true.
     */
    static bool IsExtensionAllowed(const char* extension_name, uint32_t target_version);

    /**
     * Returns the Vulkan core version into which the extension was promoted, or 0 if unpromoted.
     */
    static uint32_t GetExtensionPromotedVersion(const char* extension_name);

    /**
     * Clamps physical device apiVersion to the specified target version.
     */
    static void ClampPhysicalDeviceProperties(VkPhysicalDeviceProperties* properties, uint32_t target_version);

    /**
     * Parses a Vulkan version string into a packed uint32_t API version.
     *
     * Trims surrounding ASCII whitespace and accepts "none", "max", "all", or "0" (returning 0 to
     * disable version limiting), packed hexadecimal values ("0x..."), or decimal major[.minor[.patch]]
     * strings with optional "VK_API_VERSION_", "VK_VERSION_", or "vulkan " prefixes and underscore
     * separators. Returns VK_API_VERSION_1_3 for empty/whitespace-only input. Logs an error to stderr
     * and returns VK_API_VERSION_1_3 for malformed or out-of-range input.
     */
    static uint32_t ParseVulkanVersion(const std::string& version_string);

   protected:
    const LayerManifest* GetLayerManifest() const override;

    PFN_vkVoidFunction GetLayerInstanceCommand(VkInstance instance, const char* name) override;

    VkResult CreateInstance(const VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator,
                            VkInstance* instance) override;
    VkResult CreateDevice(VkPhysicalDevice physical_device, const VkDeviceCreateInfo* create_info,
                          const VkAllocationCallbacks* allocator, VkDevice* device) override;

    void PostCreateInstance(VkInstance instance, const VkInstanceCreateInfo* create_info,
                            const VkAllocationCallbacks* allocator) override;
    void PreDestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator) override;

    void ProcessDeviceExtensions(VkPhysicalDevice physical_device, const char* layer_name,
                                 std::vector<VkExtensionProperties>& extensions) const override;

   private:
    static Settings ReadSettings(const VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator);

    mutable std::mutex mutex_;
    std::unordered_map<VkInstance, Settings> instance_settings_;
};

}  // namespace layersvt
