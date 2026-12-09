/*
 * Copyright (C) 2015-2026 Valve Corporation
 * Copyright (C) 2015-2026 LunarG, Inc.
 * Copyright (C) 2026 Google Inc.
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
#include "common/layer_manifest.h"

namespace screenshot {

class Screenshot : public layersvt::LayerBase {
   public:
    Screenshot();
    ~Screenshot() override;

   protected:
    const layersvt::LayerManifest* GetLayerManifest() const override;

    void PreCreateInstance(VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator) override;
    void PostCreateInstance(VkInstance instance, const VkInstanceCreateInfo* create_info,
                            const VkAllocationCallbacks* allocator) override;
    void PreDestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator) override;

    void PostCreateDevice(VkDevice device, VkPhysicalDevice physical_device, const VkDeviceCreateInfo* create_info,
                          const VkAllocationCallbacks* allocator) override;
    void PreDestroyDevice(VkDevice device, const VkAllocationCallbacks* allocator) override;

    PFN_vkVoidFunction GetLayerDeviceCommand(VkDevice device, const char* name) override;
};

}  // namespace screenshot
