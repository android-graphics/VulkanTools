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

#include "common/layer_base.h"
#include "common/layer_manifest.h"
#include "layer_base_test_peer.h"
#include <gtest/gtest.h>
#include <vulkan/vk_layer.h>
#include <vulkan/vulkan.h>

#include <cstdint>
#include <cstring>

namespace layersvt {
namespace {

class EntrypointsTestLayer : public LayerBase {
   public:
    explicit EntrypointsTestLayer(const LayerManifest* manifest) : manifest_(manifest) {}
    ~EntrypointsTestLayer() override = default;

    [[nodiscard]] const LayerManifest* GetLayerManifest() const override { return manifest_; }

   private:
    const LayerManifest* manifest_;
};

TEST(LayerEntrypointsTest, ForwardingCalls) {
    LayerManifest manifest{
        .layer_name = "VK_LAYER_TEST_Entrypoints",
    };
    EntrypointsTestLayer test_layer(&manifest);
    uint32_t property_count = 0;

    EXPECT_EQ(::vkEnumerateInstanceLayerProperties(&property_count, nullptr), VK_SUCCESS);
    EXPECT_EQ(::vkEnumerateInstanceExtensionProperties("VK_LAYER_TEST_Entrypoints", &property_count, nullptr), VK_SUCCESS);
    EXPECT_EQ(::vkEnumerateInstanceExtensionProperties(nullptr, &property_count, nullptr), VK_ERROR_LAYER_NOT_PRESENT);
    EXPECT_EQ(::vkEnumerateDeviceLayerProperties(VK_NULL_HANDLE, &property_count, nullptr), VK_SUCCESS);
    EXPECT_EQ(::vkEnumerateDeviceExtensionProperties(VK_NULL_HANDLE, nullptr, &property_count, nullptr), VK_SUCCESS);

    EXPECT_NE(::vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkGetInstanceProcAddr"), nullptr);
    EXPECT_EQ(::vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkUnknownFunction"), nullptr);
    EXPECT_EQ(::vkGetDeviceProcAddr(VK_NULL_HANDLE, "vkUnknownFunction"), nullptr);

    VkNegotiateLayerInterface version_interface{
        .sType = LAYER_NEGOTIATE_INTERFACE_STRUCT,
        .pNext = nullptr,
        .loaderLayerInterfaceVersion = 2,
    };
    EXPECT_EQ(::vkNegotiateLoaderLayerInterfaceVersion(&version_interface), VK_SUCCESS);
    EXPECT_EQ(version_interface.loaderLayerInterfaceVersion, 2u);
    EXPECT_NE(version_interface.pfnGetInstanceProcAddr, nullptr);
    EXPECT_NE(version_interface.pfnGetDeviceProcAddr, nullptr);

    VkNegotiateLayerInterface version_one_interface{
        .sType = LAYER_NEGOTIATE_INTERFACE_STRUCT,
        .pNext = nullptr,
        .loaderLayerInterfaceVersion = 1,
    };
    EXPECT_EQ(::vkNegotiateLoaderLayerInterfaceVersion(&version_one_interface), VK_SUCCESS);
    EXPECT_EQ(version_one_interface.loaderLayerInterfaceVersion, 1u);

    VkNegotiateLayerInterface unsupported_version_interface{
        .sType = LAYER_NEGOTIATE_INTERFACE_STRUCT,
        .pNext = nullptr,
        .loaderLayerInterfaceVersion = 0,
    };
    EXPECT_EQ(::vkNegotiateLoaderLayerInterfaceVersion(&unsupported_version_interface), VK_ERROR_INITIALIZATION_FAILED);
}

class OverriddenEntrypointsTestLayer : public LayerBase {
   public:
    explicit OverriddenEntrypointsTestLayer(const LayerManifest* manifest) : manifest_(manifest) {}
    ~OverriddenEntrypointsTestLayer() override = default;

    [[nodiscard]] const LayerManifest* GetLayerManifest() const override { return manifest_; }

    int override_calls = 0;
    VkInstance last_instance = VK_NULL_HANDLE;
    VkDevice last_device = VK_NULL_HANDLE;
    VkPhysicalDevice last_physical_device = VK_NULL_HANDLE;

    static inline auto shadow_sentinel = reinterpret_cast<PFN_vkVoidFunction>(static_cast<uintptr_t>(0xBAD0BEEF));

   protected:
    PFN_vkVoidFunction GetInstanceProcAddr(VkInstance instance, const char* command_name) override {
        ++override_calls;
        last_instance = instance;
        if (command_name && std::strcmp(command_name, "vkInterceptedGipaSentinel") == 0) {
            return nullptr;
        }
        return LayerBase::GetInstanceProcAddr(instance, command_name);
    }

    PFN_vkVoidFunction GetDeviceProcAddr(VkDevice device, const char* command_name) override {
        ++override_calls;
        last_device = device;
        if (command_name && std::strcmp(command_name, "vkInterceptedGdpaSentinel") == 0) {
            return nullptr;
        }
        return LayerBase::GetDeviceProcAddr(device, command_name);
    }

    VkResult CreateInstance(const VkInstanceCreateInfo*, const VkAllocationCallbacks*, VkInstance*) override {
        ++override_calls;
        return VK_EVENT_SET;
    }

    void DestroyInstance(VkInstance instance, const VkAllocationCallbacks*) override {
        ++override_calls;
        last_instance = instance;
    }

    VkResult CreateDevice(VkPhysicalDevice physical_device, const VkDeviceCreateInfo*, const VkAllocationCallbacks*,
                          VkDevice*) override {
        ++override_calls;
        last_physical_device = physical_device;
        return VK_EVENT_SET;
    }

    void DestroyDevice(VkDevice device, const VkAllocationCallbacks*) override {
        ++override_calls;
        last_device = device;
    }

    VkResult EnumerateInstanceLayerProperties(uint32_t*, VkLayerProperties*) override {
        ++override_calls;
        return VK_INCOMPLETE;
    }

    VkResult EnumerateInstanceExtensionProperties(const char*, uint32_t*, VkExtensionProperties*) override {
        ++override_calls;
        return VK_INCOMPLETE;
    }

    VkResult EnumerateDeviceLayerProperties(VkPhysicalDevice physical_device, uint32_t*, VkLayerProperties*) override {
        ++override_calls;
        last_physical_device = physical_device;
        return VK_INCOMPLETE;
    }

    VkResult EnumerateDeviceExtensionProperties(VkPhysicalDevice physical_device, const char*, uint32_t*,
                                                VkExtensionProperties*) override {
        ++override_calls;
        last_physical_device = physical_device;
        return VK_INCOMPLETE;
    }

    VkResult GetPhysicalDeviceToolProperties(VkPhysicalDevice physical_device, uint32_t*,
                                             VkPhysicalDeviceToolPropertiesEXT*) override {
        ++override_calls;
        last_physical_device = physical_device;
        return VK_INCOMPLETE;
    }

    // Attempt to shadow built-in commands via GetProvided*Command and GetLayer*Command;
    // LayerBase must evaluate built-in Dispatch* thunks before both hook tiers.
    PFN_vkVoidFunction GetProvidedInstanceCommand(VkInstance, const char* name) override {
        return std::strcmp(name, "vkCreateInstance") == 0 ? shadow_sentinel : nullptr;
    }
    PFN_vkVoidFunction GetProvidedDeviceCommand(VkDevice, const char* name) override {
        return std::strcmp(name, "vkDestroyDevice") == 0 ? shadow_sentinel : nullptr;
    }
    PFN_vkVoidFunction GetLayerInstanceCommand(VkInstance, const char* name) override {
        return std::strcmp(name, "vkDestroyInstance") == 0 ? shadow_sentinel : nullptr;
    }
    PFN_vkVoidFunction GetLayerDeviceCommand(VkDevice, const char* name) override {
        return std::strcmp(name, "vkGetDeviceProcAddr") == 0 ? shadow_sentinel : nullptr;
    }

   private:
    const LayerManifest* manifest_;
};

class OverriddenEntrypointsTest : public ::testing::Test {
   protected:
    LayerManifest manifest_{
        .layer_name = "VK_LAYER_TEST_Entrypoints",
    };
    OverriddenEntrypointsTestLayer test_layer_{&manifest_};
};

TEST_F(OverriddenEntrypointsTest, ExportedSymbolsRouteThroughVirtualOverrides) {
    uint32_t count = 0;

    auto instance = reinterpret_cast<VkInstance>(static_cast<uintptr_t>(0x1234));
    auto device = reinterpret_cast<VkDevice>(static_cast<uintptr_t>(0x5678));
    // The physical device is not registered. The override must receive it unchanged.
    auto physical_device = reinterpret_cast<VkPhysicalDevice>(static_cast<uintptr_t>(0x9ABC));

    EXPECT_EQ(::vkGetInstanceProcAddr(instance, "vkInterceptedGipaSentinel"), nullptr);
    EXPECT_EQ(test_layer_.last_instance, instance);
    EXPECT_EQ(::vkGetDeviceProcAddr(device, "vkInterceptedGdpaSentinel"), nullptr);
    EXPECT_EQ(test_layer_.last_device, device);
    EXPECT_EQ(::vkEnumerateInstanceLayerProperties(&count, nullptr), VK_INCOMPLETE);
    EXPECT_EQ(::vkEnumerateInstanceExtensionProperties(nullptr, &count, nullptr), VK_INCOMPLETE);
    EXPECT_EQ(::vkEnumerateDeviceLayerProperties(physical_device, &count, nullptr), VK_INCOMPLETE);
    EXPECT_EQ(test_layer_.last_physical_device, physical_device);
    test_layer_.last_physical_device = VK_NULL_HANDLE;
    EXPECT_EQ(::vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &count, nullptr), VK_INCOMPLETE);
    EXPECT_EQ(test_layer_.last_physical_device, physical_device);
    EXPECT_EQ(test_layer_.override_calls, 6);
}

// Built-in commands queried via GIPA return Dispatch* thunks (not shadow_sentinel)
// and invoke the virtual overrides when called.
TEST_F(OverriddenEntrypointsTest, InstanceProcAddrThunksRouteThroughVirtualOverrides) {
    manifest_.tool_properties = VkPhysicalDeviceToolPropertiesEXT{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TOOL_PROPERTIES_EXT,
    };
    uint32_t count = 0;

    auto instance = reinterpret_cast<VkInstance>(static_cast<uintptr_t>(0x1234));
    // The physical device is not registered. The override must receive it unchanged.
    auto physical_device = reinterpret_cast<VkPhysicalDevice>(static_cast<uintptr_t>(0x9ABC));

    auto pfn_gipa =
        reinterpret_cast<PFN_vkGetInstanceProcAddr>(::vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkGetInstanceProcAddr"));
    ASSERT_NE(pfn_gipa, nullptr);
    test_layer_.last_instance = VK_NULL_HANDLE;
    int calls_before = test_layer_.override_calls;
    EXPECT_EQ(pfn_gipa(instance, "vkInterceptedGipaSentinel"), nullptr);
    EXPECT_EQ(test_layer_.last_instance, instance);
    EXPECT_EQ(test_layer_.override_calls, calls_before + 1);

    auto pfn_create_instance =
        reinterpret_cast<PFN_vkCreateInstance>(::vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkCreateInstance"));
    ASSERT_NE(pfn_create_instance, nullptr);
    ASSERT_NE(reinterpret_cast<PFN_vkVoidFunction>(pfn_create_instance), OverriddenEntrypointsTestLayer::shadow_sentinel);
    EXPECT_EQ(pfn_create_instance(nullptr, nullptr, nullptr), VK_EVENT_SET);

    auto pfn_destroy_instance =
        reinterpret_cast<PFN_vkDestroyInstance>(::vkGetInstanceProcAddr(instance, "vkDestroyInstance"));
    ASSERT_NE(pfn_destroy_instance, nullptr);
    ASSERT_NE(reinterpret_cast<PFN_vkVoidFunction>(pfn_destroy_instance), OverriddenEntrypointsTestLayer::shadow_sentinel);
    test_layer_.last_instance = VK_NULL_HANDLE;
    pfn_destroy_instance(instance, nullptr);
    EXPECT_EQ(test_layer_.last_instance, instance);

    auto pfn_create_device = reinterpret_cast<PFN_vkCreateDevice>(::vkGetInstanceProcAddr(instance, "vkCreateDevice"));
    ASSERT_NE(pfn_create_device, nullptr);
    test_layer_.last_physical_device = VK_NULL_HANDLE;
    EXPECT_EQ(pfn_create_device(physical_device, nullptr, nullptr, nullptr), VK_EVENT_SET);
    EXPECT_EQ(test_layer_.last_physical_device, physical_device);

    auto pfn_enum_instance_layers = reinterpret_cast<PFN_vkEnumerateInstanceLayerProperties>(
        ::vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceLayerProperties"));
    ASSERT_NE(pfn_enum_instance_layers, nullptr);
    calls_before = test_layer_.override_calls;
    EXPECT_EQ(pfn_enum_instance_layers(&count, nullptr), VK_INCOMPLETE);
    EXPECT_EQ(test_layer_.override_calls, calls_before + 1);

    auto pfn_enum_instance_exts = reinterpret_cast<PFN_vkEnumerateInstanceExtensionProperties>(
        ::vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceExtensionProperties"));
    ASSERT_NE(pfn_enum_instance_exts, nullptr);
    calls_before = test_layer_.override_calls;
    EXPECT_EQ(pfn_enum_instance_exts(nullptr, &count, nullptr), VK_INCOMPLETE);
    EXPECT_EQ(test_layer_.override_calls, calls_before + 1);

    auto pfn_enum_device_layers = reinterpret_cast<PFN_vkEnumerateDeviceLayerProperties>(
        ::vkGetInstanceProcAddr(instance, "vkEnumerateDeviceLayerProperties"));
    ASSERT_NE(pfn_enum_device_layers, nullptr);
    test_layer_.last_physical_device = VK_NULL_HANDLE;
    calls_before = test_layer_.override_calls;
    EXPECT_EQ(pfn_enum_device_layers(physical_device, &count, nullptr), VK_INCOMPLETE);
    EXPECT_EQ(test_layer_.last_physical_device, physical_device);
    EXPECT_EQ(test_layer_.override_calls, calls_before + 1);

    auto pfn_enum_device_exts = reinterpret_cast<PFN_vkEnumerateDeviceExtensionProperties>(
        ::vkGetInstanceProcAddr(instance, "vkEnumerateDeviceExtensionProperties"));
    ASSERT_NE(pfn_enum_device_exts, nullptr);
    test_layer_.last_physical_device = VK_NULL_HANDLE;
    calls_before = test_layer_.override_calls;
    EXPECT_EQ(pfn_enum_device_exts(physical_device, nullptr, &count, nullptr), VK_INCOMPLETE);
    EXPECT_EQ(test_layer_.last_physical_device, physical_device);
    EXPECT_EQ(test_layer_.override_calls, calls_before + 1);

    auto pfn_tool_props = reinterpret_cast<PFN_vkGetPhysicalDeviceToolPropertiesEXT>(
        ::vkGetInstanceProcAddr(instance, "vkGetPhysicalDeviceToolPropertiesEXT"));
    ASSERT_NE(pfn_tool_props, nullptr);
    test_layer_.last_physical_device = VK_NULL_HANDLE;
    EXPECT_EQ(pfn_tool_props(physical_device, &count, nullptr), VK_INCOMPLETE);
    EXPECT_EQ(test_layer_.last_physical_device, physical_device);
}

// Built-in commands queried via GDPA return Dispatch* thunks (not shadow_sentinel)
// and invoke the virtual overrides when called.
TEST_F(OverriddenEntrypointsTest, DeviceProcAddrThunksRouteThroughVirtualOverrides) {
    auto device = reinterpret_cast<VkDevice>(static_cast<uintptr_t>(0x5678));

    auto pfn_gdpa = reinterpret_cast<PFN_vkGetDeviceProcAddr>(::vkGetDeviceProcAddr(device, "vkGetDeviceProcAddr"));
    ASSERT_NE(pfn_gdpa, nullptr);
    ASSERT_NE(reinterpret_cast<PFN_vkVoidFunction>(pfn_gdpa), OverriddenEntrypointsTestLayer::shadow_sentinel);
    test_layer_.last_device = VK_NULL_HANDLE;
    EXPECT_EQ(pfn_gdpa(device, "vkInterceptedGdpaSentinel"), nullptr);
    EXPECT_EQ(test_layer_.last_device, device);

    auto pfn_destroy_device = reinterpret_cast<PFN_vkDestroyDevice>(::vkGetDeviceProcAddr(device, "vkDestroyDevice"));
    ASSERT_NE(pfn_destroy_device, nullptr);
    ASSERT_NE(reinterpret_cast<PFN_vkVoidFunction>(pfn_destroy_device), OverriddenEntrypointsTestLayer::shadow_sentinel);
    test_layer_.last_device = VK_NULL_HANDLE;
    pfn_destroy_device(device, nullptr);
    EXPECT_EQ(test_layer_.last_device, device);
}

class DelegatingLifecycleTestLayer : public LayerBase {
   public:
    bool create_instance_override_called = false;
    bool destroy_instance_override_called = false;
    bool create_device_override_called = false;
    bool destroy_device_override_called = false;

    bool pre_create_instance_called = false;
    bool post_create_instance_called = false;
    bool pre_destroy_instance_called = false;
    bool pre_create_device_called = false;
    bool post_create_device_called = false;
    bool pre_destroy_device_called = false;

   protected:
    VkResult CreateInstance(const VkInstanceCreateInfo* create_info, const VkAllocationCallbacks* allocator,
                            VkInstance* instance) override {
        create_instance_override_called = true;
        return LayerBase::CreateInstance(create_info, allocator, instance);
    }

    void DestroyInstance(VkInstance instance, const VkAllocationCallbacks* allocator) override {
        destroy_instance_override_called = true;
        LayerBase::DestroyInstance(instance, allocator);
    }

    VkResult CreateDevice(VkPhysicalDevice physical_device, const VkDeviceCreateInfo* create_info,
                          const VkAllocationCallbacks* allocator, VkDevice* device) override {
        create_device_override_called = true;
        return LayerBase::CreateDevice(physical_device, create_info, allocator, device);
    }

    void DestroyDevice(VkDevice device, const VkAllocationCallbacks* allocator) override {
        destroy_device_override_called = true;
        LayerBase::DestroyDevice(device, allocator);
    }

    void PreCreateInstance(VkInstanceCreateInfo*, const VkAllocationCallbacks*) override {
        pre_create_instance_called = true;
    }

    void PostCreateInstance(VkInstance, const VkInstanceCreateInfo*, const VkAllocationCallbacks*) override {
        post_create_instance_called = true;
    }

    void PreDestroyInstance(VkInstance, const VkAllocationCallbacks*) override { pre_destroy_instance_called = true; }

    void PreCreateDevice(VkPhysicalDevice, VkDeviceCreateInfo*, const VkAllocationCallbacks*) override {
        pre_create_device_called = true;
    }

    void PostCreateDevice(VkDevice, VkPhysicalDevice, const VkDeviceCreateInfo*, const VkAllocationCallbacks*) override {
        post_create_device_called = true;
    }

    void PreDestroyDevice(VkDevice, const VkAllocationCallbacks*) override { pre_destroy_device_called = true; }
};

TEST(LayerEntrypointsTest, LifecycleOverridesDelegatingToBaseRegisterTablesAndRunHooks) {
    static void* mock_instance_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x11223344));
    static auto mock_instance_handle = reinterpret_cast<VkInstance>(&mock_instance_vtable);
    void* mock_physical_device_object = mock_instance_vtable;  // Shares the instance dispatch key.
    auto mock_physical_device = reinterpret_cast<VkPhysicalDevice>(&mock_physical_device_object);

    static void* mock_device_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x55667788));
    static auto mock_device_handle = reinterpret_cast<VkDevice>(&mock_device_vtable);

    PFN_vkGetInstanceProcAddr mock_get_instance_proc_addr = [](VkInstance, const char* function_name) -> PFN_vkVoidFunction {
        if (std::strcmp(function_name, "vkCreateInstance") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(
                +[](const VkInstanceCreateInfo*, const VkAllocationCallbacks*, VkInstance* instance_handle) -> VkResult {
                    *instance_handle = mock_instance_handle;
                    return VK_SUCCESS;
                });
        }
        if (std::strcmp(function_name, "vkDestroyInstance") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(+[](VkInstance, const VkAllocationCallbacks*) {});
        }
        if (std::strcmp(function_name, "vkCreateDevice") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(+[](VkPhysicalDevice, const VkDeviceCreateInfo*,
                                                            const VkAllocationCallbacks*, VkDevice* device_handle) -> VkResult {
                *device_handle = mock_device_handle;
                return VK_SUCCESS;
            });
        }
        return nullptr;
    };

    PFN_vkGetDeviceProcAddr mock_get_device_proc_addr = [](VkDevice, const char* function_name) -> PFN_vkVoidFunction {
        if (std::strcmp(function_name, "vkDestroyDevice") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(+[](VkDevice, const VkAllocationCallbacks*) {});
        }
        return nullptr;
    };

    VkLayerInstanceLink instance_layer_link{nullptr, mock_get_instance_proc_addr, nullptr};
    VkLayerInstanceCreateInfo instance_chain_info{
        VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO, nullptr, VK_LAYER_LINK_INFO, {&instance_layer_link}};
    VkInstanceCreateInfo instance_create_info{};
    instance_create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instance_create_info.pNext = &instance_chain_info;

    VkLayerDeviceLink device_layer_link{nullptr, mock_get_instance_proc_addr, mock_get_device_proc_addr};
    VkLayerDeviceCreateInfo device_chain_info{
        VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO, nullptr, VK_LAYER_LINK_INFO, {&device_layer_link}};
    VkDeviceCreateInfo device_create_info{};
    device_create_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    device_create_info.pNext = &device_chain_info;

    DelegatingLifecycleTestLayer layer;
    VkInstance instance = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;

    auto pfn_create_instance =
        reinterpret_cast<PFN_vkCreateInstance>(::vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkCreateInstance"));
    ASSERT_NE(pfn_create_instance, nullptr);
    EXPECT_EQ(pfn_create_instance(&instance_create_info, nullptr, &instance), VK_SUCCESS);
    EXPECT_EQ(instance, mock_instance_handle);
    EXPECT_TRUE(layer.create_instance_override_called);
    EXPECT_TRUE(layer.pre_create_instance_called);
    EXPECT_TRUE(layer.post_create_instance_called);
    EXPECT_NE(LayerBaseTestPeer::GetDispatchTableManager(layer).GetInstanceDispatchTable(instance), nullptr);

    auto pfn_create_device = reinterpret_cast<PFN_vkCreateDevice>(::vkGetInstanceProcAddr(instance, "vkCreateDevice"));
    ASSERT_NE(pfn_create_device, nullptr);
    EXPECT_EQ(pfn_create_device(mock_physical_device, &device_create_info, nullptr, &device), VK_SUCCESS);
    EXPECT_EQ(device, mock_device_handle);
    EXPECT_TRUE(layer.create_device_override_called);
    EXPECT_TRUE(layer.pre_create_device_called);
    EXPECT_TRUE(layer.post_create_device_called);
    EXPECT_NE(LayerBaseTestPeer::GetDispatchTableManager(layer).GetDeviceDispatchTable(device), nullptr);

    auto pfn_destroy_device = reinterpret_cast<PFN_vkDestroyDevice>(::vkGetDeviceProcAddr(device, "vkDestroyDevice"));
    ASSERT_NE(pfn_destroy_device, nullptr);
    pfn_destroy_device(device, nullptr);
    EXPECT_TRUE(layer.destroy_device_override_called);
    EXPECT_TRUE(layer.pre_destroy_device_called);
    EXPECT_EQ(LayerBaseTestPeer::GetDispatchTableManager(layer).GetDeviceDispatchTable(device), nullptr);

    auto pfn_destroy_instance =
        reinterpret_cast<PFN_vkDestroyInstance>(::vkGetInstanceProcAddr(instance, "vkDestroyInstance"));
    ASSERT_NE(pfn_destroy_instance, nullptr);
    pfn_destroy_instance(instance, nullptr);
    EXPECT_TRUE(layer.destroy_instance_override_called);
    EXPECT_TRUE(layer.pre_destroy_instance_called);
    EXPECT_EQ(LayerBaseTestPeer::GetDispatchTableManager(layer).GetInstanceDispatchTable(instance), nullptr);
}

class InstanceLayerPropertiesOnlyTestLayer : public LayerBase {
   public:
    explicit InstanceLayerPropertiesOnlyTestLayer(const LayerManifest* manifest) : manifest_(manifest) {}
    ~InstanceLayerPropertiesOnlyTestLayer() override = default;

    [[nodiscard]] const LayerManifest* GetLayerManifest() const override { return manifest_; }

   protected:
    VkResult EnumerateInstanceLayerProperties(uint32_t*, VkLayerProperties*) override { return VK_INCOMPLETE; }

   private:
    const LayerManifest* manifest_;
};

TEST(LayerEntrypointsTest, DeviceLayerPropertiesUseInstanceLayerPropertiesOverride) {
    LayerManifest manifest{.layer_name = "VK_LAYER_TEST_Entrypoints"};
    InstanceLayerPropertiesOnlyTestLayer test_layer(&manifest);
    uint32_t count = 0;

    auto physical_device = reinterpret_cast<VkPhysicalDevice>(static_cast<uintptr_t>(0x9ABC));

    EXPECT_EQ(::vkEnumerateDeviceLayerProperties(physical_device, &count, nullptr), VK_INCOMPLETE);
}

}  // namespace
}  // namespace layersvt
