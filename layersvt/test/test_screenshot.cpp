/*
 * Copyright (c) 2023 The Khronos Group Inc.
 * Copyright (c) 2023 Valve Corporation
 * Copyright (c) 2023 LunarG, Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Author: Christophe Riccio <christophe@lunarg.com>
 */

#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_beta.h>

#include <gtest/gtest.h>
#include "layer_test_helper.h"
#include "../screenshot/screenshot.h"
#include "test/common/layer_base_test_peer.h"

#include <cstdarg>
#include <cstring>
#include <mutex>
#include <thread>
#include <vector>

namespace screenshot {
extern std::mutex globalLock;
extern std::thread screenshotWriterThread;
extern bool shutdownScreenshotThread;
extern bool screenshotThreadStarted;
extern VkuLayerSettingSet globalLayerSettingSet;
extern VkQueue getQueueForScreenshot(VkDevice device);
}  // namespace screenshot

namespace {

thread_local VkDevice g_next_mock_device = VK_NULL_HANDLE;

VKAPI_ATTR VkResult VKAPI_CALL MockCreateDevice(VkPhysicalDevice, const VkDeviceCreateInfo*, const VkAllocationCallbacks*,
                                                VkDevice* out_device) {
    *out_device = g_next_mock_device;
    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL MockDestroyDevice(VkDevice, const VkAllocationCallbacks*) {}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL MockChainGipa(VkInstance, const char* name) {
    if (std::strcmp(name, "vkCreateDevice") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(&MockCreateDevice);
    }
    return nullptr;
}

VkResult CreateMockDevice(VkPhysicalDevice physical_device, VkDevice target_device, PFN_vkGetDeviceProcAddr chain_gdpa,
                          VkDevice* out_device) {
    g_next_mock_device = target_device;
    VkLayerDeviceLink link{nullptr, &MockChainGipa, chain_gdpa};
    VkLayerDeviceCreateInfo chain{VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO, nullptr, VK_LAYER_LINK_INFO, {&link}};
    VkDeviceCreateInfo create_info{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, &chain};
    return layersvt::LayerBaseTestPeer::CreateDevice(physical_device, &create_info, nullptr, out_device);
}

}  // namespace

static const char* kLayerName = "VK_LAYER_LUNARG_screenshot";

class ScreenshotTests : public VkTestFramework {
   public:
    ~ScreenshotTests(){};

    static void SetUpTestSuite() {}
    static void TearDownTestSuite(){};

   protected:
    void SetUp() override {
        VkTestFramework::SetUp();
        layer_test::ResetLayer<screenshot::Screenshot>();
    }

    void TearDown() override {
        layer_test::ResetLayer<screenshot::Screenshot>(true);
        VkTestFramework::TearDown();
    }
};

TEST_F(ScreenshotTests, init_layer) {
    TEST_DESCRIPTION("Test Creating a Vulkan Instance with a layer");

    VkBool32 file = VK_TRUE;
    const char* frames = "8-2";
    const char* format = "UNORM";

    const std::vector<VkLayerSettingEXT> settings = {{kLayerName, "frames", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &frames},
                                                     {kLayerName, "format", VK_LAYER_SETTING_TYPE_STRING_EXT, 1, &format}};

    layer_test::VulkanInstanceBuilder inst_builder;
    VkResult err = inst_builder.Init(settings);
    EXPECT_EQ(err, VK_SUCCESS);
}

TEST_F(ScreenshotTests, get_device_queue2) {
    TEST_DESCRIPTION("Test vkGetDeviceQueue2 forwards VkDeviceQueueInfo2 flags instead of downgrading to vkGetDeviceQueue");

    layer_test::VulkanInstanceBuilder inst_builder;
    VkResult err = inst_builder.Init(kLayerName);
    ASSERT_EQ(err, VK_SUCCESS);

    VkPhysicalDevice phys_dev = VK_NULL_HANDLE;
    err = inst_builder.GetPhysicalDevice(&phys_dev);
    if (err != VK_SUCCESS || phys_dev == VK_NULL_HANDLE) {
        GTEST_SKIP() << "No Vulkan physical device available";
    }

    float queue_priority = 1.0f;
    VkDeviceQueueCreateInfo queue_create_info = {};
    queue_create_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queue_create_info.queueFamilyIndex = 0;
    queue_create_info.queueCount = 1;
    queue_create_info.pQueuePriorities = &queue_priority;

    VkDeviceCreateInfo device_create_info = {};
    device_create_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    device_create_info.queueCreateInfoCount = 1;
    device_create_info.pQueueCreateInfos = &queue_create_info;

    VkDevice device = VK_NULL_HANDLE;
    err = vkCreateDevice(phys_dev, &device_create_info, nullptr, &device);
    ASSERT_EQ(err, VK_SUCCESS);
    ASSERT_NE(device, VK_NULL_HANDLE);

    VkDeviceQueueInfo2 queue_info = {};
    queue_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_INFO_2;
    queue_info.flags = 0;
    queue_info.queueFamilyIndex = 0;
    queue_info.queueIndex = 0;

    VkQueue queue = VK_NULL_HANDLE;
    vkGetDeviceQueue2(device, &queue_info, &queue);
    EXPECT_NE(queue, VK_NULL_HANDLE);

    // Querying a queue with mismatched flags (protected when created unprotected) must forward
    // pQueueInfo to the driver's vkGetDeviceQueue2 rather than stripping flags via vkGetDeviceQueue.
    VkDeviceQueueInfo2 protected_queue_info = queue_info;
    protected_queue_info.flags = VK_DEVICE_QUEUE_CREATE_PROTECTED_BIT;
    VkQueue protected_queue = queue;
    vkGetDeviceQueue2(device, &protected_queue_info, &protected_queue);
    EXPECT_EQ(protected_queue, VK_NULL_HANDLE);

    vkDestroyDevice(device, nullptr);
}

TEST_F(ScreenshotTests, ManifestTest) {
    TEST_DESCRIPTION("Verify Screenshot LayerManifest properties, extension enumeration, and tool properties");

    // Test EnumerateInstanceLayerProperties
    uint32_t property_count = 0;
    VkResult result = layersvt::LayerBaseTestPeer::EnumerateInstanceLayerProperties(&property_count, nullptr);
    EXPECT_EQ(result, VK_SUCCESS);
    ASSERT_EQ(property_count, 1u);

    VkLayerProperties layer_properties{};
    result = layersvt::LayerBaseTestPeer::EnumerateInstanceLayerProperties(&property_count, &layer_properties);
    EXPECT_EQ(result, VK_SUCCESS);
    EXPECT_STREQ(layer_properties.layerName, kLayerName);
    EXPECT_STREQ(layer_properties.description, "Layer: screenshot");
    EXPECT_EQ(layer_properties.specVersion, VK_MAKE_VERSION(1, 0, 68));
    EXPECT_EQ(layer_properties.implementationVersion, 1u);

    // Test EnumerateDeviceLayerProperties
    property_count = 0;
    result = layersvt::LayerBaseTestPeer::EnumerateDeviceLayerProperties(VK_NULL_HANDLE, &property_count, nullptr);
    EXPECT_EQ(result, VK_SUCCESS);
    EXPECT_EQ(property_count, 1u);

    // Test EnumerateInstanceExtensionProperties (no extensions)
    property_count = 0;
    result = layersvt::LayerBaseTestPeer::EnumerateInstanceExtensionProperties(kLayerName, &property_count, nullptr);
    EXPECT_EQ(result, VK_SUCCESS);
    EXPECT_EQ(property_count, 0u);

    // Query non-matching layer name returns VK_ERROR_LAYER_NOT_PRESENT
    property_count = 0;
    result = layersvt::LayerBaseTestPeer::EnumerateInstanceExtensionProperties("VK_LAYER_NONEXISTENT", &property_count, nullptr);
    EXPECT_EQ(result, VK_ERROR_LAYER_NOT_PRESENT);

    // Test EnumerateDeviceExtensionProperties (no extensions)
    property_count = 0;
    result = layersvt::LayerBaseTestPeer::EnumerateDeviceExtensionProperties(VK_NULL_HANDLE, kLayerName, &property_count, nullptr);
    EXPECT_EQ(result, VK_SUCCESS);
    EXPECT_EQ(property_count, 0u);

    // Test GetPhysicalDeviceToolProperties via LayerBase
    uint32_t tool_count = 0;
    result = layersvt::LayerBaseTestPeer::GetPhysicalDeviceToolProperties(VK_NULL_HANDLE, &tool_count, nullptr);
    EXPECT_EQ(result, VK_SUCCESS);
    ASSERT_EQ(tool_count, 1u);

    VkPhysicalDeviceToolPropertiesEXT tool{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TOOL_PROPERTIES_EXT};
    result = layersvt::LayerBaseTestPeer::GetPhysicalDeviceToolProperties(VK_NULL_HANDLE, &tool_count, &tool);
    EXPECT_EQ(result, VK_SUCCESS);
    EXPECT_EQ(tool_count, 1u);
    EXPECT_STREQ(tool.name, "Screenshot Layer");
    EXPECT_STREQ(tool.version, "1");
    EXPECT_EQ(tool.purposes,
              VK_TOOL_PURPOSE_PROFILING_BIT_EXT | VK_TOOL_PURPOSE_TRACING_BIT_EXT | VK_TOOL_PURPOSE_ADDITIONAL_FEATURES_BIT_EXT);
    EXPECT_STREQ(tool.description, "The VK_LAYER_LUNARG_screenshot layer records frames to image files.");
    EXPECT_STREQ(tool.layer, kLayerName);
}

TEST_F(ScreenshotTests, SwapchainCommandsRequireDownstreamTest) {
    TEST_DESCRIPTION("Verify LayerBase centrally gates Screenshot queue and VK_KHR_swapchain hooks on downstream support");

    void* mock_instance_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x1111));
    auto mock_instance = reinterpret_cast<VkInstance>(&mock_instance_vtable);
    void* mock_device_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x2222));
    auto mock_device = reinterpret_cast<VkDevice>(&mock_device_vtable);

    // Without registered dispatch tables, no downstream-backed device commands resolve.
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetDeviceQueue"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkCreateSwapchainKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkGetDeviceQueue"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkCreateSwapchainKHR"), nullptr);

    // When downstream exposes only core queue queries, queue hooks resolve while swapchain hooks remain nullptr.
    static const PFN_vkVoidFunction downstream_stub = reinterpret_cast<PFN_vkVoidFunction>(+[]() {});
    auto& dtm = layersvt::LayerBaseTestPeer::GetDispatchTableManager(*layersvt::LayerBase::Get());
    auto* inst_table = dtm.InitInstanceTable(mock_instance, [](VkInstance, const char* name) -> PFN_vkVoidFunction {
        if (std::strcmp(name, "vkGetDeviceQueue") == 0 || std::strcmp(name, "vkGetDeviceQueue2") == 0) {
            return downstream_stub;
        }
        return nullptr;
    });
    auto* dev_table = dtm.InitDeviceTable(mock_device, [](VkDevice, const char* name) -> PFN_vkVoidFunction {
        if (std::strcmp(name, "vkGetDeviceQueue") == 0 || std::strcmp(name, "vkGetDeviceQueue2") == 0) {
            return downstream_stub;
        }
        return nullptr;
    });

    for (const char* command : {"vkGetDeviceQueue", "vkGetDeviceQueue2"}) {
        const PFN_vkVoidFunction layer_hook = layersvt::LayerBaseTestPeer::GetKnownDeviceCommand(command);
        EXPECT_NE(layer_hook, nullptr) << command;
        EXPECT_NE(layer_hook, downstream_stub) << command;
        EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, command), layer_hook) << command;
        EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, command), layer_hook) << command;
    }
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkCreateSwapchainKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkDestroySwapchainKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkQueuePresentKHR"), nullptr);

    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkCreateSwapchainKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkDestroySwapchainKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkQueuePresentKHR"), nullptr);

    // Once downstream exposes VK_KHR_swapchain, both GIPA and GDPA resolve Screenshot's swapchain hooks.
    inst_table->GetInstanceProcAddr = [](VkInstance, const char* name) -> PFN_vkVoidFunction {
        if (std::strcmp(name, "vkCreateSwapchainKHR") == 0 || std::strcmp(name, "vkDestroySwapchainKHR") == 0 ||
            std::strcmp(name, "vkQueuePresentKHR") == 0) {
            return downstream_stub;
        }
        return nullptr;
    };
    dev_table->GetDeviceProcAddr = [](VkDevice, const char* name) -> PFN_vkVoidFunction {
        if (std::strcmp(name, "vkCreateSwapchainKHR") == 0 || std::strcmp(name, "vkDestroySwapchainKHR") == 0 ||
            std::strcmp(name, "vkQueuePresentKHR") == 0) {
            return downstream_stub;
        }
        return nullptr;
    };
    for (const char* command : {"vkCreateSwapchainKHR", "vkDestroySwapchainKHR", "vkQueuePresentKHR"}) {
        const PFN_vkVoidFunction layer_hook = layersvt::LayerBaseTestPeer::GetKnownDeviceCommand(command);
        EXPECT_NE(layer_hook, nullptr) << command;
        EXPECT_NE(layer_hook, downstream_stub) << command;
        EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, command), layer_hook) << command;
        EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, command), layer_hook) << command;
    }
}

TEST_F(ScreenshotTests, DeviceLifecycleAndCleanupTest) {
    TEST_DESCRIPTION("Verify CreateDevice tracks devices and DestroyDevice cleans up dispatch tables and deviceMap");

    void* mock_instance_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x1000));
    auto mock_instance = reinterpret_cast<VkInstance>(&mock_instance_vtable);
    auto mock_physical_device = reinterpret_cast<VkPhysicalDevice>(&mock_instance_vtable);

    static void* mock_dev1_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x2000));
    static void* mock_dev2_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x3000));
    static const VkDevice kMockDev1 = reinterpret_cast<VkDevice>(&mock_dev1_vtable);
    static const VkDevice kMockDev2 = reinterpret_cast<VkDevice>(&mock_dev2_vtable);
    static void* mock_queue1_vtable = mock_dev1_vtable;
    static void* mock_queue2_vtable = mock_dev2_vtable;
    static const VkQueue kMockQueue1 = reinterpret_cast<VkQueue>(&mock_queue1_vtable);
    static const VkQueue kMockQueue2 = reinterpret_cast<VkQueue>(&mock_queue2_vtable);

    struct MockDispatch {
        static VKAPI_ATTR void VKAPI_CALL GetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice,
                                                                                 uint32_t* pQueueFamilyPropertyCount,
                                                                                 VkQueueFamilyProperties* pQueueFamilyProperties) {
            if (pQueueFamilyProperties == nullptr) {
                *pQueueFamilyPropertyCount = 1;
                return;
            }
            if (*pQueueFamilyPropertyCount > 0) {
                pQueueFamilyProperties[0] = {};
                pQueueFamilyProperties[0].queueFlags = VK_QUEUE_GRAPHICS_BIT;
                pQueueFamilyProperties[0].queueCount = 1;
                *pQueueFamilyPropertyCount = 1;
            }
        }
        static VKAPI_ATTR VkBool32 VKAPI_CALL GetPhysicalDeviceWin32PresentationSupportKHR(VkPhysicalDevice, uint32_t) {
            return VK_TRUE;
        }
        static VKAPI_ATTR void VKAPI_CALL GetDeviceQueue(VkDevice device, uint32_t, uint32_t, VkQueue* pQueue) {
            if (device == kMockDev1) {
                *pQueue = kMockQueue1;
            } else if (device == kMockDev2) {
                *pQueue = kMockQueue2;
            } else {
                *pQueue = VK_NULL_HANDLE;
            }
        }
        static VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL InstanceGipa(VkInstance, const char* name) {
            if (std::strcmp(name, "vkGetPhysicalDeviceQueueFamilyProperties") == 0) {
                return reinterpret_cast<PFN_vkVoidFunction>(&GetPhysicalDeviceQueueFamilyProperties);
            }
            if (std::strcmp(name, "vkGetPhysicalDeviceWin32PresentationSupportKHR") == 0) {
                return reinterpret_cast<PFN_vkVoidFunction>(&GetPhysicalDeviceWin32PresentationSupportKHR);
            }
            return nullptr;
        }
        static VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL ChainGdpa(VkDevice, const char* name) {
            if (std::strcmp(name, "vkDestroyDevice") == 0) {
                return reinterpret_cast<PFN_vkVoidFunction>(&MockDestroyDevice);
            }
            if (std::strcmp(name, "vkGetDeviceQueue") == 0) {
                return reinterpret_cast<PFN_vkVoidFunction>(&GetDeviceQueue);
            }
            return nullptr;
        }
    };

    auto& dtm = layersvt::LayerBaseTestPeer::GetDispatchTableManager(*layersvt::LayerBase::Get());
    dtm.InitInstanceTable(mock_instance, &MockDispatch::InstanceGipa);

    struct ScopedDevice {
        ~ScopedDevice() { Reset(); }
        void Reset() {
            if (handle != VK_NULL_HANDLE) {
                layersvt::LayerBaseTestPeer::DestroyDevice(handle, nullptr);
                handle = VK_NULL_HANDLE;
            }
        }
        VkDevice handle = VK_NULL_HANDLE;
    };

    auto create_device = [&](VkDevice target_device, ScopedDevice& out_device) -> VkResult {
        return CreateMockDevice(mock_physical_device, target_device, &MockDispatch::ChainGdpa, &out_device.handle);
    };

    ScopedDevice dev1;
    ScopedDevice dev2;
    ASSERT_EQ(create_device(kMockDev1, dev1), VK_SUCCESS);
    ASSERT_EQ(dev1.handle, kMockDev1);
    ASSERT_EQ(create_device(kMockDev2, dev2), VK_SUCCESS);
    ASSERT_EQ(dev2.handle, kMockDev2);

    EXPECT_NE(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(dev1.handle), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(dev2.handle), nullptr);

    // Register queues through Screenshot's vkGetDeviceQueue hook so deviceMap tracking is observable even under -DNDEBUG.
    auto get_device_queue1 =
        reinterpret_cast<PFN_vkGetDeviceQueue>(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(dev1.handle, "vkGetDeviceQueue"));
    auto get_device_queue2 =
        reinterpret_cast<PFN_vkGetDeviceQueue>(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(dev2.handle, "vkGetDeviceQueue"));
    ASSERT_NE(get_device_queue1, nullptr);
    ASSERT_NE(get_device_queue2, nullptr);

    VkQueue queue1 = VK_NULL_HANDLE;
    VkQueue queue2 = VK_NULL_HANDLE;
    get_device_queue1(dev1.handle, 0, 0, &queue1);
    get_device_queue2(dev2.handle, 0, 0, &queue2);
    EXPECT_EQ(queue1, kMockQueue1);
    EXPECT_EQ(queue2, kMockQueue2);

    {
        std::lock_guard<std::mutex> lock(screenshot::globalLock);
        EXPECT_EQ(screenshot::getQueueForScreenshot(dev1.handle), kMockQueue1);
        EXPECT_EQ(screenshot::getQueueForScreenshot(dev2.handle), kMockQueue2);
    }

    // Null-device teardown is a no-op and leaves both tracked devices and queues intact.
    layersvt::LayerBaseTestPeer::DestroyDevice(VK_NULL_HANDLE, nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(dev1.handle), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(dev2.handle), nullptr);
    {
        std::lock_guard<std::mutex> lock(screenshot::globalLock);
        EXPECT_EQ(screenshot::getQueueForScreenshot(dev1.handle), kMockQueue1);
        EXPECT_EQ(screenshot::getQueueForScreenshot(dev2.handle), kMockQueue2);
    }

    // Destroying dev1 clears dev1's dispatch table and deviceMap entry while keeping dev2 and its queue intact.
    dev1.Reset();
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(kMockDev1), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(dev2.handle), nullptr);
    {
        std::lock_guard<std::mutex> lock(screenshot::globalLock);
#ifdef NDEBUG
        // In Debug, getQueueForScreenshot asserts on missing entries; PostCreateDevice's duplicate assert checks erasure below.
        EXPECT_EQ(screenshot::getQueueForScreenshot(kMockDev1), VK_NULL_HANDLE);
#endif
        EXPECT_EQ(screenshot::getQueueForScreenshot(dev2.handle), kMockQueue2);
    }

    // Re-creating dev1 trips PostCreateDevice's duplicate assert in Debug if erase failed and has no stale queue.
    ASSERT_EQ(create_device(kMockDev1, dev1), VK_SUCCESS);
    ASSERT_EQ(dev1.handle, kMockDev1);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(dev1.handle), nullptr);
    {
        std::lock_guard<std::mutex> lock(screenshot::globalLock);
        EXPECT_EQ(screenshot::getQueueForScreenshot(dev1.handle), VK_NULL_HANDLE);
        EXPECT_EQ(screenshot::getQueueForScreenshot(dev2.handle), kMockQueue2);
    }

    dev1.Reset();
    dev2.Reset();
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(kMockDev1), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(kMockDev2), nullptr);
#ifdef NDEBUG
    {
        std::lock_guard<std::mutex> lock(screenshot::globalLock);
        EXPECT_EQ(screenshot::getQueueForScreenshot(kMockDev1), VK_NULL_HANDLE);
        EXPECT_EQ(screenshot::getQueueForScreenshot(kMockDev2), VK_NULL_HANDLE);
    }
#endif
}

TEST_F(ScreenshotTests, ConcurrentDeviceCreateDestroyTest) {
    TEST_DESCRIPTION("Verify concurrent CreateDevice and DestroyDevice across threads synchronize deviceMap cleanly");

    void* mock_instance_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x5000));
    auto mock_instance = reinterpret_cast<VkInstance>(&mock_instance_vtable);
    auto mock_physical_device = reinterpret_cast<VkPhysicalDevice>(&mock_instance_vtable);

    struct MockDispatch {
        static VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL NullGipa(VkInstance, const char*) { return nullptr; }
        static VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL ChainGdpa(VkDevice, const char* name) {
            if (std::strcmp(name, "vkDestroyDevice") == 0) {
                return reinterpret_cast<PFN_vkVoidFunction>(&MockDestroyDevice);
            }
            return nullptr;
        }
    };

    auto& dtm = layersvt::LayerBaseTestPeer::GetDispatchTableManager(*layersvt::LayerBase::Get());
    dtm.InitInstanceTable(mock_instance, &MockDispatch::NullGipa);

    constexpr int kThreadCount = 4;
    constexpr int kIterations = 100;

    std::vector<void*> mock_device_vtables(kThreadCount);
    for (int t = 0; t < kThreadCount; ++t) {
        mock_device_vtables[t] = reinterpret_cast<void*>(static_cast<uintptr_t>(0x6000 + t + 1));
    }

    std::vector<std::thread> threads;
    threads.reserve(kThreadCount);
    for (int t = 0; t < kThreadCount; ++t) {
        threads.emplace_back([&, t]() {
            VkDevice thread_device = reinterpret_cast<VkDevice>(&mock_device_vtables[t]);
            for (int i = 0; i < kIterations; ++i) {
                VkDevice created_device = VK_NULL_HANDLE;
                VkResult res = CreateMockDevice(mock_physical_device, thread_device, &MockDispatch::ChainGdpa, &created_device);
                EXPECT_EQ(res, VK_SUCCESS);
                EXPECT_EQ(created_device, thread_device);
                if (res == VK_SUCCESS) {
                    EXPECT_NE(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(created_device), nullptr);
                    layersvt::LayerBaseTestPeer::DestroyDevice(created_device, nullptr);
                    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(thread_device), nullptr);
                }
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }
    for (int t = 0; t < kThreadCount; ++t) {
        EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceDispatchTable(reinterpret_cast<VkDevice>(&mock_device_vtables[t])),
                  nullptr);
    }
}

TEST_F(ScreenshotTests, TemplateMethodDispatchTest) {
    TEST_DESCRIPTION("Verify Screenshot layer-specific hooks and LayerBase template method dispatching");

    // Layer-specific instance commands intercepted
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkGetPhysicalDeviceToolPropertiesEXT"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkGetPhysicalDeviceToolProperties"), nullptr);

    // Common lifecycle instance commands resolved via LayerBase fallback
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkCreateInstance"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkDestroyInstance"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkEnumerateInstanceExtensionProperties"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkEnumerateInstanceLayerProperties"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownInstanceCommand("vkCreateDevice"), nullptr);

    // Layer-specific device commands intercepted
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkGetDeviceQueue"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkGetDeviceQueue2"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkCreateSwapchainKHR"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkDestroySwapchainKHR"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkQueuePresentKHR"), nullptr);

    // Common lifecycle device commands resolved via LayerBase fallback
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
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkGetDeviceQueue"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkQueuePresentKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(VK_NULL_HANDLE, "vkQueuePresentKHR"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(VK_NULL_HANDLE, "vkNonExistentCmd"), nullptr);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(VK_NULL_HANDLE, "vkNonExistentCmd"), nullptr);

    // Non-global commands resolvable with valid instance/device handles when downstream exposes them
    void* mock_instance_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x1234));
    auto mock_instance = reinterpret_cast<VkInstance>(&mock_instance_vtable);
    void* mock_device_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x5678));
    auto mock_device = reinterpret_cast<VkDevice>(&mock_device_vtable);
    static const PFN_vkVoidFunction downstream_stub = reinterpret_cast<PFN_vkVoidFunction>(+[]() {});
    auto& dtm = layersvt::LayerBaseTestPeer::GetDispatchTableManager(*layersvt::LayerBase::Get());
    dtm.InitInstanceTable(mock_instance, [](VkInstance, const char* name) -> PFN_vkVoidFunction {
        if (std::strcmp(name, "vkGetDeviceQueue") == 0 || std::strcmp(name, "vkQueuePresentKHR") == 0) {
            return downstream_stub;
        }
        return nullptr;
    });
    dtm.InitDeviceTable(mock_device, [](VkDevice, const char* name) -> PFN_vkVoidFunction {
        if (std::strcmp(name, "vkGetDeviceQueue") == 0 || std::strcmp(name, "vkGetDeviceQueue2") == 0) {
            return downstream_stub;
        }
        return nullptr;
    });
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceToolPropertiesEXT"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetPhysicalDeviceToolProperties"), nullptr);
    EXPECT_NE(layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkGetDeviceQueue"), downstream_stub);
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkGetDeviceQueue"),
              layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkGetDeviceQueue"));
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetInstanceProcAddr(mock_instance, "vkQueuePresentKHR"),
              layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkQueuePresentKHR"));
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkGetDeviceQueue"),
              layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkGetDeviceQueue"));
    EXPECT_EQ(layersvt::LayerBaseTestPeer::GetDeviceProcAddr(mock_device, "vkGetDeviceQueue2"),
              layersvt::LayerBaseTestPeer::GetKnownDeviceCommand("vkGetDeviceQueue2"));
}

TEST_F(ScreenshotTests, LayerResetStopsWriterThreadWithoutDestroyInstance) {
    TEST_DESCRIPTION(
        "Verify destroying Screenshot via ResetLayer without DestroyInstance joins screenshotWriterThread before ~LayerBase");

    static void* mock_instance_vtable = reinterpret_cast<void*>(static_cast<uintptr_t>(0x4000));
    PFN_vkGetInstanceProcAddr mock_gipa = [](VkInstance, const char* name) -> PFN_vkVoidFunction {
        if (std::strcmp(name, "vkCreateInstance") == 0) {
            return reinterpret_cast<PFN_vkVoidFunction>(
                +[](const VkInstanceCreateInfo*, const VkAllocationCallbacks*, VkInstance* out_instance) -> VkResult {
                    *out_instance = reinterpret_cast<VkInstance>(&mock_instance_vtable);
                    return VK_SUCCESS;
                });
        }
        return nullptr;
    };

    auto run_cycle = [&]() {
        VkLayerInstanceLink link{nullptr, mock_gipa, nullptr};
        VkLayerInstanceCreateInfo chain{VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO, nullptr, VK_LAYER_LINK_INFO, {&link}};
        VkInstanceCreateInfo create_info{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, &chain};

        VkInstance instance = VK_NULL_HANDLE;
        ASSERT_EQ(layersvt::LayerBaseTestPeer::CreateInstance(&create_info, nullptr, &instance), VK_SUCCESS);
        ASSERT_NE(instance, VK_NULL_HANDLE);

        {
            std::lock_guard<std::mutex> lock(screenshot::globalLock);
            EXPECT_TRUE(screenshot::screenshotThreadStarted);
        }

        // Destroy Screenshot without calling DestroyInstance; ~Screenshot must join the writer thread before ~LayerBase.
        layer_test::ResetLayer<screenshot::Screenshot>(true);
        EXPECT_EQ(layersvt::LayerBase::Get(), nullptr);

        EXPECT_FALSE(screenshot::screenshotWriterThread.joinable());
        {
            std::lock_guard<std::mutex> lock(screenshot::globalLock);
            EXPECT_FALSE(screenshot::screenshotThreadStarted);
            EXPECT_FALSE(screenshot::shutdownScreenshotThread);
            if (screenshot::globalLayerSettingSet != VK_NULL_HANDLE) {
                vkuDestroyLayerSettingSet(screenshot::globalLayerSettingSet, nullptr);
                screenshot::globalLayerSettingSet = VK_NULL_HANDLE;
            }
        }
    };

    run_cycle();

    // Verify a second ResetLayer cycle still stops the writer thread cleanly (g_screenshot_statics_alive remains true).
    layer_test::ResetLayer<screenshot::Screenshot>();
    run_cycle();
}
