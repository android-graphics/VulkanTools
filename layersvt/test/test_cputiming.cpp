/*
 * Copyright (c) 2024 Your Company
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
#include "cpu_timing/cputiming.h"
#include "test/common/layer_base_test_peer.h"

#include <vulkan/vulkan_core.h>

#include <gtest/gtest.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

static const char* kLayerName = "VK_LAYER_GOOGLE_CPUTiming";

class CpuTimingTests : public VkTestFramework {
   public:
    ~CpuTimingTests() {};

    static void SetUpTestSuite() {}
    static void TearDownTestSuite() {};

   protected:
    void SetUp() override {
        VkTestFramework::SetUp();
        layer_test::ResetLayer<CpuTiming>();
    }

    void TearDown() override {
        layer_test::ResetLayer<CpuTiming>(true);
        VkTestFramework::TearDown();
    }
};

TEST_F(CpuTimingTests, InitLayer) {
    TEST_DESCRIPTION("Test Creating a Vulkan Instance with CPUTiming layer");

    testing::internal::CaptureStdout();

    layer_test::VulkanInstanceBuilder inst_builder;
    VkResult err = inst_builder.Init(kLayerName);
    EXPECT_EQ(err, VK_SUCCESS);

    VkPhysicalDevice phys_dev = VK_NULL_HANDLE;
    err = inst_builder.GetPhysicalDevice(&phys_dev);
    if (err == VK_SUCCESS) {
        EXPECT_NE(phys_dev, VK_NULL_HANDLE);
    }

    inst_builder.Reset();

    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("VulkanCPUTiming/Other vkCreateInstance:"), std::string::npos);
    EXPECT_NE(output.find("ns"), std::string::npos);
    if (err == VK_SUCCESS) {
        EXPECT_NE(output.find("vkEnumeratePhysicalDevices:"), std::string::npos);
    }
}

TEST_F(CpuTimingTests, ManifestTest) {
    TEST_DESCRIPTION("Verify CPUTiming LayerManifest properties, extension enumeration, and tool properties");

    // Test EnumerateInstanceLayerProperties
    uint32_t property_count = 0;
    VkResult result = layersvt::LayerBaseTestPeer::EnumerateInstanceLayerProperties(&property_count, nullptr);
    ASSERT_EQ(result, VK_SUCCESS);
    ASSERT_EQ(property_count, 1u);

    VkLayerProperties layer_properties{};
    result = layersvt::LayerBaseTestPeer::EnumerateInstanceLayerProperties(&property_count, &layer_properties);
    EXPECT_EQ(result, VK_SUCCESS);
    EXPECT_STREQ(layer_properties.layerName, kLayerName);
    EXPECT_STREQ(layer_properties.description, "layer: CPUTiming");
    EXPECT_EQ(layer_properties.specVersion, VK_MAKE_VERSION(1, 4, VK_HEADER_VERSION));
    EXPECT_EQ(layer_properties.implementationVersion, VK_MAKE_VERSION(0, 2, 0));

    // Test EnumerateDeviceLayerProperties
    property_count = 0;
    result = layersvt::LayerBaseTestPeer::EnumerateDeviceLayerProperties(VK_NULL_HANDLE, &property_count, nullptr);
    ASSERT_EQ(result, VK_SUCCESS);
    ASSERT_EQ(property_count, 1u);

    VkLayerProperties device_layer_properties{};
    result = layersvt::LayerBaseTestPeer::EnumerateDeviceLayerProperties(VK_NULL_HANDLE, &property_count,
                                                                         &device_layer_properties);
    EXPECT_EQ(result, VK_SUCCESS);
    EXPECT_STREQ(device_layer_properties.layerName, kLayerName);
    EXPECT_STREQ(device_layer_properties.description, "layer: CPUTiming");
    EXPECT_EQ(device_layer_properties.specVersion, VK_MAKE_VERSION(1, 4, VK_HEADER_VERSION));
    EXPECT_EQ(device_layer_properties.implementationVersion, VK_MAKE_VERSION(0, 2, 0));

    // Test EnumerateInstanceExtensionProperties (no instance extensions)
    property_count = 0;
    result = layersvt::LayerBaseTestPeer::EnumerateInstanceExtensionProperties(kLayerName, &property_count, nullptr);
    EXPECT_EQ(result, VK_SUCCESS);
    EXPECT_EQ(property_count, 0u);

    // Query non-matching layer name returns VK_ERROR_LAYER_NOT_PRESENT
    property_count = 0;
    result = layersvt::LayerBaseTestPeer::EnumerateInstanceExtensionProperties("VK_LAYER_NONEXISTENT", &property_count, nullptr);
    EXPECT_EQ(result, VK_ERROR_LAYER_NOT_PRESENT);

    // Test EnumerateDeviceExtensionProperties (advertises VK_EXT_tooling_info)
    property_count = 0;
    result = layersvt::LayerBaseTestPeer::EnumerateDeviceExtensionProperties(VK_NULL_HANDLE, kLayerName, &property_count, nullptr);
    ASSERT_EQ(result, VK_SUCCESS);
    ASSERT_EQ(property_count, 1u);

    std::vector<VkExtensionProperties> extensions(property_count);
    result = layersvt::LayerBaseTestPeer::EnumerateDeviceExtensionProperties(VK_NULL_HANDLE, kLayerName, &property_count,
                                                                             extensions.data());
    ASSERT_EQ(result, VK_SUCCESS);
    ASSERT_EQ(property_count, 1u);
    EXPECT_STREQ(extensions[0].extensionName, VK_EXT_TOOLING_INFO_EXTENSION_NAME);
    EXPECT_EQ(extensions[0].specVersion, static_cast<uint32_t>(VK_EXT_TOOLING_INFO_SPEC_VERSION));

    // Test GetPhysicalDeviceToolProperties via LayerBase
    uint32_t tool_count = 0;
    result = layersvt::LayerBaseTestPeer::GetPhysicalDeviceToolProperties(VK_NULL_HANDLE, &tool_count, nullptr);
    ASSERT_EQ(result, VK_SUCCESS);
    ASSERT_EQ(tool_count, 1u);

    VkPhysicalDeviceToolPropertiesEXT tool_properties{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TOOL_PROPERTIES_EXT};
    result = layersvt::LayerBaseTestPeer::GetPhysicalDeviceToolProperties(VK_NULL_HANDLE, &tool_count, &tool_properties);
    ASSERT_EQ(result, VK_SUCCESS);
    ASSERT_EQ(tool_count, 1u);
    EXPECT_STREQ(tool_properties.name, "CPUTiming");
    EXPECT_STREQ(tool_properties.layer, kLayerName);
    EXPECT_STREQ(tool_properties.version, "1");
    EXPECT_EQ(tool_properties.purposes, VK_TOOL_PURPOSE_PROFILING_BIT_EXT | VK_TOOL_PURPOSE_TRACING_BIT_EXT);
    EXPECT_STREQ(tool_properties.description, "The CPUTiming utility layer measures the timing of API calls.");
}

TEST_F(CpuTimingTests, ExtensionCommandsRequireDownstreamTest) {
    TEST_DESCRIPTION("Verify LayerBase centrally gates CPUTiming instance and device hooks on downstream support");

    void* mock_instance_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x1111));
    auto mock_instance = reinterpret_cast<VkInstance>(&mock_instance_vtable);
    void* mock_device_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x2222));
    auto mock_device = reinterpret_cast<VkDevice>(&mock_device_vtable);

    // vkEnumerateInstanceVersion is resolved by the loader and never intercepted by CPUTiming.
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceVersion"), nullptr);

    // Without registered dispatch tables, built-in LayerBase overrides resolve while downstream-backed
    // core, post-1.0, and extension commands all return nullptr.
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceToolProperties"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceToolPropertiesEXT"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkEnumeratePhysicalDevices"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkEnumeratePhysicalDeviceGroups"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkDestroySurfaceKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkQueuePresentKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkCmdDraw"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkQueuePresentKHR"), nullptr);

    auto& dtm = layersvt::LayerBaseTestPeer::GetDispatchTableManager(*layersvt::LayerBase::Get());
    auto* inst_table = dtm.InitInstanceTable(mock_instance, [](VkInstance, const char* name) -> PFN_vkVoidFunction {
        if (strcmp(name, "vkEnumeratePhysicalDevices") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(+[]() {});
        }
        return nullptr;
    });
    auto* dev_table = dtm.InitDeviceTable(mock_device, [](VkDevice, const char* name) -> PFN_vkVoidFunction {
        if (strcmp(name, "vkCmdDraw") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(+[]() {});
        }
        return nullptr;
    });

    // Core commands exposed downstream resolve; unsupported 1.1+ and extension commands remain nullptr.
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkEnumeratePhysicalDevices"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkEnumeratePhysicalDeviceGroups"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceFeatures2"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkDestroySurfaceKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkQueuePresentKHR"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkCmdDraw"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkQueuePresentKHR"), nullptr);

    // Once downstream GetInstanceProcAddr / GetDeviceProcAddr expose them, CPUTiming returns its timed hooks.
    inst_table->GetInstanceProcAddr = [](VkInstance, const char* name) -> PFN_vkVoidFunction {
        if (strcmp(name, "vkEnumeratePhysicalDevices") == 0 || strcmp(name, "vkEnumeratePhysicalDeviceGroups") == 0 ||
            strcmp(name, "vkGetPhysicalDeviceFeatures2") == 0 || strcmp(name, "vkDestroySurfaceKHR") == 0 ||
            strcmp(name, "vkQueuePresentKHR") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(+[]() {});
        }
        return nullptr;
    };
    dev_table->GetDeviceProcAddr = [](VkDevice, const char* name) -> PFN_vkVoidFunction {
        if (strcmp(name, "vkCmdDraw") == 0 || strcmp(name, "vkQueuePresentKHR") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(+[]() {});
        }
        return nullptr;
    };

    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkEnumeratePhysicalDeviceGroups"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceFeatures2"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkDestroySurfaceKHR"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkQueuePresentKHR"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkQueuePresentKHR"), nullptr);

    // A null handle never resolves non-global commands, even when downstream tables support them.
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumeratePhysicalDeviceGroups"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkDestroySurfaceKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkQueuePresentKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(VK_NULL_HANDLE, "vkQueuePresentKHR"), nullptr);
}

TEST_F(CpuTimingTests, TemplateMethodDispatchTest) {
    TEST_DESCRIPTION("Verify CpuTiming virtual LayerBase overrides and layer command hooks");

    // Layer-specific instance commands registered in GetLayerInstanceCommand
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkGetPhysicalDeviceFeatures"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkEnumeratePhysicalDevices"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkEnumeratePhysicalDeviceGroups"), nullptr);

    // Built-in lifecycle, enumeration, and tool-property instance commands routed via LayerBase::Dispatch*
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkGetInstanceProcAddr"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkCreateInstance"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkDestroyInstance"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkEnumerateInstanceExtensionProperties"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkEnumerateInstanceLayerProperties"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkEnumerateDeviceLayerProperties"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkEnumerateDeviceExtensionProperties"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkCreateDevice"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkGetPhysicalDeviceToolPropertiesEXT"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkGetPhysicalDeviceToolProperties"), nullptr);

    // Layer-specific device commands registered in GetLayerDeviceCommand
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkCmdDraw"), nullptr);

    // Built-in lifecycle device commands routed via LayerBase::Dispatch*
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkCreateDevice"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkDestroyDevice"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkGetDeviceProcAddr"), nullptr);

    // Global commands resolvable with VK_NULL_HANDLE via GetInstanceProcAddr
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkGetInstanceProcAddr"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkCreateInstance"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceExtensionProperties"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceLayerProperties"), nullptr);

    // Non-global commands return nullptr when passed VK_NULL_HANDLE
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkGetPhysicalDeviceToolPropertiesEXT"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkGetPhysicalDeviceToolProperties"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkGetPhysicalDeviceFeatures"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkCmdDraw"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(VK_NULL_HANDLE, "vkCmdDraw"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkNonExistentCmd"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(VK_NULL_HANDLE, "vkNonExistentCmd"), nullptr);

    // Non-global commands resolvable with valid instance/device handles and emit timing when invoked
    void* mock_instance_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x1234));
    VkInstance mock_instance = reinterpret_cast<VkInstance>(&mock_instance_vtable);
    void* mock_device_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x5678));
    VkDevice mock_device = reinterpret_cast<VkDevice>(&mock_device_vtable);
    static uint32_t recorded_vertex_count = 0;
    recorded_vertex_count = 0;
    auto& dtm = layersvt::LayerBaseTestPeer::GetDispatchTableManager(*layersvt::LayerBase::Get());
    dtm.InitInstanceTable(mock_instance, [](VkInstance, const char* name) -> PFN_vkVoidFunction {
        if (strcmp(name, "vkGetPhysicalDeviceFeatures") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(+[](VkPhysicalDevice, VkPhysicalDeviceFeatures*) {});
        }
        return nullptr;
    });
    dtm.InitDeviceTable(mock_device, [](VkDevice, const char* name) -> PFN_vkVoidFunction {
        if (strcmp(name, "vkCmdDraw") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(
                +[](VkCommandBuffer, uint32_t vertex_count, uint32_t, uint32_t, uint32_t) {
                    recorded_vertex_count = vertex_count;
                });
        }
        return nullptr;
    });
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceToolPropertiesEXT"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceToolProperties"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceFeatures"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkQueuePresentKHR"), nullptr);

    auto cmd_draw = reinterpret_cast<PFN_vkCmdDraw>(
        layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkCmdDraw"));
    ASSERT_NE(cmd_draw, nullptr);
    auto enum_layers = reinterpret_cast<PFN_vkEnumerateInstanceLayerProperties>(
        layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceLayerProperties"));
    ASSERT_NE(enum_layers, nullptr);
    auto enum_dev_layers = reinterpret_cast<PFN_vkEnumerateDeviceLayerProperties>(
        layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkEnumerateDeviceLayerProperties"));
    ASSERT_NE(enum_dev_layers, nullptr);
    auto tool_props_ext = reinterpret_cast<PFN_vkGetPhysicalDeviceToolPropertiesEXT>(
        layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceToolPropertiesEXT"));
    ASSERT_NE(tool_props_ext, nullptr);

    // Each command gets its own capture so that a timer started by one command cannot satisfy another's check.
    void* mock_cmd_object = mock_device_vtable;
    testing::internal::CaptureStdout();
    cmd_draw(reinterpret_cast<VkCommandBuffer>(&mock_cmd_object), 3u, 1u, 0u, 0u);
    std::string cmd_draw_log = testing::internal::GetCapturedStdout();
    EXPECT_EQ(recorded_vertex_count, 3u);
    EXPECT_NE(cmd_draw_log.find("VulkanCPUTiming/VkCmd vkCmdDraw:"), std::string::npos);

    testing::internal::CaptureStdout();
    uint32_t layer_count = 0;
    EXPECT_EQ(enum_layers(&layer_count, nullptr), VK_SUCCESS);
    EXPECT_EQ(layer_count, 1u);
    std::string enum_layers_log = testing::internal::GetCapturedStdout();
    EXPECT_NE(enum_layers_log.find("VulkanCPUTiming/Other vkEnumerateInstanceLayerProperties:"), std::string::npos);

    testing::internal::CaptureStdout();
    uint32_t dev_layer_count = 0;
    EXPECT_EQ(enum_dev_layers(VK_NULL_HANDLE, &dev_layer_count, nullptr), VK_SUCCESS);
    EXPECT_EQ(dev_layer_count, 1u);
    std::string enum_dev_layers_log = testing::internal::GetCapturedStdout();
    EXPECT_NE(enum_dev_layers_log.find("VulkanCPUTiming/VkPhysicalDevice vkEnumerateDeviceLayerProperties:"), std::string::npos);
    EXPECT_EQ(enum_dev_layers_log.find("vkEnumerateInstanceLayerProperties:"), std::string::npos);

    testing::internal::CaptureStdout();
    uint32_t tool_count = 0;
    EXPECT_EQ(tool_props_ext(VK_NULL_HANDLE, &tool_count, nullptr), VK_SUCCESS);
    EXPECT_EQ(tool_count, 1u);
    std::string tool_props_log = testing::internal::GetCapturedStdout();
    EXPECT_NE(tool_props_log.find("VulkanCPUTiming/VkPhysicalDevice vkGetPhysicalDeviceToolProperties:"), std::string::npos);
}

TEST_F(CpuTimingTests, ProcAddrEntryPointsAreTimedTest) {
    TEST_DESCRIPTION("Verify both LayerEntrypoints proc-addr calls and resolved proc-addr pointers are timed");

    auto get_instance_proc_addr =
        reinterpret_cast<PFN_vkGetInstanceProcAddr>(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkGetInstanceProcAddr"));
    ASSERT_NE(get_instance_proc_addr, nullptr);
    auto get_device_proc_addr =
        reinterpret_cast<PFN_vkGetDeviceProcAddr>(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkGetDeviceProcAddr"));
    ASSERT_NE(get_device_proc_addr, nullptr);

    testing::internal::CaptureStdout();
    EXPECT_NE(get_instance_proc_addr(VK_NULL_HANDLE, "vkCreateInstance"), nullptr);
    EXPECT_EQ(get_device_proc_addr(VK_NULL_HANDLE, "vkCmdDraw"), nullptr);
    std::string stdout_log = testing::internal::GetCapturedStdout();

    EXPECT_NE(stdout_log.find("VulkanCPUTiming/VkInstance vkGetInstanceProcAddr:"), std::string::npos);
    EXPECT_NE(stdout_log.find("VulkanCPUTiming/VkDevice vkGetDeviceProcAddr:"), std::string::npos);

    // Direct exported entrypoint dispatch via LayerBase::Dispatch* also routes through CpuTiming overrides.
    testing::internal::CaptureStdout();
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkCreateInstance"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(VK_NULL_HANDLE, "vkCmdDraw"), nullptr);
    stdout_log = testing::internal::GetCapturedStdout();

    EXPECT_NE(stdout_log.find("VulkanCPUTiming/VkInstance vkGetInstanceProcAddr:"), std::string::npos);
    EXPECT_NE(stdout_log.find("VulkanCPUTiming/VkDevice vkGetDeviceProcAddr:"), std::string::npos);
}

TEST_F(CpuTimingTests, InstanceExtensionEnumerationIsTimedTest) {
    TEST_DESCRIPTION("Verify vkEnumerateInstanceExtensionProperties emits timing output");

    testing::internal::CaptureStdout();
    uint32_t property_count = 0;
    EXPECT_EQ(layersvt::LayerBaseTestPeer::EnumerateInstanceExtensionProperties(kLayerName, &property_count, nullptr), VK_SUCCESS);
    std::string stdout_log = testing::internal::GetCapturedStdout();

    EXPECT_NE(stdout_log.find("VulkanCPUTiming/Other vkEnumerateInstanceExtensionProperties:"), std::string::npos);
}

TEST_F(CpuTimingTests, DeviceExtensionEnumerationIsTimedTest) {
    TEST_DESCRIPTION("Verify vkEnumerateDeviceExtensionProperties emits timing output");

    testing::internal::CaptureStdout();
    uint32_t property_count = 0;
    EXPECT_EQ(layersvt::LayerBaseTestPeer::EnumerateDeviceExtensionProperties(VK_NULL_HANDLE, kLayerName, &property_count, nullptr),
              VK_SUCCESS);
    std::string stdout_log = testing::internal::GetCapturedStdout();

    EXPECT_NE(stdout_log.find("VulkanCPUTiming/VkPhysicalDevice vkEnumerateDeviceExtensionProperties:"), std::string::npos);
}

TEST_F(CpuTimingTests, GeneratedInstanceHookIsTimedTest) {
    TEST_DESCRIPTION("Verify a generated instance hook calls downstream and emits timing output");

    void* mock_instance_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x3333));
    auto mock_instance = reinterpret_cast<VkInstance>(&mock_instance_vtable);
    static bool downstream_called = false;
    downstream_called = false;
    auto& dtm = layersvt::LayerBaseTestPeer::GetDispatchTableManager(*layersvt::LayerBase::Get());
    dtm.InitInstanceTable(mock_instance, [](VkInstance, const char* name) -> PFN_vkVoidFunction {
        if (strcmp(name, "vkGetPhysicalDeviceFeatures") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(
                +[](VkPhysicalDevice, VkPhysicalDeviceFeatures*) { downstream_called = true; });
        }
        return nullptr;
    });
    auto get_features = reinterpret_cast<PFN_vkGetPhysicalDeviceFeatures>(
        layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceFeatures"));
    ASSERT_NE(get_features, nullptr);

    // A physical device shares the dispatch key of its instance.
    void* mock_physical_device_object = mock_instance_vtable;
    testing::internal::CaptureStdout();
    VkPhysicalDeviceFeatures features{};
    get_features(reinterpret_cast<VkPhysicalDevice>(&mock_physical_device_object), &features);
    std::string stdout_log = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(downstream_called);
    EXPECT_NE(stdout_log.find("VulkanCPUTiming/VkPhysicalDevice vkGetPhysicalDeviceFeatures:"), std::string::npos);
}

TEST_F(CpuTimingTests, DestroyInstanceIsTimedTest) {
    TEST_DESCRIPTION("Verify vkDestroyInstance calls downstream and emits timing output");

    void* mock_instance_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x4444));
    auto mock_instance = reinterpret_cast<VkInstance>(&mock_instance_vtable);
    static bool downstream_called = false;
    downstream_called = false;
    auto& dtm = layersvt::LayerBaseTestPeer::GetDispatchTableManager(*layersvt::LayerBase::Get());
    dtm.InitInstanceTable(mock_instance, [](VkInstance, const char* name) -> PFN_vkVoidFunction {
        if (strcmp(name, "vkDestroyInstance") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(
                +[](VkInstance, const VkAllocationCallbacks*) { downstream_called = true; });
        }
        return nullptr;
    });

    testing::internal::CaptureStdout();
    layersvt::LayerBaseTestPeer::DestroyInstance(mock_instance, nullptr);
    std::string stdout_log = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(downstream_called);
    EXPECT_NE(stdout_log.find("VulkanCPUTiming/VkInstance vkDestroyInstance:"), std::string::npos);
}

TEST_F(CpuTimingTests, DestroyDeviceIsTimedTest) {
    TEST_DESCRIPTION("Verify vkDestroyDevice calls downstream and emits timing output");

    void* mock_device_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x5555));
    auto mock_device = reinterpret_cast<VkDevice>(&mock_device_vtable);
    static bool downstream_called = false;
    downstream_called = false;
    auto& dtm = layersvt::LayerBaseTestPeer::GetDispatchTableManager(*layersvt::LayerBase::Get());
    dtm.InitDeviceTable(mock_device, [](VkDevice, const char* name) -> PFN_vkVoidFunction {
        if (strcmp(name, "vkDestroyDevice") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(+[](VkDevice, const VkAllocationCallbacks*) { downstream_called = true; });
        }
        return nullptr;
    });

    testing::internal::CaptureStdout();
    layersvt::LayerBaseTestPeer::DestroyDevice(mock_device, nullptr);
    std::string stdout_log = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(downstream_called);
    EXPECT_NE(stdout_log.find("VulkanCPUTiming/VkDevice vkDestroyDevice:"), std::string::npos);
}

TEST_F(CpuTimingTests, RejectedCreateDeviceIsTimedTest) {
    TEST_DESCRIPTION("Verify vkCreateDevice emits timing output when LayerBase rejects the call");

    VkDeviceCreateInfo create_info{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    VkDevice device = VK_NULL_HANDLE;
    testing::internal::CaptureStdout();
    EXPECT_EQ(layersvt::LayerBaseTestPeer::CreateDevice(VK_NULL_HANDLE, &create_info, nullptr, &device),
              VK_ERROR_INITIALIZATION_FAILED);
    std::string stdout_log = testing::internal::GetCapturedStdout();

    EXPECT_NE(stdout_log.find("VulkanCPUTiming/VkPhysicalDevice vkCreateDevice:"), std::string::npos);
}
