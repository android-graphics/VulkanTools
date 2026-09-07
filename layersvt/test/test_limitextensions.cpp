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

#include "layer_test_helper.h"
#include "limit_extensions.h"
#include "test/common/layer_base_test_peer.h"

#include <vulkan/vulkan_core.h>
#include <gtest/gtest.h>

#include <cstring>
#include <string>
#include <unordered_set>
#include <vector>

static const char* kLayerName = "VK_LAYER_GOOGLE_LimitExtensions";

namespace layersvt {

namespace {

// Exposes protected LayerBase hooks for direct unit tests.
class TestableLimitExtensions : public LimitExtensions {
   public:
    using LimitExtensions::PreDestroyInstance;
    using LimitExtensions::ProcessDeviceExtensions;
};

struct MockInstanceHandle {
    void* dispatch_key;

    explicit MockInstanceHandle(uintptr_t key_value) : dispatch_key(reinterpret_cast<void*>(key_value)) {}

    VkInstance instance() { return reinterpret_cast<VkInstance>(&dispatch_key); }
    VkPhysicalDevice physical_device() { return reinterpret_cast<VkPhysicalDevice>(&dispatch_key); }
};

struct MockDownstreamState {
    VkInstance next_instance = VK_NULL_HANDLE;
    VkDevice next_device = VK_NULL_HANDLE;
    int create_instance_calls = 0;
    int create_device_calls = 0;
    std::vector<std::string> last_instance_extensions;
    std::vector<std::string> last_device_extensions;
    uint32_t properties_api_version = VK_MAKE_API_VERSION(0, 1, 4, 300);
    uint32_t properties2_api_version = VK_MAKE_API_VERSION(0, 1, 3, 250);
    bool expose_core_properties2 = false;
    int properties_calls = 0;
    int properties2_calls = 0;
    int properties2_khr_calls = 0;
};

MockDownstreamState g_mock_downstream;

void DownstreamStub() {}

VKAPI_ATTR VkResult VKAPI_CALL MockCreateInstance(const VkInstanceCreateInfo* create_info, const VkAllocationCallbacks*,
                                                  VkInstance* instance) {
    ++g_mock_downstream.create_instance_calls;
    g_mock_downstream.last_instance_extensions.clear();
    if (create_info && create_info->ppEnabledExtensionNames) {
        for (uint32_t i = 0; i < create_info->enabledExtensionCount; ++i) {
            g_mock_downstream.last_instance_extensions.emplace_back(create_info->ppEnabledExtensionNames[i]);
        }
    }
    *instance = g_mock_downstream.next_instance;
    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL MockDestroyInstance(VkInstance, const VkAllocationCallbacks*) {}

VKAPI_ATTR VkResult VKAPI_CALL MockCreateDevice(VkPhysicalDevice, const VkDeviceCreateInfo* create_info,
                                                const VkAllocationCallbacks*, VkDevice* device) {
    ++g_mock_downstream.create_device_calls;
    g_mock_downstream.last_device_extensions.clear();
    if (create_info && create_info->ppEnabledExtensionNames) {
        for (uint32_t i = 0; i < create_info->enabledExtensionCount; ++i) {
            g_mock_downstream.last_device_extensions.emplace_back(create_info->ppEnabledExtensionNames[i]);
        }
    }
    *device = g_mock_downstream.next_device;
    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL MockDestroyDevice(VkDevice, const VkAllocationCallbacks*) {}

VKAPI_ATTR void VKAPI_CALL MockGetPhysicalDeviceProperties(VkPhysicalDevice, VkPhysicalDeviceProperties* properties) {
    ++g_mock_downstream.properties_calls;
    properties->apiVersion = g_mock_downstream.properties_api_version;
}

VKAPI_ATTR void VKAPI_CALL MockGetPhysicalDeviceProperties2(VkPhysicalDevice, VkPhysicalDeviceProperties2* properties) {
    ++g_mock_downstream.properties2_calls;
    properties->properties.apiVersion = g_mock_downstream.properties2_api_version;
}

VKAPI_ATTR void VKAPI_CALL MockGetPhysicalDeviceProperties2KHR(VkPhysicalDevice, VkPhysicalDeviceProperties2* properties) {
    ++g_mock_downstream.properties2_khr_calls;
    properties->properties.apiVersion = g_mock_downstream.properties2_api_version;
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL MockGetInstanceProcAddr(VkInstance, const char* name) {
    if (std::strcmp(name, "vkCreateInstance") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&MockCreateInstance);
    }
    if (std::strcmp(name, "vkDestroyInstance") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&MockDestroyInstance);
    }
    if (std::strcmp(name, "vkCreateDevice") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&MockCreateDevice);
    }
    if (std::strcmp(name, "vkGetPhysicalDeviceProperties") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&MockGetPhysicalDeviceProperties);
    }
    if (g_mock_downstream.expose_core_properties2 && std::strcmp(name, "vkGetPhysicalDeviceProperties2") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&MockGetPhysicalDeviceProperties2);
    }
    if (std::strcmp(name, "vkGetPhysicalDeviceProperties2KHR") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&MockGetPhysicalDeviceProperties2KHR);
    }
    return nullptr;
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL MockGetDeviceProcAddr(VkDevice, const char* name) {
    if (std::strcmp(name, "vkDestroyDevice") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&MockDestroyDevice);
    }
    return nullptr;
}

VkResult CreateMockInstance(MockInstanceHandle& handle, const void* next_pnext, const std::vector<const char*>& extensions,
                            VkInstance* out_instance) {
    g_mock_downstream.next_instance = handle.instance();
    VkLayerInstanceLink layer_link{nullptr, &MockGetInstanceProcAddr, nullptr};
    VkLayerInstanceCreateInfo chain_info{
        VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO, next_pnext, VK_LAYER_LINK_INFO, {&layer_link}};
    VkInstanceCreateInfo create_info{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    create_info.pNext = &chain_info;
    create_info.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
    create_info.ppEnabledExtensionNames = extensions.empty() ? nullptr : extensions.data();
    return LayerBaseTestPeer::CreateInstance(&create_info, nullptr, out_instance);
}

VkResult CreateMockDevice(VkPhysicalDevice physical_device, const std::vector<const char*>& extensions, VkDevice* out_device) {
    static void* mock_device_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x55667788));
    g_mock_downstream.next_device = reinterpret_cast<VkDevice>(&mock_device_vtable);
    VkLayerDeviceLink layer_link{nullptr, &MockGetInstanceProcAddr, &MockGetDeviceProcAddr};
    VkLayerDeviceCreateInfo chain_info{VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO, nullptr, VK_LAYER_LINK_INFO, {&layer_link}};
    VkDeviceCreateInfo create_info{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    create_info.pNext = &chain_info;
    create_info.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
    create_info.ppEnabledExtensionNames = extensions.empty() ? nullptr : extensions.data();
    return LayerBaseTestPeer::CreateDevice(physical_device, &create_info, nullptr, out_device);
}

std::vector<std::string> ExtensionNames(const std::vector<VkExtensionProperties>& extensions) {
    std::vector<std::string> names;
    for (const VkExtensionProperties& extension : extensions) {
        names.emplace_back(extension.extensionName);
    }
    return names;
}

}  // namespace

class LimitExtensionsTests : public VkTestFramework {
   public:
    ~LimitExtensionsTests() override = default;

    static void SetUpTestSuite() {}
    static void TearDownTestSuite() {}

    void SetUp() override {
        ClearEnvironment();
        g_mock_downstream = MockDownstreamState{};
        layer_test::ResetLayer<LimitExtensions>();
    }

    void TearDown() override {
        layer_test::ResetLayer<LimitExtensions>(true);
        ClearEnvironment();
    }

   private:
    static void ClearEnvironment() {
        layer_test::UnsetEnvironmentSetting("VK_LIMITEXTENSIONS_VERSION");
        layer_test::UnsetEnvironmentSetting("VK_GOOGLE_LIMITEXTENSIONS_VERSION");
        layer_test::UnsetEnvironmentSetting("VK_VERSION");
        layer_test::UnsetEnvironmentSetting("VK_LIMITEXTENSIONS_DISABLE_EXTENSIONS");
        layer_test::UnsetEnvironmentSetting("VK_GOOGLE_LIMITEXTENSIONS_DISABLE_EXTENSIONS");
        layer_test::UnsetEnvironmentSetting("VK_DISABLE_EXTENSIONS");
    }
};

class ParseVulkanVersionMalformedTests : public LimitExtensionsTests, public testing::WithParamInterface<const char*> {};

TEST_F(LimitExtensionsTests, ManifestValidation) {
    TEST_DESCRIPTION("Validate declarative manifest of LimitExtensions layer");

    const LayerManifest* manifest = LayerBaseTestPeer::GetLayerManifest(LimitExtensions::Get());
    ASSERT_NE(manifest, nullptr);
    EXPECT_STREQ(manifest->layer_name, kLayerName);
    EXPECT_EQ(manifest->spec_version, VK_MAKE_VERSION(1, 4, VK_HEADER_VERSION));

    // Must match instance_extensions in VkLayer_LimitExtensions.json.in.
    ASSERT_EQ(manifest->instance_extensions.size(), 1u);
    EXPECT_STREQ(manifest->instance_extensions[0].extensionName, VK_EXT_LAYER_SETTINGS_EXTENSION_NAME);
    EXPECT_EQ(manifest->instance_extensions[0].specVersion, static_cast<uint32_t>(VK_EXT_LAYER_SETTINGS_SPEC_VERSION));
}

TEST_F(LimitExtensionsTests, InstanceCommandInterception) {
    TEST_DESCRIPTION("Verify centrally gated physical-device property hooks");

    // Downstream-backed commands do not resolve with a VK_NULL_HANDLE instance.
    EXPECT_EQ(LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkGetPhysicalDeviceProperties"), nullptr);
    EXPECT_EQ(LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkGetPhysicalDeviceProperties2"), nullptr);
    EXPECT_EQ(LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkGetPhysicalDeviceProperties2KHR"), nullptr);

    // Without a registered dispatch table, downstream-backed commands return nullptr.
    MockInstanceHandle mock_handle(0x1111);
    EXPECT_EQ(LayerBaseTestPeer::GetInstanceProcAddr(mock_handle.instance(), "vkGetPhysicalDeviceProperties"), nullptr);
    EXPECT_EQ(LayerBaseTestPeer::GetInstanceProcAddr(mock_handle.instance(), "vkGetPhysicalDeviceProperties2"), nullptr);
    EXPECT_EQ(LayerBaseTestPeer::GetInstanceProcAddr(mock_handle.instance(), "vkGetPhysicalDeviceProperties2KHR"), nullptr);

    // When downstream exposes core properties queries without the KHR alias, only the core commands resolve.
    // A resolved command must be the hook of the layer and not the downstream command.
    const auto downstream_stub = reinterpret_cast<PFN_vkVoidFunction>(&DownstreamStub);
    auto& dispatch_table_manager = LayerBaseTestPeer::GetDispatchTableManager(LimitExtensions::Get());
    auto* instance_table =
        dispatch_table_manager.InitInstanceTable(mock_handle.instance(), [](VkInstance, const char* name) -> PFN_vkVoidFunction {
            if (std::strcmp(name, "vkGetPhysicalDeviceProperties") == 0 ||
                std::strcmp(name, "vkGetPhysicalDeviceProperties2") == 0) {
                return reinterpret_cast<PFN_vkVoidFunction>(&DownstreamStub);
            }
            return nullptr;
        });
    const PFN_vkVoidFunction properties_command =
        LayerBaseTestPeer::GetInstanceProcAddr(mock_handle.instance(), "vkGetPhysicalDeviceProperties");
    EXPECT_NE(properties_command, nullptr);
    EXPECT_NE(properties_command, downstream_stub);
    const PFN_vkVoidFunction properties2_command =
        LayerBaseTestPeer::GetInstanceProcAddr(mock_handle.instance(), "vkGetPhysicalDeviceProperties2");
    EXPECT_NE(properties2_command, nullptr);
    EXPECT_NE(properties2_command, downstream_stub);
    EXPECT_EQ(LayerBaseTestPeer::GetInstanceProcAddr(mock_handle.instance(), "vkGetPhysicalDeviceProperties2KHR"), nullptr);

    // Once downstream exposes VK_KHR_get_physical_device_properties2, the KHR alias is intercepted too.
    instance_table->GetInstanceProcAddr = [](VkInstance, const char* name) -> PFN_vkVoidFunction {
        if (std::strcmp(name, "vkGetPhysicalDeviceProperties") == 0 || std::strcmp(name, "vkGetPhysicalDeviceProperties2") == 0 ||
            std::strcmp(name, "vkGetPhysicalDeviceProperties2KHR") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(&DownstreamStub);
        }
        return nullptr;
    };
    const PFN_vkVoidFunction properties2_khr_command =
        LayerBaseTestPeer::GetInstanceProcAddr(mock_handle.instance(), "vkGetPhysicalDeviceProperties2KHR");
    EXPECT_NE(properties2_khr_command, nullptr);
    EXPECT_NE(properties2_khr_command, downstream_stub);
}

TEST_F(LimitExtensionsTests, PhysicalDevicePropertiesHooksClampApiVersion) {
    TEST_DESCRIPTION("Verify the property hooks call downstream and clamp the apiVersion using per-instance settings");

    layer_test::SetEnvironmentSetting("VK_LIMITEXTENSIONS_VERSION", "1.2");

    MockInstanceHandle mock_handle(0x1111);
    VkInstance instance = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(mock_handle, nullptr, {}, &instance), VK_SUCCESS);

    auto get_properties = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(
        LayerBaseTestPeer::GetInstanceProcAddr(instance, "vkGetPhysicalDeviceProperties"));
    ASSERT_NE(get_properties, nullptr);
    VkPhysicalDeviceProperties properties{};
    get_properties(mock_handle.physical_device(), &properties);
    EXPECT_EQ(properties.apiVersion, VK_API_VERSION_1_2);

    auto get_properties2 = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties2KHR>(
        LayerBaseTestPeer::GetInstanceProcAddr(instance, "vkGetPhysicalDeviceProperties2KHR"));
    ASSERT_NE(get_properties2, nullptr);
    VkPhysicalDeviceProperties2 properties2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
    get_properties2(mock_handle.physical_device(), &properties2);
    EXPECT_EQ(properties2.properties.apiVersion, VK_API_VERSION_1_2);
    EXPECT_EQ(g_mock_downstream.properties2_calls, 0);
    EXPECT_EQ(g_mock_downstream.properties2_khr_calls, 1);

    LayerBaseTestPeer::DestroyInstance(instance, nullptr);
}

TEST_F(LimitExtensionsTests, CorePhysicalDeviceProperties2HookClampsApiVersion) {
    TEST_DESCRIPTION("Verify the core 1.1 vkGetPhysicalDeviceProperties2 hook dispatches primary path and clamps apiVersion");

    g_mock_downstream.expose_core_properties2 = true;
    layer_test::SetEnvironmentSetting("VK_LIMITEXTENSIONS_VERSION", "1.2");

    MockInstanceHandle mock_handle(0x1111);
    VkInstance instance = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(mock_handle, nullptr, {}, &instance), VK_SUCCESS);

    auto get_properties2 = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties2>(
        LayerBaseTestPeer::GetInstanceProcAddr(instance, "vkGetPhysicalDeviceProperties2"));
    ASSERT_NE(get_properties2, nullptr);
    VkPhysicalDeviceProperties2 properties2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
    get_properties2(mock_handle.physical_device(), &properties2);
    EXPECT_EQ(properties2.properties.apiVersion, VK_API_VERSION_1_2);
    EXPECT_EQ(g_mock_downstream.properties2_calls, 1);
    EXPECT_EQ(g_mock_downstream.properties2_khr_calls, 0);

    LayerBaseTestPeer::DestroyInstance(instance, nullptr);
}

TEST_F(LimitExtensionsTests, PhysicalDeviceProperties2NullPointerIsNoOp) {
    TEST_DESCRIPTION("Verify vkGetPhysicalDeviceProperties2 and KHR return safely on nullptr without dispatching downstream");

    g_mock_downstream.expose_core_properties2 = true;
    layer_test::SetEnvironmentSetting("VK_LIMITEXTENSIONS_VERSION", "1.2");

    MockInstanceHandle mock_handle(0x1111);
    VkInstance instance = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(mock_handle, nullptr, {}, &instance), VK_SUCCESS);

    auto get_properties2 = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties2>(
        LayerBaseTestPeer::GetInstanceProcAddr(instance, "vkGetPhysicalDeviceProperties2"));
    ASSERT_NE(get_properties2, nullptr);
    get_properties2(mock_handle.physical_device(), nullptr);

    auto get_properties2_khr = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties2KHR>(
        LayerBaseTestPeer::GetInstanceProcAddr(instance, "vkGetPhysicalDeviceProperties2KHR"));
    ASSERT_NE(get_properties2_khr, nullptr);
    get_properties2_khr(mock_handle.physical_device(), nullptr);

    EXPECT_EQ(g_mock_downstream.properties_calls, 0);
    EXPECT_EQ(g_mock_downstream.properties2_calls, 0);
    EXPECT_EQ(g_mock_downstream.properties2_khr_calls, 0);

    LayerBaseTestPeer::DestroyInstance(instance, nullptr);
}

TEST_F(LimitExtensionsTests, ParseVulkanVersion) {
    TEST_DESCRIPTION("Test parsing of various Vulkan version string formats");

    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("1.3"), VK_API_VERSION_1_3);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("1.1"), VK_API_VERSION_1_1);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("1.4"), VK_API_VERSION_1_4);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("1.2"), VK_API_VERSION_1_2);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("1.0"), VK_API_VERSION_1_0);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("1"), VK_API_VERSION_1_0);

    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("1.3.0"), VK_API_VERSION_1_3);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("1.3.275"), VK_MAKE_API_VERSION(0, 1, 3, 275));
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion(" 1.2 "), VK_API_VERSION_1_2);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("vulkan 1.2"), VK_API_VERSION_1_2);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("VK_VERSION_1_1"), VK_API_VERSION_1_1);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("VK_API_VERSION_1_3"), VK_API_VERSION_1_3);

    // Empty and whitespace-only strings default to 1.3 without error.
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion(""), VK_API_VERSION_1_3);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("   "), VK_API_VERSION_1_3);

    // Disable limits
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("none"), 0u);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion(" none "), 0u);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("all"), 0u);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("0"), 0u);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("0.0"), 0u);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("0.0.0"), 0u);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("max"), 0u);
}

TEST_F(LimitExtensionsTests, ParseVulkanVersionHexadecimal) {
    TEST_DESCRIPTION("A hexadecimal string is the packed Vulkan version value");

    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("0x00403000"), VK_API_VERSION_1_3);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion(" 0x00403000"), VK_API_VERSION_1_3);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("0X00401000"), VK_API_VERSION_1_1);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("0x00404000"), VK_API_VERSION_1_4);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("0x0"), 0u);
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("0x00000000"), 0u);
}

TEST_F(LimitExtensionsTests, ParseVulkanVersionValidInputDoesNotLogToStderr) {
    TEST_DESCRIPTION("Valid input is not reported on stderr");

    testing::internal::CaptureStderr();
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion("1.1"), VK_API_VERSION_1_1);
    EXPECT_EQ(testing::internal::GetCapturedStderr(), "");
}

TEST_P(ParseVulkanVersionMalformedTests, RejectsMalformedInput) {
    TEST_DESCRIPTION("Malformed input is reported on stderr and limits to Vulkan 1.3");

    const char* malformed = GetParam();
    testing::internal::CaptureStderr();
    EXPECT_EQ(LimitExtensions::ParseVulkanVersion(malformed), VK_API_VERSION_1_3) << malformed;
    const std::string message = testing::internal::GetCapturedStderr();
    EXPECT_NE(message.find(std::string("'") + malformed + "'"), std::string::npos) << message;
}

INSTANTIATE_TEST_SUITE_P(MalformedVersions, ParseVulkanVersionMalformedTests,
                         testing::Values("abc", "0x", "0xzz", "0x00403000zz", "0x100000000", "1,3", "1.x", "1.a", "1.-1", "1.-3",
                                         "-1.2", "1.2000", "abc2", "2000.0.0", "99999999999999999", "1.2.3.4", "1.2.", "1.2.3.",
                                         "0.0.1", "0.9", "0x00000001", "0x20403000", "0x20000000"));

TEST_F(LimitExtensionsTests, PromotedVersionLookup) {
    TEST_DESCRIPTION("Verify core promotion version lookup for extensions");

    // 1.1 Promoted extensions
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_multiview"), VK_API_VERSION_1_1);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_maintenance1"), VK_API_VERSION_1_1);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_16bit_storage"), VK_API_VERSION_1_1);

    // 1.2 Promoted extensions
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_timeline_semaphore"), VK_API_VERSION_1_2);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_buffer_device_address"), VK_API_VERSION_1_2);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_EXT_descriptor_indexing"), VK_API_VERSION_1_2);

    // 1.3 Promoted extensions
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_dynamic_rendering"), VK_API_VERSION_1_3);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_synchronization2"), VK_API_VERSION_1_3);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_EXT_extended_dynamic_state"), VK_API_VERSION_1_3);

    // 1.4 Promoted extensions
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_maintenance5"), VK_API_VERSION_1_4);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_maintenance6"), VK_API_VERSION_1_4);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_push_descriptor"), VK_API_VERSION_1_4);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_dynamic_rendering_local_read"), VK_API_VERSION_1_4);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_EXT_host_image_copy"), VK_API_VERSION_1_4);

    // Promoted to 1.2 through VK_KHR_draw_indirect_count
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_AMD_draw_indirect_count"), VK_API_VERSION_1_2);

    // Promoted to 1.4 through VK_KHR_global_priority
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_EXT_global_priority"), VK_API_VERSION_1_4);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_EXT_global_priority_query"), VK_API_VERSION_1_4);

    // Not part of any core version in the Vulkan registry
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_shader_maximal_reconvergence"), 0u);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_shader_quad_control"), 0u);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_EXT_depth_clamp_zero_one"), 0u);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_calibrated_timestamps"), 0u);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_EXT_calibrated_timestamps"), 0u);

    // Unpromoted / standalone extensions
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_swapchain"), 0u);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_KHR_ray_tracing_pipeline"), 0u);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_EXT_debug_utils"), 0u);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_EXT_device_memory_report"), 0u);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_NV_mesh_shader"), 0u);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion("VK_QCOM_render_pass_transform"), 0u);
    EXPECT_EQ(LimitExtensions::GetExtensionPromotedVersion(nullptr), 0u);
}

TEST_F(LimitExtensionsTests, ExtensionFilteringLimit13) {
    TEST_DESCRIPTION("When limiting to Vulkan 1.3, disable 1.4 extensions and keep 1.1-1.3 and standalone");

    uint32_t target = VK_API_VERSION_1_3;

    // 1.4 extensions must be disabled
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_maintenance5", target));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_maintenance6", target));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_push_descriptor", target));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_dynamic_rendering_local_read", target));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_EXT_host_image_copy", target));

    // 1.3 extensions must be kept
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_dynamic_rendering", target));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_synchronization2", target));

    // 1.2 extensions must be kept
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_timeline_semaphore", target));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_buffer_device_address", target));

    // 1.1 extensions must be kept
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_multiview", target));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_maintenance1", target));

    // Standalone extensions must be kept
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_swapchain", target));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_ray_tracing_pipeline", target));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_EXT_custom_extension", target));
}

TEST_F(LimitExtensionsTests, ExtensionFilteringLimit11) {
    TEST_DESCRIPTION("When limiting to Vulkan 1.1, disable all extensions above 1.1 and keep 1.1 and standalone");

    uint32_t target = VK_API_VERSION_1_1;

    // 1.4 extensions must be disabled
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_maintenance5", target));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_push_descriptor", target));

    // 1.3 extensions must be disabled
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_dynamic_rendering", target));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_synchronization2", target));

    // 1.2 extensions must be disabled
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_timeline_semaphore", target));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_buffer_device_address", target));

    // 1.1 extensions must be kept
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_multiview", target));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_maintenance1", target));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_16bit_storage", target));

    // Standalone extensions must be kept
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_swapchain", target));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_ray_tracing_pipeline", target));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_EXT_debug_utils", target));
}

TEST_F(LimitExtensionsTests, ProcessDeviceExtensionsAtVulkan11) {
    TEST_DESCRIPTION("Verify device extension enumeration removes the extensions promoted to Vulkan 1.2 and later");

    layer_test::SetEnvironmentSetting("VK_LIMITEXTENSIONS_VERSION", "1.1");
    layer_test::ResetLayer<TestableLimitExtensions>();
    auto& layer = static_cast<TestableLimitExtensions&>(LimitExtensions::Get());

    MockInstanceHandle mock_handle(0x1111);
    VkInstance instance = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(mock_handle, nullptr, {}, &instance), VK_SUCCESS);

    std::vector<VkExtensionProperties> extensions = {
        {"VK_KHR_multiview", 1},             // 1.1
        {"VK_KHR_timeline_semaphore", 1},    // 1.2
        {"VK_KHR_dynamic_rendering", 1},     // 1.3
        {"VK_KHR_maintenance5", 1},          // 1.4
        {"VK_KHR_ray_tracing_pipeline", 1},  // standalone
        {"VK_EXT_custom_feature", 1},        // standalone
    };
    layer.ProcessDeviceExtensions(mock_handle.physical_device(), nullptr, extensions);

    const std::vector<std::string> expected_names = {
        "VK_KHR_multiview",
        "VK_KHR_ray_tracing_pipeline",
        "VK_EXT_custom_feature",
    };
    EXPECT_EQ(ExtensionNames(extensions), expected_names);

    LayerBaseTestPeer::DestroyInstance(instance, nullptr);
}

TEST_F(LimitExtensionsTests, ClampPhysicalDeviceProperties) {
    TEST_DESCRIPTION("Clamping VkPhysicalDeviceProperties::apiVersion");

    VkPhysicalDeviceProperties properties{};

    // Case 1: Driver 1.4.300 clamped to 1.3 -> 1.3.0
    properties.apiVersion = VK_MAKE_API_VERSION(0, 1, 4, 300);
    LimitExtensions::ClampPhysicalDeviceProperties(&properties, VK_API_VERSION_1_3);
    EXPECT_EQ(properties.apiVersion, VK_MAKE_API_VERSION(0, 1, 3, 0));

    // Case 2: Driver 1.3.250 with target 1.3 -> unchanged (1.3.250)
    properties.apiVersion = VK_MAKE_API_VERSION(0, 1, 3, 250);
    LimitExtensions::ClampPhysicalDeviceProperties(&properties, VK_API_VERSION_1_3);
    EXPECT_EQ(properties.apiVersion, VK_MAKE_API_VERSION(0, 1, 3, 250));

    // Case 3: Driver 1.2.190 with target 1.3 -> unchanged (1.2.190)
    properties.apiVersion = VK_MAKE_API_VERSION(0, 1, 2, 190);
    LimitExtensions::ClampPhysicalDeviceProperties(&properties, VK_API_VERSION_1_3);
    EXPECT_EQ(properties.apiVersion, VK_MAKE_API_VERSION(0, 1, 2, 190));

    // Case 4: Driver 1.3.250 with target 1.1 -> clamped to 1.1.0
    properties.apiVersion = VK_MAKE_API_VERSION(0, 1, 3, 250);
    LimitExtensions::ClampPhysicalDeviceProperties(&properties, VK_API_VERSION_1_1);
    EXPECT_EQ(properties.apiVersion, VK_MAKE_API_VERSION(0, 1, 1, 0));

    // Case 5: Target 0 (disabled) -> unchanged
    properties.apiVersion = VK_MAKE_API_VERSION(0, 1, 4, 300);
    LimitExtensions::ClampPhysicalDeviceProperties(&properties, 0);
    EXPECT_EQ(properties.apiVersion, VK_MAKE_API_VERSION(0, 1, 4, 300));

    // Case 6: Patch-pinned target 1.3.250 clamps higher major/minor and higher patch, preserves lower patch
    const uint32_t patch_target = VK_MAKE_API_VERSION(0, 1, 3, 250);
    properties.apiVersion = VK_MAKE_API_VERSION(0, 1, 4, 300);
    LimitExtensions::ClampPhysicalDeviceProperties(&properties, patch_target);
    EXPECT_EQ(properties.apiVersion, patch_target);

    properties.apiVersion = VK_MAKE_API_VERSION(0, 1, 3, 300);
    LimitExtensions::ClampPhysicalDeviceProperties(&properties, patch_target);
    EXPECT_EQ(properties.apiVersion, patch_target);

    properties.apiVersion = VK_MAKE_API_VERSION(0, 1, 3, 200);
    LimitExtensions::ClampPhysicalDeviceProperties(&properties, patch_target);
    EXPECT_EQ(properties.apiVersion, VK_MAKE_API_VERSION(0, 1, 3, 200));
}

TEST_F(LimitExtensionsTests, VulkanLoaderInstanceInitialization) {
    TEST_DESCRIPTION("Test initializing Vulkan instance with LimitExtensions layer at Vulkan 1.1");

    const char* version = "1.1";
    const std::vector<VkLayerSettingEXT> settings = {
        {kLayerName, "version", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &version},
    };
    layer_test::VulkanInstanceBuilder instance_builder;
    ASSERT_EQ(instance_builder.Init(settings), VK_SUCCESS);
    ASSERT_NE(instance_builder.GetInstance(), VK_NULL_HANDLE);

    VkPhysicalDevice physical_device = VK_NULL_HANDLE;
    if (instance_builder.GetPhysicalDevice(&physical_device) != VK_SUCCESS || physical_device == VK_NULL_HANDLE) {
        GTEST_SKIP() << "No Vulkan physical device available";
    }

    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(physical_device, &properties);
    EXPECT_LT(properties.apiVersion, VK_API_VERSION_1_2);

    uint32_t extension_count = 0;
    ASSERT_EQ(vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &extension_count, nullptr), VK_SUCCESS);
    std::vector<VkExtensionProperties> extensions(extension_count);
    ASSERT_EQ(vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &extension_count, extensions.data()), VK_SUCCESS);
    extensions.resize(extension_count);

    const std::unordered_set<std::string> promoted_above_1_1 = {
        "VK_KHR_timeline_semaphore", "VK_KHR_dynamic_rendering", "VK_KHR_synchronization2",
        "VK_KHR_maintenance5",       "VK_EXT_host_image_copy",
    };
    std::vector<std::string> remaining = ExtensionNames(extensions);
    std::erase_if(remaining, [&promoted_above_1_1](const std::string& name) { return !promoted_above_1_1.contains(name); });
    EXPECT_EQ(remaining, std::vector<std::string>{});
}

TEST_F(LimitExtensionsTests, CreateDeviceRejectsDisallowedExtensions) {
    TEST_DESCRIPTION("Verify CreateDevice returns VK_ERROR_EXTENSION_NOT_PRESENT when disallowed extensions are requested");

    layer_test::SetEnvironmentSetting("VK_LIMITEXTENSIONS_VERSION", "1.3");
    MockInstanceHandle mock_handle(0x1111);
    VkInstance instance = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(mock_handle, nullptr, {}, &instance), VK_SUCCESS);

    VkDevice device = VK_NULL_HANDLE;
    const std::vector<const char*> disallowed_request = {
        "VK_KHR_swapchain",          // allowed (standalone)
        "VK_KHR_dynamic_rendering",  // allowed (1.3)
        "VK_KHR_maintenance5",       // disallowed (1.4)
        "VK_EXT_host_image_copy",    // disallowed (1.4)
        "VK_EXT_custom_extension",   // allowed (standalone)
    };
    EXPECT_EQ(CreateMockDevice(mock_handle.physical_device(), disallowed_request, &device), VK_ERROR_EXTENSION_NOT_PRESENT);
    EXPECT_EQ(device, VK_NULL_HANDLE);
    EXPECT_EQ(g_mock_downstream.create_device_calls, 0);

    const std::vector<const char*> allowed_request = {
        "VK_KHR_swapchain",
        "VK_KHR_dynamic_rendering",
        "VK_EXT_custom_extension",
    };
    EXPECT_EQ(CreateMockDevice(mock_handle.physical_device(), allowed_request, &device), VK_SUCCESS);
    EXPECT_NE(device, VK_NULL_HANDLE);
    EXPECT_EQ(g_mock_downstream.create_device_calls, 1);
    const std::vector<std::string> expected_forwarded = {
        "VK_KHR_swapchain",
        "VK_KHR_dynamic_rendering",
        "VK_EXT_custom_extension",
    };
    EXPECT_EQ(g_mock_downstream.last_device_extensions, expected_forwarded);

    LayerBaseTestPeer::DestroyDevice(device, nullptr);
    LayerBaseTestPeer::DestroyInstance(instance, nullptr);
}

TEST_F(LimitExtensionsTests, CreateDeviceInvalidInputPreservesInitializationFailed) {
    TEST_DESCRIPTION("Verify CreateDevice returns VK_ERROR_INITIALIZATION_FAILED on invalid or unregistered inputs");

    MockInstanceHandle unregistered_handle(0xDEAD);
    VkDevice device = VK_NULL_HANDLE;
    const char* disallowed[] = {"VK_KHR_maintenance5"};
    VkDeviceCreateInfo create_info{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    create_info.enabledExtensionCount = 1;
    create_info.ppEnabledExtensionNames = disallowed;

    EXPECT_EQ(LayerBaseTestPeer::CreateDevice(unregistered_handle.physical_device(), &create_info, nullptr, &device),
              VK_ERROR_INITIALIZATION_FAILED);
    EXPECT_EQ(LayerBaseTestPeer::CreateDevice(VK_NULL_HANDLE, &create_info, nullptr, &device), VK_ERROR_INITIALIZATION_FAILED);
    EXPECT_EQ(LayerBaseTestPeer::CreateDevice(unregistered_handle.physical_device(), nullptr, nullptr, &device),
              VK_ERROR_INITIALIZATION_FAILED);
    EXPECT_EQ(LayerBaseTestPeer::CreateDevice(unregistered_handle.physical_device(), &create_info, nullptr, nullptr),
              VK_ERROR_INITIALIZATION_FAILED);
}

TEST_F(LimitExtensionsTests, ProcessDeviceExtensionsKeepsExactNamesAtVulkan13) {
    TEST_DESCRIPTION("Verify device extension enumeration removes only the extensions promoted to Vulkan 1.4");

    layer_test::SetEnvironmentSetting("VK_LIMITEXTENSIONS_VERSION", "1.3");
    layer_test::ResetLayer<TestableLimitExtensions>();
    auto& layer = static_cast<TestableLimitExtensions&>(LimitExtensions::Get());

    MockInstanceHandle mock_handle(0x1111);
    VkInstance instance = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(mock_handle, nullptr, {}, &instance), VK_SUCCESS);

    const std::vector<VkExtensionProperties> driver_extensions = {
        {"VK_KHR_swapchain", 1},
        {"VK_KHR_maintenance5", 1},
        {"VK_KHR_shader_quad_control", 1},
        {"VK_EXT_global_priority", 1},
        {"VK_KHR_dynamic_rendering", 1},
        {"VK_KHR_calibrated_timestamps", 1},
        {"VK_EXT_global_priority_query", 1},
        {"VK_KHR_shader_maximal_reconvergence", 1},
        {"VK_EXT_host_image_copy", 1},
        {"VK_EXT_calibrated_timestamps", 1},
        {"VK_EXT_depth_clamp_zero_one", 1},
    };
    std::vector<VkExtensionProperties> extensions = driver_extensions;
    layer.ProcessDeviceExtensions(mock_handle.physical_device(), nullptr, extensions);
    const std::vector<std::string> expected_names = {
        "VK_KHR_swapchain",
        "VK_KHR_shader_quad_control",
        "VK_KHR_dynamic_rendering",
        "VK_KHR_calibrated_timestamps",
        "VK_KHR_shader_maximal_reconvergence",
        "VK_EXT_calibrated_timestamps",
        "VK_EXT_depth_clamp_zero_one",
    };
    EXPECT_EQ(ExtensionNames(extensions), expected_names);

    // A query for the extensions of a layer is not a query for the driver extensions.
    extensions = driver_extensions;
    layer.ProcessDeviceExtensions(mock_handle.physical_device(), kLayerName, extensions);
    EXPECT_EQ(ExtensionNames(extensions), ExtensionNames(driver_extensions));

    LayerBaseTestPeer::DestroyInstance(instance, nullptr);
}

TEST_F(LimitExtensionsTests, MultiInstanceSettingsIsolation) {
    TEST_DESCRIPTION("Verify concurrent VkInstances keep independent settings across creation, rejection, and destruction");

    const char* version_a = "1.1";
    const char* disabled_a = "VK_KHR_swapchain";
    const VkLayerSettingEXT settings_list_a[] = {
        {kLayerName, "version", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &version_a},
        {kLayerName, "disable_extensions", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &disabled_a},
    };
    const VkLayerSettingsCreateInfoEXT layer_settings_a{VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT, nullptr, 2,
                                                        settings_list_a};
    MockInstanceHandle handle_a(0x1111);
    VkInstance instance_a = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(handle_a, &layer_settings_a, {}, &instance_a), VK_SUCCESS);

    const char* version_b = "1.3";
    const VkLayerSettingEXT setting_b{kLayerName, "version", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &version_b};
    const VkLayerSettingsCreateInfoEXT layer_settings_b{VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT, nullptr, 1, &setting_b};
    MockInstanceHandle handle_b(0x2222);
    VkInstance instance_b = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(handle_b, &layer_settings_b, {}, &instance_b), VK_SUCCESS);

    const LimitExtensions::Settings resolved_a = LimitExtensions::Get().GetSettings(handle_a.physical_device());
    const LimitExtensions::Settings resolved_b = LimitExtensions::Get().GetSettings(handle_b.physical_device());
    EXPECT_EQ(resolved_a.target_version, VK_API_VERSION_1_1);
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_swapchain", resolved_a));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_dynamic_rendering", resolved_a));

    EXPECT_EQ(resolved_b.target_version, VK_API_VERSION_1_3);
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_swapchain", resolved_b));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_dynamic_rendering", resolved_b));

    // A rejected CreateInstance must not alter existing instance A settings.
    const char* version_c = "none";
    const char* disabled_c = "VK_EXT_debug_utils";
    const VkLayerSettingEXT settings_list_c[] = {
        {kLayerName, "version", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &version_c},
        {kLayerName, "disable_extensions", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &disabled_c},
    };
    const VkLayerSettingsCreateInfoEXT layer_settings_c{VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT, nullptr, 2,
                                                        settings_list_c};
    MockInstanceHandle handle_c(0x3333);
    VkInstance instance_c = VK_NULL_HANDLE;
    EXPECT_EQ(CreateMockInstance(handle_c, &layer_settings_c, {"VK_EXT_debug_utils"}, &instance_c), VK_ERROR_EXTENSION_NOT_PRESENT);
    EXPECT_EQ(instance_c, VK_NULL_HANDLE);

    // Destroying instance B must not affect instance A, and unregistered handles return defaults.
    LayerBaseTestPeer::DestroyInstance(instance_b, nullptr);
    const LimitExtensions::Settings resolved_a_after = LimitExtensions::Get().GetSettings(handle_a.physical_device());
    EXPECT_EQ(resolved_a_after.target_version, VK_API_VERSION_1_1);
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_swapchain", resolved_a_after));

    const LimitExtensions::Settings resolved_b_after = LimitExtensions::Get().GetSettings(handle_b.physical_device());
    EXPECT_EQ(resolved_b_after.target_version, VK_API_VERSION_1_3);
    EXPECT_TRUE(resolved_b_after.disabled_extensions.empty());

    LayerBaseTestPeer::DestroyInstance(instance_a, nullptr);
}

TEST_F(LimitExtensionsTests, VersionSettingAndEnvironmentConfiguration) {
    TEST_DESCRIPTION("Verify version setting and vku environment variable precedence per instance");

    const char* version = "1.1";
    const VkLayerSettingEXT version_setting{kLayerName, "version", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &version};
    const VkLayerSettingsCreateInfoEXT layer_settings{VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT, nullptr, 1,
                                                      &version_setting};

    MockInstanceHandle handle_setting(0x1111);
    VkInstance instance_setting = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(handle_setting, &layer_settings, {}, &instance_setting), VK_SUCCESS);
    EXPECT_EQ(LimitExtensions::Get().GetSettings(handle_setting.physical_device()).target_version, VK_API_VERSION_1_1);

    MockInstanceHandle handle_default(0x2222);
    VkInstance instance_default = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(handle_default, nullptr, {}, &instance_default), VK_SUCCESS);
    EXPECT_EQ(LimitExtensions::Get().GetSettings(handle_default.physical_device()).target_version, VK_API_VERSION_1_3);

    // vku environment variables override VkLayerSettingEXT, and VK_GOOGLE_LIMITEXTENSIONS_VERSION
    // takes priority over VK_LIMITEXTENSIONS_VERSION.
    layer_test::SetEnvironmentSetting("VK_LIMITEXTENSIONS_VERSION", "1.2");
    MockInstanceHandle handle_env(0x3333);
    VkInstance instance_env = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(handle_env, &layer_settings, {}, &instance_env), VK_SUCCESS);
    EXPECT_EQ(LimitExtensions::Get().GetSettings(handle_env.physical_device()).target_version, VK_API_VERSION_1_2);

    layer_test::SetEnvironmentSetting("VK_GOOGLE_LIMITEXTENSIONS_VERSION", "1.1");
    MockInstanceHandle handle_vendor_env(0x4444);
    VkInstance instance_vendor_env = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(handle_vendor_env, nullptr, {}, &instance_vendor_env), VK_SUCCESS);
    const LimitExtensions::Settings vendor_settings = LimitExtensions::Get().GetSettings(handle_vendor_env.physical_device());
    EXPECT_EQ(vendor_settings.target_version, VK_API_VERSION_1_1);
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_dynamic_rendering", vendor_settings));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_multiview", vendor_settings));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_swapchain", vendor_settings));

    LayerBaseTestPeer::DestroyInstance(instance_vendor_env, nullptr);
    LayerBaseTestPeer::DestroyInstance(instance_env, nullptr);
    LayerBaseTestPeer::DestroyInstance(instance_default, nullptr);
    LayerBaseTestPeer::DestroyInstance(instance_setting, nullptr);
}

TEST_F(LimitExtensionsTests, ParseExtensionList) {
    TEST_DESCRIPTION("Verify comma, colon, semicolon, and whitespace-separated extension list parsing");

    auto parsed = LimitExtensions::ParseExtensionList(
        "VK_KHR_fragment_shading_rate, VK_EXT_astc_decode_mode:VK_KHR_swapchain;VK_EXT_hdr_metadata  ");
    EXPECT_EQ(parsed.size(), 4u);
    EXPECT_TRUE(parsed.contains("VK_KHR_fragment_shading_rate"));
    EXPECT_TRUE(parsed.contains("VK_EXT_astc_decode_mode"));
    EXPECT_TRUE(parsed.contains("VK_KHR_swapchain"));
    EXPECT_TRUE(parsed.contains("VK_EXT_hdr_metadata"));

    EXPECT_TRUE(LimitExtensions::ParseExtensionList("").empty());
    EXPECT_TRUE(LimitExtensions::ParseExtensionList(" , : ; ").empty());
}

TEST_F(LimitExtensionsTests, DisableSpecificExtensionsWithVersionNone) {
    TEST_DESCRIPTION("Verify disable_extensions filters standalone extensions even when version limit is disabled");

    layer_test::SetEnvironmentSetting("VK_LIMITEXTENSIONS_VERSION", "none");
    layer_test::SetEnvironmentSetting("VK_LIMITEXTENSIONS_DISABLE_EXTENSIONS",
                                      "VK_KHR_fragment_shading_rate,VK_EXT_astc_decode_mode");
    layer_test::ResetLayer<TestableLimitExtensions>();
    auto& layer = static_cast<TestableLimitExtensions&>(LimitExtensions::Get());

    MockInstanceHandle mock_handle(0x1111);
    VkInstance instance = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(mock_handle, nullptr, {}, &instance), VK_SUCCESS);

    const LimitExtensions::Settings settings = layer.GetSettings(mock_handle.physical_device());
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_fragment_shading_rate", settings));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_EXT_astc_decode_mode", settings));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_maintenance5", settings));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_swapchain", settings));

    std::vector<VkExtensionProperties> extensions = {
        {"VK_KHR_swapchain", 1},
        {"VK_KHR_fragment_shading_rate", 1},
        {"VK_EXT_astc_decode_mode", 1},
        {"VK_KHR_maintenance5", 1},
    };
    layer.ProcessDeviceExtensions(mock_handle.physical_device(), nullptr, extensions);
    ASSERT_EQ(extensions.size(), 2u);
    EXPECT_STREQ(extensions[0].extensionName, "VK_KHR_swapchain");
    EXPECT_STREQ(extensions[1].extensionName, "VK_KHR_maintenance5");

    VkDevice device = VK_NULL_HANDLE;
    EXPECT_EQ(CreateMockDevice(mock_handle.physical_device(),
                               {"VK_KHR_swapchain", "VK_KHR_fragment_shading_rate", "VK_KHR_maintenance5"}, &device),
              VK_ERROR_EXTENSION_NOT_PRESENT);
    EXPECT_EQ(g_mock_downstream.create_device_calls, 0);

    EXPECT_EQ(CreateMockDevice(mock_handle.physical_device(), {"VK_KHR_swapchain", "VK_KHR_maintenance5"}, &device), VK_SUCCESS);
    EXPECT_EQ(g_mock_downstream.create_device_calls, 1);

    LayerBaseTestPeer::DestroyDevice(device, nullptr);
    LayerBaseTestPeer::DestroyInstance(instance, nullptr);
}

TEST_F(LimitExtensionsTests, DisableExtensionsLayerSettingAndEnvironment) {
    TEST_DESCRIPTION("Verify disable_extensions layer setting and vku environment variable configuration");

    const char* disabled_values[] = {"VK_KHR_fragment_shading_rate", "VK_EXT_astc_decode_mode,VK_EXT_hdr_metadata"};
    const VkLayerSettingEXT disable_setting{kLayerName, "disable_extensions", VK_LAYER_SETTING_TYPE_STRING_EXT, 2, disabled_values};
    const VkLayerSettingsCreateInfoEXT layer_settings{VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT, nullptr, 1,
                                                      &disable_setting};

    MockInstanceHandle handle_setting(0x1111);
    VkInstance instance_setting = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(handle_setting, &layer_settings, {}, &instance_setting), VK_SUCCESS);

    const LimitExtensions::Settings setting_resolved = LimitExtensions::Get().GetSettings(handle_setting.physical_device());
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_fragment_shading_rate", setting_resolved));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_EXT_astc_decode_mode", setting_resolved));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_EXT_hdr_metadata", setting_resolved));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_swapchain", setting_resolved));

    // Subsequent instance without setting uses default settings.
    MockInstanceHandle handle_default(0x2222);
    VkInstance instance_default = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(handle_default, nullptr, {}, &instance_default), VK_SUCCESS);
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_fragment_shading_rate",
                                                    LimitExtensions::Get().GetSettings(handle_default.physical_device())));

    // vku environment variable overrides and VK_GOOGLE_LIMITEXTENSIONS_DISABLE_EXTENSIONS takes priority.
    layer_test::SetEnvironmentSetting("VK_LIMITEXTENSIONS_DISABLE_EXTENSIONS", "VK_EXT_hdr_metadata");
    MockInstanceHandle handle_env(0x3333);
    VkInstance instance_env = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(handle_env, nullptr, {}, &instance_env), VK_SUCCESS);
    const LimitExtensions::Settings env_resolved = LimitExtensions::Get().GetSettings(handle_env.physical_device());
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_EXT_hdr_metadata", env_resolved));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_fragment_shading_rate", env_resolved));

    layer_test::SetEnvironmentSetting("VK_GOOGLE_LIMITEXTENSIONS_DISABLE_EXTENSIONS", "VK_KHR_swapchain");
    MockInstanceHandle handle_vendor_env(0x4444);
    VkInstance instance_vendor_env = VK_NULL_HANDLE;
    ASSERT_EQ(CreateMockInstance(handle_vendor_env, nullptr, {}, &instance_vendor_env), VK_SUCCESS);
    const LimitExtensions::Settings vendor_resolved = LimitExtensions::Get().GetSettings(handle_vendor_env.physical_device());
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_swapchain", vendor_resolved));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_EXT_hdr_metadata", vendor_resolved));

    LayerBaseTestPeer::DestroyInstance(instance_vendor_env, nullptr);
    LayerBaseTestPeer::DestroyInstance(instance_env, nullptr);
    LayerBaseTestPeer::DestroyInstance(instance_default, nullptr);
    LayerBaseTestPeer::DestroyInstance(instance_setting, nullptr);
}

TEST_F(LimitExtensionsTests, CreateInstanceRejectsDisallowedExtensions) {
    TEST_DESCRIPTION("Verify CreateInstance returns VK_ERROR_EXTENSION_NOT_PRESENT when disallowed extensions are requested");

    const char* disabled_value = "VK_EXT_debug_utils";
    const VkLayerSettingEXT disable_setting{kLayerName, "disable_extensions", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &disabled_value};
    const VkLayerSettingsCreateInfoEXT layer_settings{VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT, nullptr, 1,
                                                      &disable_setting};

    MockInstanceHandle mock_handle(0x1111);
    VkInstance instance = VK_NULL_HANDLE;
    EXPECT_EQ(CreateMockInstance(mock_handle, &layer_settings, {"VK_KHR_surface", "VK_EXT_debug_utils"}, &instance),
              VK_ERROR_EXTENSION_NOT_PRESENT);
    EXPECT_EQ(instance, VK_NULL_HANDLE);
    EXPECT_EQ(g_mock_downstream.create_instance_calls, 0);

    // Invalid arguments preserve VK_ERROR_INITIALIZATION_FAILED.
    VkInstanceCreateInfo empty_info{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    EXPECT_EQ(LayerBaseTestPeer::CreateInstance(nullptr, nullptr, &instance), VK_ERROR_INITIALIZATION_FAILED);
    EXPECT_EQ(LayerBaseTestPeer::CreateInstance(&empty_info, nullptr, nullptr), VK_ERROR_INITIALIZATION_FAILED);

    // Allowed extensions pass downstream unmodified.
    EXPECT_EQ(CreateMockInstance(mock_handle, &layer_settings, {"VK_KHR_surface"}, &instance), VK_SUCCESS);
    EXPECT_EQ(instance, mock_handle.instance());
    EXPECT_EQ(g_mock_downstream.create_instance_calls, 1);
    EXPECT_EQ(g_mock_downstream.last_instance_extensions, std::vector<std::string>{"VK_KHR_surface"});

    LayerBaseTestPeer::DestroyInstance(instance, nullptr);
}

TEST_F(LimitExtensionsTests, CreateInstanceLogsMalformedVersionOnceAndStoresFallbackSettings) {
    TEST_DESCRIPTION(
        "Verify CreateInstance reads settings once, emits a single invalid-version warning, and stores fallback 1.3 settings");

    const char* invalid_version = "invalid_version";
    const char* disabled_extension = "VK_KHR_swapchain";
    const VkLayerSettingEXT setting_list[] = {
        {kLayerName, "version", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &invalid_version},
        {kLayerName, "disable_extensions", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &disabled_extension},
    };
    const VkLayerSettingsCreateInfoEXT layer_settings{VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT, nullptr, 2, setting_list};

    MockInstanceHandle mock_handle(0x1111);
    VkInstance instance = VK_NULL_HANDLE;
    testing::internal::CaptureStderr();
    const VkResult create_result = CreateMockInstance(mock_handle, &layer_settings, {}, &instance);
    const std::string stderr_output = testing::internal::GetCapturedStderr();

    ASSERT_EQ(create_result, VK_SUCCESS);

    const std::string warning_prefix = "LimitExtensions: Invalid version";
    const std::string::size_type first_warning = stderr_output.find(warning_prefix);
    ASSERT_NE(first_warning, std::string::npos) << stderr_output;
    EXPECT_EQ(stderr_output.find(warning_prefix, first_warning + warning_prefix.size()), std::string::npos) << stderr_output;
    EXPECT_NE(stderr_output.find("'invalid_version'"), std::string::npos) << stderr_output;

    const LimitExtensions::Settings resolved = LimitExtensions::Get().GetSettings(mock_handle.physical_device());
    EXPECT_EQ(resolved.target_version, VK_API_VERSION_1_3);
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_swapchain", resolved));
    EXPECT_FALSE(LimitExtensions::IsExtensionAllowed("VK_KHR_maintenance5", resolved));
    EXPECT_TRUE(LimitExtensions::IsExtensionAllowed("VK_KHR_dynamic_rendering", resolved));

    LayerBaseTestPeer::DestroyInstance(instance, nullptr);
}

}  // namespace layersvt
