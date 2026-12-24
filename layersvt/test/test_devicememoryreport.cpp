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
#include "device_memory_report.h"
#include "device_memory_report_perfetto.h"
#include "test_devicememoryreport_peer.h"

#include <vulkan/vulkan_core.h>

#include <gtest/gtest.h>
#include <algorithm>
#include <map>
#include <memory>
#include <optional>
#include <thread>
#include <string>
#include <utility>
#include <vector>

static const char* kLayerName = "VK_LAYER_GOOGLE_DeviceMemoryReport";

using Event = perfetto::protos::pbzero::VulkanMemoryEvent;

// The fields of an emitted event that tests check. object_type is only compared for SOURCE_DRIVER
// events, as it is only emitted for them.
struct ExpectedEvent {
    Event::Source source;
    Event::Operation operation;
    uint64_t device_memory;
    uint64_t object_handle;
    uint64_t memory_size;
    VkDeviceSize offset = 0;
    VkObjectType object_type = VK_OBJECT_TYPE_UNKNOWN;
    uint32_t memory_property_flags = 0;
    std::optional<uint64_t> usage_flags;
};

static void ExpectEvents(const std::vector<VulkanMemoryEventData>& actual, const std::vector<ExpectedEvent>& expected) {
    ASSERT_EQ(actual.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        SCOPED_TRACE("event " + std::to_string(i));
        EXPECT_EQ(actual[i].source, expected[i].source);
        EXPECT_EQ(actual[i].operation, expected[i].operation);
        EXPECT_EQ(actual[i].device_memory, expected[i].device_memory);
        EXPECT_EQ(actual[i].object_handle, expected[i].object_handle);
        EXPECT_EQ(actual[i].memory_size, expected[i].memory_size);
        EXPECT_EQ(actual[i].offset, expected[i].offset);
        if (expected[i].source == Event::SOURCE_DRIVER) {
            EXPECT_EQ(actual[i].object_type, expected[i].object_type);
        }
        EXPECT_EQ(actual[i].memory_property_flags, expected[i].memory_property_flags);
        EXPECT_EQ(actual[i].usage_flags, expected[i].usage_flags);
        EXPECT_NE(actual[i].timestamp, 0u);
    }
}

class DeviceMemoryReportTests : public VkTestFramework {
   public:
    ~DeviceMemoryReportTests(){};

    static void SetUpTestSuite() {}
    static void TearDownTestSuite(){};

   protected:
    void SetUp() override {
        VkTestFramework::SetUp();
        DeviceMemoryReport::Get().Reset();
        events_.clear();
        SetVulkanMemoryEventHookForTesting([this](const VulkanMemoryEventData& event) { events_.push_back(event); });
    }

    void TearDown() override {
        SetVulkanMemoryEventHookForTesting({});
        DeviceMemoryReport::Get().Reset();
        VkTestFramework::TearDown();
    }

    // Returns the events emitted since the last call (or since the test started).
    std::vector<VulkanMemoryEventData> TakeEvents() {
        std::vector<VulkanMemoryEventData> events = std::move(events_);
        events_.clear();
        return events;
    }

    std::vector<VulkanMemoryEventData> events_;
};

TEST_F(DeviceMemoryReportTests, InitLayer) {
    TEST_DESCRIPTION("Test Creating a Vulkan Instance with DeviceMemoryReport layer");

    layer_test::VulkanInstanceBuilder inst_builder;
    VkResult err = inst_builder.Init(kLayerName);
    EXPECT_EQ(err, VK_SUCCESS);

    VkInstance instance = inst_builder.GetInstance();
    EXPECT_NE(instance, VK_NULL_HANDLE);

    inst_builder.Reset();
}

TEST_F(DeviceMemoryReportTests, PhysicalDeviceEnumeration) {
    TEST_DESCRIPTION("Test physical device to instance mapping");

    layer_test::VulkanInstanceBuilder inst_builder;
    VkResult err = inst_builder.Init(kLayerName);
    EXPECT_EQ(err, VK_SUCCESS);

    VkInstance instance = inst_builder.GetInstance();
    EXPECT_NE(instance, VK_NULL_HANDLE);

    VkPhysicalDevice phys_dev = reinterpret_cast<VkPhysicalDevice>(0x1234);
    DeviceMemoryReport::Get().SetVkInstance(phys_dev, instance);
    EXPECT_EQ(DeviceMemoryReport::Get().GetVkInstance(phys_dev), instance);

    inst_builder.Reset();
}

TEST_F(DeviceMemoryReportTests, ExtensionProperties) {
    TEST_DESCRIPTION("Test extension enumeration for instance and device");

    layer_test::VulkanInstanceBuilder inst_builder;
    VkResult err = inst_builder.Init(kLayerName);
    EXPECT_EQ(err, VK_SUCCESS);

    VkInstance instance = inst_builder.GetInstance();
    EXPECT_NE(instance, VK_NULL_HANDLE);

    // The layer provides no instance extensions. Debug object names come from
    // VK_LAYER_GOOGLE_DebugMarker, so VK_EXT_debug_utils is not advertised here.
    uint32_t inst_ext_count = 0;
    EXPECT_EQ(vkEnumerateInstanceExtensionProperties(kLayerName, &inst_ext_count, nullptr), VK_SUCCESS);
    EXPECT_EQ(inst_ext_count, 0u);

    VkPhysicalDevice phys_dev = VK_NULL_HANDLE;
    inst_builder.GetPhysicalDevice(&phys_dev);
    if (phys_dev != VK_NULL_HANDLE) {
        // Test device extension properties advertised by the layer
        uint32_t dev_ext_count = 0;
        EXPECT_EQ(vkEnumerateDeviceExtensionProperties(phys_dev, kLayerName, &dev_ext_count, nullptr), VK_SUCCESS);
        EXPECT_EQ(dev_ext_count, 1u);
        std::vector<VkExtensionProperties> dev_exts(dev_ext_count);
        EXPECT_EQ(vkEnumerateDeviceExtensionProperties(phys_dev, kLayerName, &dev_ext_count, dev_exts.data()), VK_SUCCESS);
        bool found_mem_report = false;
        bool found_debug_marker = false;
        for (const auto& ext : dev_exts) {
            if (strcmp(ext.extensionName, VK_EXT_DEVICE_MEMORY_REPORT_EXTENSION_NAME) == 0) {
                found_mem_report = true;
            } else if (strcmp(ext.extensionName, VK_EXT_DEBUG_MARKER_EXTENSION_NAME) == 0) {
                found_debug_marker = true;
            }
        }
        EXPECT_TRUE(found_mem_report);
        EXPECT_FALSE(found_debug_marker);
    }

    inst_builder.Reset();
}

TEST_F(DeviceMemoryReportTests, EmitAllocationEvents) {
    TEST_DESCRIPTION("Test calling OnMemoryReportEvent with object types and allocating/freeing memory");

    InitializeDeviceMemoryReportPerfetto();

    VkDeviceMemoryReportCallbackDataEXT cb_data = {};
    cb_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cb_data.flags = 0;
    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cb_data.memoryObjectId = 0x1000;
    cb_data.size = 1024 * 1024;
    cb_data.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY; // Application memory
    cb_data.objectHandle = 0x5000;

    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    cb_data.size = 512 * 1024;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    // VkDeviceMemoryReportFlagsEXT is reserved and always 0; any objectType other than
    // VK_OBJECT_TYPE_DEVICE_MEMORY identifies driver-internal memory.
    cb_data.flags = 0;
    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cb_data.objectType = VK_OBJECT_TYPE_BUFFER;
    cb_data.size = 2048;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    // Free the driver allocation
    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    // Test direct allocate/free fallbacks
    VkDevice dummy_device = reinterpret_cast<VkDevice>(0x1234);
    VkDeviceMemory dummy_memory = reinterpret_cast<VkDeviceMemory>(0x5678);
    DeviceMemoryReport::Get().OnAllocateMemory(dummy_device, dummy_memory, 4096);
    DeviceMemoryReport::Get().OnFreeMemory(dummy_device, dummy_memory);

    // A FREE reports the size the allocation was created with, not the size in the callback.
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, 0x5000, 0x5000, 1024 * 1024},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, 0x5000, 0x5000, 1024 * 1024},
        {Event::SOURCE_DRIVER, Event::OP_CREATE, 0x1000, 0x5000, 2048, 0, VK_OBJECT_TYPE_BUFFER},
        {Event::SOURCE_DRIVER, Event::OP_DESTROY, 0x1000, 0x5000, 2048, 0, VK_OBJECT_TYPE_BUFFER},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, 0x5678, 0x5678, 4096},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, 0x5678, 0x5678, 4096},
    });
}

TEST_F(DeviceMemoryReportTests, BufferImageBindingAndCallbackSuppression) {
    TEST_DESCRIPTION("Test buffer/image memory binding, IMPORT/UNIMPORT events, and fallback suppression when callback is enabled");

    InitializeDeviceMemoryReportPerfetto();

    // Test buffer and image memory binding
    uint64_t buffer_handle = 0x8000;
    uint64_t image_handle = 0x8001;
    uint64_t memory_handle = 0x9000;
    DeviceMemoryReport::Get().OnCreateBuffer(buffer_handle, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 1024);
    DeviceMemoryReport::Get().OnCreateImage(image_handle, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, image_handle, 2048);
    DeviceMemoryReport::Get().OnBindBufferMemory(buffer_handle, memory_handle, 0);
    DeviceMemoryReport::Get().OnBindImageMemory(image_handle, memory_handle, 1024);

    // Test IMPORT_EXT and UNIMPORT_EXT events
    VkDeviceMemoryReportCallbackDataEXT cb_data = {};
    cb_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cb_data.flags = 0;
    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_IMPORT_EXT;
    cb_data.memoryObjectId = 0x3000;
    cb_data.size = 4096;
    cb_data.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    cb_data.objectHandle = memory_handle;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_UNIMPORT_EXT;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    // Test callback suppression: when callback is registered on VkDevice, fallback allocations should be ignored
    VkDevice test_device = reinterpret_cast<VkDevice>(0xABCD);
    VkDeviceMemory test_memory = reinterpret_cast<VkDeviceMemory>(0xEF01);

    DeviceMemoryReport::Get().SetHasMemoryReportCallback(test_device, true);
    DeviceMemoryReport::Get().OnAllocateMemory(test_device, test_memory, 8192);
    DeviceMemoryReport::Get().OnFreeMemory(test_device, test_memory);

    // Enable fallback by turning off callback flag and verify allocate/free work
    DeviceMemoryReport::Get().SetHasMemoryReportCallback(test_device, false);
    DeviceMemoryReport::Get().OnAllocateMemory(test_device, test_memory, 8192);
    DeviceMemoryReport::Get().OnFreeMemory(test_device, test_memory);

    // Bindings recorded before the allocation was reported are emitted at bind time, and the
    // allocation's free removes them. The suppressed fallback allocation emits nothing.
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_BUFFER, Event::OP_BIND, memory_handle, buffer_handle, 1024, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_IMAGE, Event::OP_BIND, memory_handle, image_handle, 2048, 1024, VK_OBJECT_TYPE_UNKNOWN, 0, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, memory_handle, memory_handle, 4096},
        {Event::SOURCE_BUFFER, Event::OP_DESTROY_BOUND, memory_handle, buffer_handle, 1024, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_IMAGE, Event::OP_DESTROY_BOUND, memory_handle, image_handle, 2048, 1024, VK_OBJECT_TYPE_UNKNOWN, 0, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, memory_handle, memory_handle, 4096},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, 0xEF01, 0xEF01, 8192},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, 0xEF01, 0xEF01, 8192},
    });
}

TEST_F(DeviceMemoryReportTests, UsageTypeBreakdown) {
    TEST_DESCRIPTION("Test that bindings carry each image and buffer's usage flags, for Trace Processor to classify");

    InitializeDeviceMemoryReportPerfetto();

    uint64_t color_img = 0xA001;
    uint64_t depth_img = 0xA002;
    uint64_t sampled_img = 0xA005;
    uint64_t storage_img = 0xA006;
    uint64_t transient_img = 0xA007;

    uint64_t vtx_buf = 0xB001;
    uint64_t idx_buf = 0xB002;
    uint64_t ubo_buf = 0xB003;
    uint64_t staging_buf = 0xB006;
    uint64_t storage_buf = 0xB007;
    uint64_t indirect_buf = 0xB008;

    uint64_t mem_handle = 0xC001;

    // Register images
    DeviceMemoryReport::Get().OnCreateImage(color_img, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
    DeviceMemoryReport::Get().OnCreateImage(depth_img, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT);
    DeviceMemoryReport::Get().OnCreateImage(sampled_img, VK_IMAGE_USAGE_SAMPLED_BIT);
    DeviceMemoryReport::Get().OnCreateImage(storage_img, VK_IMAGE_USAGE_STORAGE_BIT);
    DeviceMemoryReport::Get().OnCreateImage(transient_img, VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT);

    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, color_img, 65536);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, depth_img, 65536);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, sampled_img, 65536);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, storage_img, 65536);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, transient_img, 65536);

    // Register buffers
    DeviceMemoryReport::Get().OnCreateBuffer(vtx_buf, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 4096);
    DeviceMemoryReport::Get().OnCreateBuffer(idx_buf, VK_BUFFER_USAGE_INDEX_BUFFER_BIT, 4096);
    DeviceMemoryReport::Get().OnCreateBuffer(ubo_buf, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, 4096);
    DeviceMemoryReport::Get().OnCreateBuffer(staging_buf, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, 4096);
    DeviceMemoryReport::Get().OnCreateBuffer(storage_buf, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, 4096);
    DeviceMemoryReport::Get().OnCreateBuffer(indirect_buf, VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT, 4096);

    VkDeviceMemoryReportCallbackDataEXT cb_data = {};
    cb_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cb_data.flags = 0;
    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cb_data.memoryObjectId = 0x5000;
    cb_data.size = 2097152;
    cb_data.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    cb_data.objectHandle = mem_handle;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    // Bind images and buffers, each of which carries its usage flags.
    DeviceMemoryReport::Get().OnBindImageMemory(color_img, mem_handle, 0);
    DeviceMemoryReport::Get().OnBindImageMemory(depth_img, mem_handle, 65536);
    DeviceMemoryReport::Get().OnBindImageMemory(sampled_img, mem_handle, 131072);
    DeviceMemoryReport::Get().OnBindImageMemory(storage_img, mem_handle, 196608);
    DeviceMemoryReport::Get().OnBindImageMemory(transient_img, mem_handle, 262144);

    DeviceMemoryReport::Get().OnBindBufferMemory(vtx_buf, mem_handle, 327680);
    DeviceMemoryReport::Get().OnBindBufferMemory(idx_buf, mem_handle, 331776);
    DeviceMemoryReport::Get().OnBindBufferMemory(ubo_buf, mem_handle, 335872);
    DeviceMemoryReport::Get().OnBindBufferMemory(staging_buf, mem_handle, 339968);
    DeviceMemoryReport::Get().OnBindBufferMemory(storage_buf, mem_handle, 344064);
    DeviceMemoryReport::Get().OnBindBufferMemory(indirect_buf, mem_handle, 348160);

    // Free memory
    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    // Clean up objects
    DeviceMemoryReport::Get().OnDestroyObject(color_img, VK_OBJECT_TYPE_IMAGE);
    DeviceMemoryReport::Get().OnDestroyObject(depth_img, VK_OBJECT_TYPE_IMAGE);
    DeviceMemoryReport::Get().OnDestroyObject(sampled_img, VK_OBJECT_TYPE_IMAGE);
    DeviceMemoryReport::Get().OnDestroyObject(storage_img, VK_OBJECT_TYPE_IMAGE);
    DeviceMemoryReport::Get().OnDestroyObject(transient_img, VK_OBJECT_TYPE_IMAGE);

    DeviceMemoryReport::Get().OnDestroyObject(vtx_buf, VK_OBJECT_TYPE_BUFFER);
    DeviceMemoryReport::Get().OnDestroyObject(idx_buf, VK_OBJECT_TYPE_BUFFER);
    DeviceMemoryReport::Get().OnDestroyObject(ubo_buf, VK_OBJECT_TYPE_BUFFER);
    DeviceMemoryReport::Get().OnDestroyObject(staging_buf, VK_OBJECT_TYPE_BUFFER);
    DeviceMemoryReport::Get().OnDestroyObject(storage_buf, VK_OBJECT_TYPE_BUFFER);
    DeviceMemoryReport::Get().OnDestroyObject(indirect_buf, VK_OBJECT_TYPE_BUFFER);

    // Every binding carries its resource's usage_flags, both when bound and when the free removes it.
    // Destroying the already-unbound resources emits nothing more.
    const std::vector<std::pair<uint64_t, uint64_t>> expected_usages = {
        {color_img, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT},
        {depth_img, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT},
        {sampled_img, VK_IMAGE_USAGE_SAMPLED_BIT},
        {storage_img, VK_IMAGE_USAGE_STORAGE_BIT},
        {transient_img, VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT},
        {vtx_buf, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {idx_buf, VK_BUFFER_USAGE_INDEX_BUFFER_BIT},
        {ubo_buf, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT},
        {staging_buf, VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT},
        {storage_buf, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT},
        {indirect_buf, VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT},
    };
    const std::vector<VulkanMemoryEventData> events = TakeEvents();
    ASSERT_EQ(events.size(), 2 + 2 * expected_usages.size());
    EXPECT_EQ(events.front().operation, Event::OP_CREATE);
    EXPECT_EQ(events.back().operation, Event::OP_DESTROY);
    for (size_t i = 0; i < expected_usages.size(); ++i) {
        const VulkanMemoryEventData& bind = events[1 + i];
        const VulkanMemoryEventData& unbind = events[1 + expected_usages.size() + i];
        EXPECT_EQ(bind.operation, Event::OP_BIND);
        EXPECT_EQ(unbind.operation, Event::OP_DESTROY_BOUND);
        EXPECT_EQ(bind.object_handle, expected_usages[i].first);
        EXPECT_EQ(unbind.object_handle, expected_usages[i].first);
        EXPECT_EQ(bind.usage_flags, std::optional<uint64_t>(expected_usages[i].second));
        EXPECT_EQ(unbind.usage_flags, std::optional<uint64_t>(expected_usages[i].second));
        EXPECT_EQ(bind.source, i < 5 ? Event::SOURCE_IMAGE : Event::SOURCE_BUFFER);
    }
}

TEST_F(DeviceMemoryReportTests, MemoryAliasingAndOverlap) {
    TEST_DESCRIPTION("Test memory aliasing where overlapping virtual resources occupy the same physical memory slab");

    InitializeDeviceMemoryReportPerfetto();

    uint64_t mem_handle = 0xD001;
    uint64_t image_a = 0xD101;
    uint64_t image_b = 0xD102;
    uint64_t buffer_c = 0xD103;

    // The usage figures below are what consumers derive from the emitted events; the layer itself
    // only publishes each binding's range.
    // Step 1: Allocate a 10,000-byte continuous physical memory slab (VkDeviceMemory).
    // Initial state: total = 10,000 B, bound = 0 B, unbound_memory = 10,000 B.
    VkDeviceMemoryReportCallbackDataEXT cb_data = {};
    cb_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cb_data.memoryObjectId = 0x6000;
    cb_data.size = 10000;
    cb_data.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    cb_data.objectHandle = mem_handle;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    // Step 2: Bind Resource A (Color Attachment Image) to range [0, 4000) (size = 4000 B).
    // - vulkan.mem.app.usage.color_render_target += 4,000 B
    // - Merged intervals: [0, 4000) -> bound_size = 4,000 B, unbound_memory = 6,000 B
    DeviceMemoryReport::Get().OnCreateImage(image_a, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, image_a, 4000);
    DeviceMemoryReport::Get().OnBindImageMemory(image_a, mem_handle, 0);

    // Step 3: Bind Resource B (Sampled Texture Image) to range [2000, 6000) (size = 4000 B).
    // This overlaps / aliases Resource A on the physical sub-range [2000, 4000).
    // - Each virtual resource adds its full virtual size to its specific category track:
    //   vulkan.mem.app.usage.static_texture += 4,000 B (both A and B report active virtual capacity).
    // - Overlapping intervals [0, 4000) and [2000, 6000) are merged into union [0, 6000).
    // - Physical slab bound_size = 6,000 B (overlapping physical region is NOT double-counted).
    // - Remaining unbound headroom: unbound_memory = 10,000 - 6,000 = 4,000 B.
    DeviceMemoryReport::Get().OnCreateImage(image_b, VK_IMAGE_USAGE_SAMPLED_BIT);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, image_b, 4000);
    DeviceMemoryReport::Get().OnBindImageMemory(image_b, mem_handle, 2000);

    // Step 4: Bind Resource C (Vertex Buffer) to disjoint range [8000, 9500) (size = 1500 B).
    // - vulkan.mem.app.usage.geometry_mesh += 1,500 B
    // - Interval union: [0, 6000) U [8000, 9500) -> bound_size = 6,000 + 1,500 = 7,500 B.
    // - Remaining unbound headroom: unbound_memory = 10,000 - 7,500 = 2,500 B.
    DeviceMemoryReport::Get().OnCreateBuffer(buffer_c, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 1500);
    DeviceMemoryReport::Get().OnBindBufferMemory(buffer_c, mem_handle, 8000);

    // Step 5: Destroy Resource A.
    // - vulkan.mem.app.usage.color_render_target -= 4,000 B
    // - Interval [0, 4000) is removed. Remaining intervals: [2000, 6000) U [8000, 9500).
    // - Recalculated bound_size = 4,000 + 1,500 = 5,500 B.
    // - Updated unbound headroom: unbound_memory = 10,000 - 5,500 = 4,500 B.
    DeviceMemoryReport::Get().OnDestroyObject(image_a, VK_OBJECT_TYPE_IMAGE);

    // Step 6: Free physical memory slab.
    // - All remaining sub-allocations on this slab are removed before the slab itself.
    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    // Step 7: Clean up remaining virtual resource object handles.
    DeviceMemoryReport::Get().OnDestroyObject(image_b, VK_OBJECT_TYPE_IMAGE);
    DeviceMemoryReport::Get().OnDestroyObject(buffer_c, VK_OBJECT_TYPE_BUFFER);

    // Overlapping bindings are each published with their full (clamped) size and offset; consumers
    // compute the slab's bound footprint as the union of the live bindings' ranges.
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, mem_handle, mem_handle, 10000},
        {Event::SOURCE_IMAGE, Event::OP_BIND, mem_handle, image_a, 4000, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT},
        {Event::SOURCE_IMAGE, Event::OP_BIND, mem_handle, image_b, 4000, 2000, VK_OBJECT_TYPE_UNKNOWN, 0, VK_IMAGE_USAGE_SAMPLED_BIT},
        {Event::SOURCE_BUFFER, Event::OP_BIND, mem_handle, buffer_c, 1500, 8000, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_IMAGE, Event::OP_DESTROY_BOUND, mem_handle, image_a, 4000, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT},
        {Event::SOURCE_IMAGE, Event::OP_DESTROY_BOUND, mem_handle, image_b, 4000, 2000, VK_OBJECT_TYPE_UNKNOWN, 0, VK_IMAGE_USAGE_SAMPLED_BIT},
        {Event::SOURCE_BUFFER, Event::OP_DESTROY_BOUND, mem_handle, buffer_c, 1500, 8000, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, mem_handle, mem_handle, 10000},
    });
}

TEST_F(DeviceMemoryReportTests, BindingsAreClampedToTheirAllocation) {
    TEST_DESCRIPTION("Only the part of a binding that lies within its VkDeviceMemory allocation counts as bound");

    InitializeDeviceMemoryReportPerfetto();

    VkDeviceMemoryReportCallbackDataEXT cb_data = {};
    cb_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cb_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cb_data.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    cb_data.memoryObjectId = 0x7000;
    cb_data.objectHandle = 0xE001;
    cb_data.size = 16000;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);

    // [12000, 20000) overhangs the 16,000-byte allocation, so only [12000, 16000) is bound.
    DeviceMemoryReport::Get().OnCreateBuffer(0xE101, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 8000);
    DeviceMemoryReport::Get().OnBindBufferMemory(0xE101, 0xE001, 12000);
    auto first_alloc = DeviceMemoryReportTestPeer::FindAllocation(0xE001);
    ASSERT_TRUE(first_alloc.has_value());
    ASSERT_EQ(first_alloc->sub_allocations.size(), 1u);
    EXPECT_EQ(first_alloc->sub_allocations[0].size, 4000u);

    // [20000, 21000) lies entirely outside the allocation, so nothing more is bound.
    DeviceMemoryReport::Get().OnCreateBuffer(0xE102, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 1000);
    DeviceMemoryReport::Get().OnBindBufferMemory(0xE102, 0xE001, 20000);
    first_alloc = DeviceMemoryReportTestPeer::FindAllocation(0xE001);
    ASSERT_TRUE(first_alloc.has_value());
    EXPECT_EQ(first_alloc->sub_allocations.size(), 1u);

    // A binding recorded before its allocation is reported is clamped once the allocation size is known.
    DeviceMemoryReport::Get().OnCreateBuffer(0xE103, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 4000);
    DeviceMemoryReport::Get().OnBindBufferMemory(0xE103, 0xE002, 8000);
    DeviceMemoryReport::Get().OnCreateBuffer(0xE104, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 1000);
    DeviceMemoryReport::Get().OnBindBufferMemory(0xE104, 0xE002, 12000);
    cb_data.memoryObjectId = 0x7001;
    cb_data.objectHandle = 0xE002;
    cb_data.size = 10000;
    DeviceMemoryReport::MemoryReportCallback(&cb_data, nullptr);
    // 12,000 B from the first allocation plus 10,000 - 2,000 B from the second.
    // 4,000 B from the first allocation plus 2,000 B from the clamped [8000, 10000) binding; [12000, 13000) is dropped.
    auto second_alloc = DeviceMemoryReportTestPeer::FindAllocation(0xE002);
    ASSERT_TRUE(second_alloc.has_value());
    ASSERT_EQ(second_alloc->sub_allocations.size(), 1u);
    EXPECT_EQ(second_alloc->sub_allocations[0].size, 2000u);

    // Bindings against a known allocation are clamped when bound, and one entirely outside it is not
    // published. Bindings recorded before the allocation was known are published unclamped, then
    // corrected after its CREATE: the overhanging ones are removed and the parts that lie within the
    // allocation are bound again.
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, 0xE001, 0xE001, 16000},
        {Event::SOURCE_BUFFER, Event::OP_BIND, 0xE001, 0xE101, 4000, 12000, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_BUFFER, Event::OP_BIND, 0xE002, 0xE103, 4000, 8000, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_BUFFER, Event::OP_BIND, 0xE002, 0xE104, 1000, 12000, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, 0xE002, 0xE002, 10000},
        {Event::SOURCE_BUFFER, Event::OP_DESTROY_BOUND, 0xE002, 0xE103, 4000, 8000, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_BUFFER, Event::OP_DESTROY_BOUND, 0xE002, 0xE104, 1000, 12000, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_BUFFER, Event::OP_BIND, 0xE002, 0xE103, 2000, 8000, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
    });
}

TEST_F(DeviceMemoryReportTests, DriverVsAppUnboundMemoryAttribution) {
    TEST_DESCRIPTION("Test that application unbound memory is not misclassified when object handle matches an existing resource handle");

    InitializeDeviceMemoryReportPerfetto();

    uint64_t shared_handle = 0xF001;

    // Register a virtual image resource with handle shared_handle
    DeviceMemoryReport::Get().OnCreateImage(shared_handle, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, shared_handle, 4096);

    // Case 1: Driver allocation where objectHandle is the virtual resource handle (flags is always 0 per spec)
    VkDeviceMemoryReportCallbackDataEXT driver_callback_data = {};
    driver_callback_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    driver_callback_data.flags = 0;
    driver_callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    driver_callback_data.memoryObjectId = 0x8001;
    driver_callback_data.size = 4096;
    driver_callback_data.objectType = VK_OBJECT_TYPE_IMAGE;
    driver_callback_data.objectHandle = shared_handle;
    DeviceMemoryReport::MemoryReportCallback(&driver_callback_data, nullptr);

    // Clean up driver allocation
    driver_callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&driver_callback_data, nullptr);

    // Case 2: Application allocation where VkDeviceMemory handle happens to have the same integer value as shared_handle
    VkDeviceMemoryReportCallbackDataEXT application_callback_data = {};
    application_callback_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    application_callback_data.flags = 0; // Application allocation (VK_OBJECT_TYPE_DEVICE_MEMORY)
    application_callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    application_callback_data.memoryObjectId = 0x8002;
    application_callback_data.size = 8192;
    application_callback_data.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    application_callback_data.objectHandle = shared_handle;
    DeviceMemoryReport::MemoryReportCallback(&application_callback_data, nullptr);

    // Clean up application allocation and resource
    application_callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&application_callback_data, nullptr);

    DeviceMemoryReport::Get().OnDestroyObject(shared_handle, VK_OBJECT_TYPE_IMAGE);

    // Driver events carry the object type and usage_flags of the resource; the application allocation has
    // no usage_flags even though its handle matches the image.
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DRIVER, Event::OP_CREATE, 0x8001, shared_handle, 4096, 0, VK_OBJECT_TYPE_IMAGE, 0, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT},
        {Event::SOURCE_DRIVER, Event::OP_DESTROY, 0x8001, shared_handle, 4096, 0, VK_OBJECT_TYPE_IMAGE, 0, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, shared_handle, shared_handle, 8192},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, shared_handle, shared_handle, 8192},
    });

    // Case 3: Driver allocation arrives before OnCreateBuffer (tests re-attribution)
    uint64_t buffer_handle = 0xF002;
    VkDeviceMemoryReportCallbackDataEXT buffer_callback_data = {};
    buffer_callback_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    buffer_callback_data.flags = 0;
    buffer_callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    buffer_callback_data.memoryObjectId = 0x8003;
    buffer_callback_data.size = 4096;
    buffer_callback_data.objectType = VK_OBJECT_TYPE_BUFFER;
    buffer_callback_data.objectHandle = buffer_handle;
    DeviceMemoryReport::MemoryReportCallback(&buffer_callback_data, nullptr);

    // Prior to OnCreateBuffer, the driver allocation has no usage_flags yet.

    // When the buffer is created, the allocation is re-attributed with its buffer usage_flags.
    DeviceMemoryReport::Get().OnCreateBuffer(buffer_handle, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 4096);
    auto reattributed_buf_alloc = DeviceMemoryReportTestPeer::FindDriverAllocation(0x8003);
    ASSERT_TRUE(reattributed_buf_alloc.has_value());
    EXPECT_EQ(reattributed_buf_alloc->usage_flags, std::optional<uint64_t>(VK_BUFFER_USAGE_VERTEX_BUFFER_BIT));
    // Re-attribution is published as a DESTROY without usage_flags and a CREATE with the resource's usage_flags.
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DRIVER, Event::OP_CREATE, 0x8003, buffer_handle, 4096, 0, VK_OBJECT_TYPE_BUFFER},
        {Event::SOURCE_DRIVER, Event::OP_DESTROY, 0x8003, buffer_handle, 4096, 0, VK_OBJECT_TYPE_BUFFER},
        {Event::SOURCE_DRIVER, Event::OP_CREATE, 0x8003, buffer_handle, 4096, 0, VK_OBJECT_TYPE_BUFFER, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
    });

    // Clean up
    buffer_callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&buffer_callback_data, nullptr);
    DeviceMemoryReport::Get().OnDestroyObject(buffer_handle, VK_OBJECT_TYPE_BUFFER);

    // Case 4: Driver allocation arrives before OnCreateImage (tests re-attribution)
    uint64_t image_handle = 0xF003;
    VkDeviceMemoryReportCallbackDataEXT image_callback_data = {};
    image_callback_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    image_callback_data.flags = 0;
    image_callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    image_callback_data.memoryObjectId = 0x8004;
    image_callback_data.size = 16384;
    image_callback_data.objectType = VK_OBJECT_TYPE_IMAGE;
    image_callback_data.objectHandle = image_handle;
    DeviceMemoryReport::MemoryReportCallback(&image_callback_data, nullptr);


    DeviceMemoryReport::Get().OnCreateImage(image_handle, VK_IMAGE_USAGE_SAMPLED_BIT);
    auto reattributed_img_alloc = DeviceMemoryReportTestPeer::FindDriverAllocation(0x8004);
    ASSERT_TRUE(reattributed_img_alloc.has_value());
    EXPECT_EQ(reattributed_img_alloc->usage_flags, std::optional<uint64_t>(VK_IMAGE_USAGE_SAMPLED_BIT));

    image_callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&image_callback_data, nullptr);
    DeviceMemoryReport::Get().OnDestroyObject(image_handle, VK_OBJECT_TYPE_IMAGE);

    // Case 5: Duplicate ALLOCATE/IMPORT on an existing active key replaces tracking cleanly without leaking bytes
    VkDeviceMemoryReportCallbackDataEXT dup_cb = {};
    dup_cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    dup_cb.flags = 0;
    dup_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    dup_cb.memoryObjectId = 0x8005;
    dup_cb.size = 4096;
    dup_cb.objectType = VK_OBJECT_TYPE_COMMAND_POOL;
    dup_cb.objectHandle = 0xF004;
    DeviceMemoryReport::MemoryReportCallback(&dup_cb, nullptr);

    TakeEvents();
    dup_cb.size = 2048;
    DeviceMemoryReport::MemoryReportCallback(&dup_cb, nullptr);
    // A second ALLOCATE for a live memoryObjectId retires the first allocation before creating the new one.
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DRIVER, Event::OP_DESTROY, 0x8005, 0xF004, 4096, 0, VK_OBJECT_TYPE_COMMAND_POOL},
        {Event::SOURCE_DRIVER, Event::OP_CREATE, 0x8005, 0xF004, 2048, 0, VK_OBJECT_TYPE_COMMAND_POOL},
    });

    dup_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&dup_cb, nullptr);

    // Case 6: Driver-internal allocation with VK_OBJECT_TYPE_UNKNOWN and objectHandle = 0
    VkDeviceMemoryReportCallbackDataEXT unknown_cb = {};
    unknown_cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    unknown_cb.flags = 0;
    unknown_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    unknown_cb.memoryObjectId = 0x8006;
    unknown_cb.size = 1024;
    unknown_cb.objectType = VK_OBJECT_TYPE_UNKNOWN;
    unknown_cb.objectHandle = 0;
    DeviceMemoryReport::MemoryReportCallback(&unknown_cb, nullptr);
    auto unknown_alloc = DeviceMemoryReportTestPeer::FindDriverAllocation(0x8006);
    ASSERT_TRUE(unknown_alloc.has_value());
    EXPECT_TRUE(unknown_alloc->is_driver);
    EXPECT_EQ(unknown_alloc->object_type, VK_OBJECT_TYPE_UNKNOWN);
    EXPECT_FALSE(unknown_alloc->usage_flags.has_value());

    unknown_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&unknown_cb, nullptr);

    // Case 7: Driver VK_OBJECT_TYPE_IMAGE allocation whose objectHandle collides with an existing VkBuffer
    // before OnCreateImage must not inherit the buffer's usage flags.
    uint64_t cross_type_handle = 0xF005;
    DeviceMemoryReport::Get().OnCreateBuffer(cross_type_handle, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 4096);
    TakeEvents();
    VkDeviceMemoryReportCallbackDataEXT cross_type_cb = {};
    cross_type_cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cross_type_cb.flags = 0;
    cross_type_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cross_type_cb.memoryObjectId = 0x8007;
    cross_type_cb.size = 2048;
    cross_type_cb.objectType = VK_OBJECT_TYPE_IMAGE;
    cross_type_cb.objectHandle = cross_type_handle;
    DeviceMemoryReport::MemoryReportCallback(&cross_type_cb, nullptr);

    cross_type_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&cross_type_cb, nullptr);
    std::vector<VulkanMemoryEventData> cross_type_events = TakeEvents();
    ASSERT_EQ(cross_type_events.size(), 2u);
    EXPECT_FALSE(cross_type_events[0].usage_flags.has_value());
    EXPECT_FALSE(cross_type_events[1].usage_flags.has_value());
    DeviceMemoryReport::Get().OnDestroyObject(cross_type_handle, VK_OBJECT_TYPE_BUFFER);
}

TEST_F(DeviceMemoryReportTests, DriverMemoryObjectIdCollidingWithAppHandle) {
    TEST_DESCRIPTION("Test that a driver memoryObjectId numerically equal to a live VkDeviceMemory handle does not disturb it");

    InitializeDeviceMemoryReportPerfetto();

    // VkDeviceMemory handles and driver memoryObjectIds are independent namespaces.
    const uint64_t colliding_value = 0xF101;
    const uint64_t buffer_handle = 0xF102;

    VkDeviceMemoryReportCallbackDataEXT app_cb = {};
    app_cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    app_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    app_cb.memoryObjectId = 0x9101;
    app_cb.size = 8192;
    app_cb.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    app_cb.objectHandle = colliding_value;
    DeviceMemoryReport::MemoryReportCallback(&app_cb, nullptr);

    DeviceMemoryReport::Get().OnCreateBuffer(buffer_handle, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 4096);
    DeviceMemoryReport::Get().OnBindBufferMemory(buffer_handle, colliding_value, 0);

    // Driver allocation whose memoryObjectId equals the live VkDeviceMemory handle.
    VkDeviceMemoryReportCallbackDataEXT driver_cb = {};
    driver_cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    driver_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    driver_cb.memoryObjectId = colliding_value;
    driver_cb.size = 1024;
    driver_cb.objectType = VK_OBJECT_TYPE_COMMAND_POOL;
    driver_cb.objectHandle = 0xF103;
    DeviceMemoryReport::MemoryReportCallback(&driver_cb, nullptr);

    auto app_alloc = DeviceMemoryReportTestPeer::FindAllocation(colliding_value);
    ASSERT_TRUE(app_alloc.has_value());
    EXPECT_FALSE(app_alloc->is_driver);
    EXPECT_EQ(app_alloc->total_size, 8192u);
    EXPECT_EQ(app_alloc->sub_allocations.size(), 1u);
    auto driver_alloc = DeviceMemoryReportTestPeer::FindDriverAllocation(colliding_value);
    ASSERT_TRUE(driver_alloc.has_value());
    EXPECT_TRUE(driver_alloc->is_driver);
    EXPECT_EQ(driver_alloc->total_size, 1024u);
    EXPECT_FALSE(driver_alloc->usage_flags.has_value());

    // Freeing the driver allocation leaves the application allocation intact.
    driver_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&driver_cb, nullptr);
    EXPECT_TRUE(DeviceMemoryReportTestPeer::FindAllocation(colliding_value).has_value());
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindDriverAllocation(colliding_value).has_value());

    // Freeing the application allocation releases its bindings.
    app_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&app_cb, nullptr);
    DeviceMemoryReport::Get().OnDestroyObject(buffer_handle, VK_OBJECT_TYPE_BUFFER);

    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, colliding_value, colliding_value, 8192},
        {Event::SOURCE_BUFFER, Event::OP_BIND, colliding_value, buffer_handle, 4096, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_DRIVER, Event::OP_CREATE, colliding_value, 0xF103, 1024, 0, VK_OBJECT_TYPE_COMMAND_POOL},
        {Event::SOURCE_DRIVER, Event::OP_DESTROY, colliding_value, 0xF103, 1024, 0, VK_OBJECT_TYPE_COMMAND_POOL},
        {Event::SOURCE_BUFFER, Event::OP_DESTROY_BOUND, colliding_value, buffer_handle, 4096, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, colliding_value, colliding_value, 8192},
    });
}

TEST_F(DeviceMemoryReportTests, BufferAndImageWithCollidingHandlesAreTrackedIndependently) {
    TEST_DESCRIPTION("Test that a VkBuffer and a VkImage sharing a handle value keep independent metadata and bindings");

    InitializeDeviceMemoryReportPerfetto();

    // Non-dispatchable handles are only unique within their own object type.
    const uint64_t shared_handle = 0xF201;
    const uint64_t memory_handle = 0xF202;

    VkDeviceMemoryReportCallbackDataEXT app_cb = {};
    app_cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    app_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    app_cb.memoryObjectId = 0x9201;
    app_cb.size = 16384;
    app_cb.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    app_cb.objectHandle = memory_handle;
    DeviceMemoryReport::MemoryReportCallback(&app_cb, nullptr);

    DeviceMemoryReport::Get().OnCreateBuffer(shared_handle, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 4096);
    DeviceMemoryReport::Get().OnCreateImage(shared_handle, VK_IMAGE_USAGE_SAMPLED_BIT);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, shared_handle, 8192);

    // Recording the image's size must not overwrite the buffer's.
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_BUFFER, shared_handle), 4096u);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, shared_handle), 8192u);
    auto buffer_resource = DeviceMemoryReportTestPeer::FindResource(VK_OBJECT_TYPE_BUFFER, shared_handle);
    auto image_resource = DeviceMemoryReportTestPeer::FindResource(VK_OBJECT_TYPE_IMAGE, shared_handle);
    ASSERT_TRUE(buffer_resource.has_value());
    ASSERT_TRUE(image_resource.has_value());
    EXPECT_FALSE(buffer_resource->is_image);
    EXPECT_TRUE(image_resource->is_image);

    // Binding both into the same block keeps two distinct suballocations.
    DeviceMemoryReport::Get().OnBindBufferMemory(shared_handle, memory_handle, 0);
    DeviceMemoryReport::Get().OnBindImageMemory(shared_handle, memory_handle, 4096);
    auto allocation = DeviceMemoryReportTestPeer::FindAllocation(memory_handle);
    ASSERT_TRUE(allocation.has_value());
    ASSERT_EQ(allocation->sub_allocations.size(), 2u);
    EXPECT_EQ(allocation->sub_allocations[0].object_type, VK_OBJECT_TYPE_BUFFER);
    EXPECT_EQ(allocation->sub_allocations[1].object_type, VK_OBJECT_TYPE_IMAGE);

    // Destroying the buffer unbinds only the buffer.
    DeviceMemoryReport::Get().OnDestroyObject(shared_handle, VK_OBJECT_TYPE_BUFFER);
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindResource(VK_OBJECT_TYPE_BUFFER, shared_handle).has_value());
    EXPECT_TRUE(DeviceMemoryReportTestPeer::FindResource(VK_OBJECT_TYPE_IMAGE, shared_handle).has_value());
    allocation = DeviceMemoryReportTestPeer::FindAllocation(memory_handle);
    ASSERT_TRUE(allocation.has_value());
    ASSERT_EQ(allocation->sub_allocations.size(), 1u);
    EXPECT_EQ(allocation->sub_allocations[0].object_type, VK_OBJECT_TYPE_IMAGE);

    app_cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&app_cb, nullptr);
    DeviceMemoryReport::Get().OnDestroyObject(shared_handle, VK_OBJECT_TYPE_IMAGE);

    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, memory_handle, memory_handle, 16384},
        {Event::SOURCE_BUFFER, Event::OP_BIND, memory_handle, shared_handle, 4096, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_IMAGE, Event::OP_BIND, memory_handle, shared_handle, 8192, 4096, VK_OBJECT_TYPE_UNKNOWN, 0, VK_IMAGE_USAGE_SAMPLED_BIT},
        {Event::SOURCE_BUFFER, Event::OP_DESTROY_BOUND, memory_handle, shared_handle, 4096, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_IMAGE, Event::OP_DESTROY_BOUND, memory_handle, shared_handle, 8192, 4096, VK_OBJECT_TYPE_UNKNOWN, 0, VK_IMAGE_USAGE_SAMPLED_BIT},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, memory_handle, memory_handle, 16384},
    });
}

TEST_F(DeviceMemoryReportTests, MemoryReportSnapshotDump) {
    TEST_DESCRIPTION("Test the replay of live allocations and bindings when a trace session begins");

    InitializeDeviceMemoryReportPerfetto();

    uint64_t memory_handle = 0xE001;
    uint64_t buffer_handle = 0xE101;
    uint64_t image_handle = 0xE102;

    // Allocate physical memory
    VkDeviceMemoryReportCallbackDataEXT callback_data = {};
    callback_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    callback_data.memoryObjectId = 0x7000;
    callback_data.size = 16384;
    callback_data.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    callback_data.objectHandle = memory_handle;
    DeviceMemoryReport::MemoryReportCallback(&callback_data, nullptr);

    // Bind a buffer and an image sub-allocation
    DeviceMemoryReport::Get().OnCreateBuffer(buffer_handle, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, 4096);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_BUFFER, buffer_handle, 4096);
    DeviceMemoryReport::Get().OnBindBufferMemory(buffer_handle, memory_handle, 0);

    DeviceMemoryReport::Get().OnCreateImage(image_handle, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, image_handle, 4096);
    DeviceMemoryReport::Get().OnBindImageMemory(image_handle, memory_handle, 4096);

    auto allocation = DeviceMemoryReportTestPeer::FindAllocation(memory_handle);
    ASSERT_TRUE(allocation.has_value());
    EXPECT_EQ(allocation->total_size, 16384u);
    EXPECT_EQ(allocation->sub_allocations.size(), 2u);

    // A driver allocation is replayed with its resolved usage_flags, and a placeholder allocation whose
    // size is not known yet is not replayed.
    VkDeviceMemoryReportCallbackDataEXT driver_data = callback_data;
    driver_data.memoryObjectId = 0x7001;
    driver_data.size = 512;
    driver_data.objectType = VK_OBJECT_TYPE_IMAGE;
    driver_data.objectHandle = image_handle;
    DeviceMemoryReport::MemoryReportCallback(&driver_data, nullptr);
    DeviceMemoryReport::Get().SetAllocationMemoryProperties(0xE003, 0);
    TakeEvents();

    // Replay the live allocations and bindings, as at the start of a session.
    DeviceMemoryReport::Get().ReplayLiveAllocations(0);
    ClearVulkanMemoryReplayDoneForTesting(0);

    std::vector<VulkanMemoryEventData> replay = TakeEvents();
    ASSERT_EQ(replay.size(), 4u);
    // Allocations are replayed in no particular order, but each one's bindings follow its CREATE.
    const size_t app_create = replay[0].source == Event::SOURCE_DEVICE_MEMORY ? 0 : 1;
    const size_t driver_create = app_create == 0 ? 3 : 0;
    ExpectEvents({replay.begin() + app_create, replay.begin() + app_create + 3}, {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, memory_handle, memory_handle, 16384},
        {Event::SOURCE_BUFFER, Event::OP_BIND, memory_handle, buffer_handle, 4096, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT},
        {Event::SOURCE_IMAGE, Event::OP_BIND, memory_handle, image_handle, 4096, 4096, VK_OBJECT_TYPE_UNKNOWN, 0, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT},
    });
    ExpectEvents({replay[driver_create]}, {
        {Event::SOURCE_DRIVER, Event::OP_CREATE, 0x7001, image_handle, 512, 0, VK_OBJECT_TYPE_IMAGE, 0, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT},
    });
    // The whole replay carries a single timestamp.
    for (const VulkanMemoryEventData& event : replay) {
        EXPECT_EQ(event.timestamp, replay[0].timestamp);
    }

    // Verify that dumping state is non-destructive and preserves allocation invariants
    auto post_dump_allocation = DeviceMemoryReportTestPeer::FindAllocation(memory_handle);
    ASSERT_TRUE(post_dump_allocation.has_value());
    EXPECT_EQ(post_dump_allocation->total_size, 16384u);
    EXPECT_EQ(post_dump_allocation->sub_allocations.size(), 2u);

    // Verify cleanup
    callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&callback_data, nullptr);

    DeviceMemoryReport::Get().OnDestroyObject(buffer_handle, VK_OBJECT_TYPE_BUFFER);
    DeviceMemoryReport::Get().OnDestroyObject(image_handle, VK_OBJECT_TYPE_IMAGE);

    // Verify post-destruction state
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAllocation(memory_handle).has_value());
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindResource(VK_OBJECT_TYPE_BUFFER, buffer_handle).has_value());
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindResource(VK_OBJECT_TYPE_IMAGE, image_handle).has_value());
}

namespace {

// One VulkanMemoryEvent packet decoded from a trace, with its annotations resolved through the
// sequence's interned strings.
struct DecodedEvent {
    uint32_t sequence_flags = 0;
    uint64_t packet_timestamp = 0;
    uint32_t clock_id = 0;
    std::vector<std::pair<uint64_t, std::string>> new_interned_strings;
    int32_t source = 0;
    int32_t operation = 0;
    int64_t timestamp = 0;
    uint32_t pid = 0;
    uint64_t device_memory = 0;
    uint64_t object_handle = 0;
    uint64_t memory_size = 0;
    bool has_offset = false;
    uint64_t offset = 0;
    bool has_tid = false;
    uint32_t tid = 0;
    bool has_memory_property_flags = false;
    uint32_t memory_property_flags = 0;
    bool has_usage_flags = false;
    uint64_t usage_flags = 0;
    std::map<std::string, int64_t> int_annotations;
    std::map<std::string, std::string> string_annotations;
};

// Runs a vulkan.memory_tracker session on the in-process tracing backend.
class VulkanMemoryTrackerSession {
   public:
    VulkanMemoryTrackerSession(bool track_device_memory_usage, bool track_driver_memory_usage) {
        InitializeDeviceMemoryReportPerfetto();
        perfetto::TracingInitArgs args;
        args.backends = perfetto::kInProcessBackend;
        perfetto::Tracing::Initialize(args);

        perfetto::TraceConfig config;
        config.add_buffers()->set_size_kb(1024);
        auto* data_source = config.add_data_sources()->mutable_config();
        data_source->set_name(kVulkanMemoryTrackerDataSourceName);
        perfetto::protos::gen::VulkanMemoryConfig memory_config;
        memory_config.set_track_device_memory_usage(track_device_memory_usage);
        memory_config.set_track_driver_memory_usage(track_driver_memory_usage);
        data_source->set_vulkan_memory_config_raw(memory_config.SerializeAsString());

        session_ = perfetto::Tracing::NewTrace(perfetto::kInProcessBackend);
        session_->Setup(config);
        session_->StartBlocking();
    }

    // Stops the session and returns its events, in trace order.
    std::vector<DecodedEvent> Stop() {
        session_->FlushBlocking();
        session_->StopBlocking();
        std::vector<char> trace_data = session_->ReadTraceBlocking();

        std::vector<DecodedEvent> events;
        std::map<uint64_t, std::string> interned;
        perfetto::protos::pbzero::Trace_Decoder trace(reinterpret_cast<const uint8_t*>(trace_data.data()), trace_data.size());
        for (auto it = trace.packet(); it; ++it) {
            perfetto::protos::pbzero::TracePacket_Decoder packet(*it);
            if (!packet.has_vulkan_memory_event()) continue;
            DecodedEvent decoded;
            decoded.sequence_flags = packet.sequence_flags();
            decoded.packet_timestamp = packet.timestamp();
            decoded.clock_id = packet.timestamp_clock_id();
            if (decoded.sequence_flags &
                static_cast<uint32_t>(perfetto::protos::pbzero::TracePacket::SEQ_INCREMENTAL_STATE_CLEARED)) {
                interned.clear();
            }
            if (packet.has_interned_data()) {
                perfetto::protos::pbzero::InternedData_Decoder interned_data(packet.interned_data());
                for (auto key = interned_data.vulkan_memory_keys(); key; ++key) {
                    perfetto::protos::pbzero::InternedString_Decoder interned_string(*key);
                    std::string str(reinterpret_cast<const char*>(interned_string.str().data), interned_string.str().size);
                    decoded.new_interned_strings.emplace_back(interned_string.iid(), str);
                    interned[interned_string.iid()] = str;
                }
            }
            Event::Decoder event(packet.vulkan_memory_event());
            decoded.source = event.source();
            decoded.operation = event.operation();
            decoded.timestamp = event.timestamp();
            decoded.pid = event.pid();
            decoded.device_memory = event.device_memory();
            decoded.object_handle = event.object_handle();
            decoded.memory_size = event.memory_size();
            decoded.has_offset = event.has_offset();
            decoded.offset = event.offset();
            decoded.has_tid = event.has_tid();
            decoded.tid = event.tid();
            decoded.has_memory_property_flags = event.has_memory_property_flags();
            decoded.memory_property_flags = event.memory_property_flags();
            decoded.has_usage_flags = event.has_usage_flags();
            decoded.usage_flags = event.usage_flags();
            for (auto annotation_it = event.annotations(); annotation_it; ++annotation_it) {
                perfetto::protos::pbzero::VulkanMemoryEventAnnotation_Decoder annotation(*annotation_it);
                const std::string key = interned.count(annotation.key_iid()) ? interned[annotation.key_iid()] : "<missing>";
                if (annotation.has_string_iid()) {
                    decoded.string_annotations[key] =
                        interned.count(annotation.string_iid()) ? interned[annotation.string_iid()] : "<missing>";
                } else {
                    decoded.int_annotations[key] = annotation.int_value();
                }
            }
            events.push_back(std::move(decoded));
        }
        return events;
    }

   private:
    std::unique_ptr<perfetto::TracingSession> session_;
};

void AllocateAppMemory(uint64_t memory_handle, VkDeviceSize size) {
    VkDeviceMemoryReportCallbackDataEXT cb = {};
    cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cb.memoryObjectId = memory_handle + 1;
    cb.size = size;
    cb.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    cb.objectHandle = memory_handle;
    DeviceMemoryReport::MemoryReportCallback(&cb, nullptr);
}

void AllocateDriverMemory(uint64_t memory_object_id, VkDeviceSize size) {
    VkDeviceMemoryReportCallbackDataEXT cb = {};
    cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cb.memoryObjectId = memory_object_id;
    cb.size = size;
    cb.objectType = VK_OBJECT_TYPE_PIPELINE_CACHE;
    cb.objectHandle = 0xCAFE;
    DeviceMemoryReport::MemoryReportCallback(&cb, nullptr);
}

}  // namespace

TEST_F(DeviceMemoryReportTests, VulkanMemoryTrackerDataSourceEncoding) {
    TEST_DESCRIPTION("Test the VulkanMemoryEvent packets written to a vulkan.memory_tracker session");

    // Live before the session starts, so replayed at its start.
    AllocateAppMemory(0xB001, 65536);
    DeviceMemoryReport::Get().SetAllocationMemoryProperties(0xB001, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    DeviceMemoryReport::Get().OnCreateBuffer(0xB101, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 4096);
    DeviceMemoryReport::Get().OnBindBufferMemory(0xB101, 0xB001, 8192);

    VulkanMemoryTrackerSession session(/*track_device_memory_usage=*/true, /*track_driver_memory_usage=*/true);
    AllocateDriverMemory(0xB201, 1024);
    DeviceMemoryReport::Get().OnDestroyObject(0xB101, VK_OBJECT_TYPE_BUFFER);
    const std::vector<DecodedEvent> events = session.Stop();

    ASSERT_EQ(events.size(), 4u);
#if defined(__APPLE__) || defined(_WIN32)
    constexpr perfetto::protos::pbzero::BuiltinClock kExpectedTraceClock = perfetto::protos::pbzero::BUILTIN_CLOCK_MONOTONIC;
#else
    constexpr perfetto::protos::pbzero::BuiltinClock kExpectedTraceClock = perfetto::protos::pbzero::BUILTIN_CLOCK_BOOTTIME;
#endif
    const uint32_t pid = static_cast<uint32_t>(perfetto::base::GetProcessId());
    for (const DecodedEvent& event : events) {
        EXPECT_EQ(event.pid, pid);
        EXPECT_EQ(static_cast<uint64_t>(event.timestamp), event.packet_timestamp);
        EXPECT_NE(event.timestamp, 0);
        EXPECT_EQ(event.clock_id, static_cast<uint32_t>(kExpectedTraceClock));
        EXPECT_TRUE(event.string_annotations.empty());
        EXPECT_TRUE(event.has_tid);
        EXPECT_NE(event.tid, 0u);
    }

    // The replay (queued on the tracing thread) shares one timestamp.
    EXPECT_EQ(events[0].source, Event::SOURCE_DEVICE_MEMORY);
    EXPECT_EQ(events[0].operation, Event::OP_CREATE);
    EXPECT_EQ(events[0].device_memory, 0xB001u);
    EXPECT_EQ(events[0].object_handle, 0xB001u);
    EXPECT_EQ(events[0].memory_size, 65536u);
    EXPECT_TRUE(events[0].has_memory_property_flags);
    EXPECT_EQ(events[0].memory_property_flags, static_cast<uint32_t>(VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT));
    EXPECT_FALSE(events[0].has_offset);
    EXPECT_FALSE(events[0].has_usage_flags);
    EXPECT_TRUE(events[0].int_annotations.empty());
    EXPECT_EQ(events[1].source, Event::SOURCE_BUFFER);
    EXPECT_EQ(events[1].operation, Event::OP_BIND);
    EXPECT_EQ(events[1].device_memory, 0xB001u);
    EXPECT_EQ(events[1].object_handle, 0xB101u);
    EXPECT_EQ(events[1].memory_size, 4096u);
    EXPECT_TRUE(events[1].has_offset);
    EXPECT_EQ(events[1].offset, 8192u);
    EXPECT_TRUE(events[1].has_usage_flags);
    EXPECT_EQ(events[1].usage_flags, static_cast<uint64_t>(VK_BUFFER_USAGE_VERTEX_BUFFER_BIT));
    EXPECT_TRUE(events[1].int_annotations.empty());
    EXPECT_EQ(events[1].timestamp, events[0].timestamp);

    // Live events, caused by this thread.
    const uint32_t tid = static_cast<uint32_t>(perfetto::base::GetThreadId());
    EXPECT_EQ(events[2].source, Event::SOURCE_DRIVER);
    EXPECT_EQ(events[2].operation, Event::OP_CREATE);
    EXPECT_EQ(events[2].device_memory, 0xB201u);
    EXPECT_EQ(events[2].object_handle, 0xCAFEu);
    EXPECT_EQ(events[2].memory_size, 1024u);
    EXPECT_EQ(events[2].tid, tid);
    EXPECT_EQ(events[2].int_annotations.at("object_type"), VK_OBJECT_TYPE_PIPELINE_CACHE);
    EXPECT_EQ(events[2].int_annotations.size(), 1u);
    EXPECT_FALSE(events[2].has_offset);
    EXPECT_FALSE(events[2].has_usage_flags);
    EXPECT_GE(events[2].timestamp, events[1].timestamp);
    EXPECT_EQ(events[3].source, Event::SOURCE_BUFFER);
    EXPECT_EQ(events[3].operation, Event::OP_DESTROY_BOUND);
    EXPECT_EQ(events[3].object_handle, 0xB101u);
    EXPECT_TRUE(events[3].has_offset);
    EXPECT_EQ(events[3].offset, 8192u);
    EXPECT_TRUE(events[3].has_usage_flags);
    EXPECT_EQ(events[3].usage_flags, static_cast<uint64_t>(VK_BUFFER_USAGE_VERTEX_BUFFER_BIT));
    EXPECT_EQ(events[3].tid, tid);
    EXPECT_TRUE(events[3].int_annotations.empty());

    constexpr uint32_t kCleared = perfetto::protos::pbzero::TracePacket::SEQ_INCREMENTAL_STATE_CLEARED;
    constexpr uint32_t kNeeds = perfetto::protos::pbzero::TracePacket::SEQ_NEEDS_INCREMENTAL_STATE;
    // All events are written on the emitter thread's sequence: its first packet resets the
    // incremental state, and the first driver event interns a single key ("object_type").
    EXPECT_EQ(events[0].sequence_flags, kCleared);
    EXPECT_EQ(events[1].sequence_flags, kNeeds);
    EXPECT_EQ(events[2].sequence_flags, kNeeds);
    EXPECT_EQ(events[3].sequence_flags, kNeeds);
    EXPECT_TRUE(events[0].new_interned_strings.empty());
    EXPECT_TRUE(events[1].new_interned_strings.empty());
    const std::vector<std::pair<uint64_t, std::string>> driver_strings = {{1, "object_type"}};
    EXPECT_EQ(events[2].new_interned_strings, driver_strings);
    EXPECT_TRUE(events[3].new_interned_strings.empty());
}

TEST_F(DeviceMemoryReportTests, VulkanMemoryTrackerDataSourceConfig) {
    TEST_DESCRIPTION("Test that VulkanMemoryConfig selects the application and driver events");

    {
        VulkanMemoryTrackerSession session(/*track_device_memory_usage=*/true, /*track_driver_memory_usage=*/false);
        AllocateAppMemory(0xB301, 4096);
        AllocateDriverMemory(0xB302, 1024);
        const std::vector<DecodedEvent> events = session.Stop();
        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].source, Event::SOURCE_DEVICE_MEMORY);
    }
    DeviceMemoryReport::Get().Reset();
    {
        VulkanMemoryTrackerSession session(/*track_device_memory_usage=*/false, /*track_driver_memory_usage=*/true);
        AllocateAppMemory(0xB401, 4096);
        AllocateDriverMemory(0xB402, 1024);
        const std::vector<DecodedEvent> events = session.Stop();
        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].source, Event::SOURCE_DRIVER);
    }
}

TEST_F(DeviceMemoryReportTests, VulkanMemoryTrackerLiveEventsWaitForReplay) {
    TEST_DESCRIPTION("Test that live events are held back from a session until its start replay was emitted");

    VulkanMemoryTrackerSession session(/*track_device_memory_usage=*/true, /*track_driver_memory_usage=*/true);
    AllocateAppMemory(0xB501, 4096);

    // Simulate an event that races with the start of the session: the instance has started, but its
    // replay has not been emitted yet. The session's instance index is not known here, so treat every
    // instance as started but not replayed.
    constexpr uint32_t kMaxInstances = 8;
    for (uint32_t i = 0; i < kMaxInstances; ++i) ClearVulkanMemoryReplayDoneForTesting(i);
    AllocateAppMemory(0xB502, 8192);
    // The replay then includes that allocation, and live events flow again after it.
    for (uint32_t i = 0; i < kMaxInstances; ++i) DeviceMemoryReport::Get().ReplayLiveAllocations(i);
    AllocateAppMemory(0xB503, 16384);

    const std::vector<DecodedEvent> events = session.Stop();
    std::vector<std::pair<uint64_t, uint64_t>> creates;
    for (const DecodedEvent& event : events) {
        ASSERT_EQ(event.operation, Event::OP_CREATE);
        creates.emplace_back(event.device_memory, event.memory_size);
    }
    // 0xB501 live, then the replay of 0xB501 and 0xB502 (in either order), then 0xB503 live. 0xB502 is
    // only written once.
    ASSERT_EQ(creates.size(), 4u);
    EXPECT_EQ(creates[0], std::make_pair(uint64_t{0xB501}, uint64_t{4096}));
    std::vector<std::pair<uint64_t, uint64_t>> replayed = {creates[1], creates[2]};
    std::sort(replayed.begin(), replayed.end());
    const std::vector<std::pair<uint64_t, uint64_t>> expected_replay = {{0xB501, 4096}, {0xB502, 8192}};
    EXPECT_EQ(replayed, expected_replay);
    EXPECT_EQ(creates[3], std::make_pair(uint64_t{0xB503}, uint64_t{16384}));
}

TEST_F(DeviceMemoryReportTests, VulkanMemoryTrackerReplayLargerThanSharedMemory) {
    TEST_DESCRIPTION("Test that a start replay too large for the shared memory buffer is written in full");

    // Enough live allocations that the replay fills the shared memory buffer before the service reads
    // it. Memory object IDs are the handle + 1, so the handles are spaced 2 apart.
    constexpr size_t kAllocations = 10000;
    for (size_t i = 0; i < kAllocations; ++i) AllocateAppMemory(0x100000 + 2 * i, 4096);

    VulkanMemoryTrackerSession session(/*track_device_memory_usage=*/true, /*track_driver_memory_usage=*/true);
    const std::vector<DecodedEvent> events = session.Stop();

    // Every allocation is written exactly once.
    std::vector<uint64_t> replayed;
    for (const DecodedEvent& event : events) {
        ASSERT_EQ(event.operation, Event::OP_CREATE);
        replayed.push_back(event.device_memory);
    }
    std::sort(replayed.begin(), replayed.end());
    std::vector<uint64_t> expected;
    for (size_t i = 0; i < kAllocations; ++i) expected.push_back(0x100000 + 2 * i);
    EXPECT_EQ(replayed, expected);
}

TEST_F(DeviceMemoryReportTests, VulkanMemoryTrackerEventsStayWithTheirSession) {
    TEST_DESCRIPTION("Test that events queued for a session are written to it, not to a later session in the same slot");

    std::vector<DecodedEvent> first_events;
    {
        VulkanMemoryTrackerSession session(/*track_device_memory_usage=*/true, /*track_driver_memory_usage=*/true);
        AllocateAppMemory(0xB701, 4096);
        first_events = session.Stop();
    }
    std::vector<DecodedEvent> second_events;
    {
        // Reuses the first session's instance slot, and replays 0xB701 at its start.
        VulkanMemoryTrackerSession session(/*track_device_memory_usage=*/true, /*track_driver_memory_usage=*/true);
        second_events = session.Stop();
    }

    ASSERT_EQ(first_events.size(), 1u);
    EXPECT_EQ(first_events[0].operation, Event::OP_CREATE);
    EXPECT_EQ(first_events[0].device_memory, 0xB701u);
    ASSERT_EQ(second_events.size(), 1u);
    EXPECT_EQ(second_events[0].operation, Event::OP_CREATE);
    EXPECT_EQ(second_events[0].device_memory, 0xB701u);
    EXPECT_GT(second_events[0].timestamp, first_events[0].timestamp);
}

TEST_F(DeviceMemoryReportTests, PlaceholderBindingsAreReplayed) {
    TEST_DESCRIPTION("Test that bindings on a size-0 placeholder allocation are replayed at session start");

    const uint64_t memory_handle = 0xD001;
    const uint64_t buffer_handle = 0xD101;
    DeviceMemoryReport::Get().OnCreateBuffer(buffer_handle, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 8192);
    DeviceMemoryReport::Get().OnBindBufferMemory(buffer_handle, memory_handle, 0);
    TakeEvents();

    DeviceMemoryReport::Get().ReplayLiveAllocations(0);
    ClearVulkanMemoryReplayDoneForTesting(0);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_BUFFER, Event::OP_BIND, memory_handle, buffer_handle, 8192, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
    });
}

TEST_F(DeviceMemoryReportTests, WrappedDeviceMemoryHandles) {
    TEST_DESCRIPTION(
        "Test that application allocations reported by VK_EXT_device_memory_report are keyed by the handle this layer "
        "sees when a layer below wraps VkDeviceMemory handles, live and in the session-start replay");

    VkDevice device = reinterpret_cast<VkDevice>(0xA501);
    DeviceMemoryReport::Get().SetHasMemoryReportCallback(device, true);
    // The driver's handle, as reported in the callback, and the wrapped handle vkAllocateMemory
    // returns to this layer (and that the application binds with).
    const uint64_t driver_handle = 0xb4000073c8e00000;
    const uint64_t wrapped_handle = 0x400000000040;
    const uint64_t memory_object_id = 0xA601;
    const uint64_t buffer_handle = 0xA701;

    VkDeviceMemoryReportCallbackDataEXT cb = {};
    cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cb.memoryObjectId = memory_object_id;
    cb.size = 65536;
    cb.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    cb.objectHandle = driver_handle;
    {
        // As in vkAllocateMemory: the driver reports the allocation from within the call.
        DeviceMemoryReport::ScopedAllocateMemoryCall allocate_call;
        DeviceMemoryReport::MemoryReportCallback(&cb, nullptr);
        DeviceMemoryReport::Get().OnAllocateMemory(device, reinterpret_cast<VkDeviceMemory>(wrapped_handle), 65536, 2);
    }
    DeviceMemoryReport::Get().OnCreateBuffer(buffer_handle, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 8192);
    DeviceMemoryReport::Get().OnBindBufferMemory(buffer_handle, wrapped_handle, 4096);

    // One allocation, under the wrapped handle, holding the binding; nothing under the driver's handle.
    auto allocation = DeviceMemoryReportTestPeer::FindAllocation(wrapped_handle);
    ASSERT_TRUE(allocation.has_value());
    EXPECT_EQ(allocation->total_size, 65536u);
    EXPECT_EQ(allocation->sub_allocations.size(), 1u);
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAllocation(driver_handle).has_value());
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, wrapped_handle, wrapped_handle, 65536},
        {Event::SOURCE_BUFFER, Event::OP_BIND, wrapped_handle, buffer_handle, 8192, 4096, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
    });

    // The replay at session start publishes the allocation and its binding.
    DeviceMemoryReport::Get().ReplayLiveAllocations(0);
    ClearVulkanMemoryReplayDoneForTesting(0);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, wrapped_handle, wrapped_handle, 65536},
        {Event::SOURCE_BUFFER, Event::OP_BIND, wrapped_handle, buffer_handle, 8192, 4096, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
    });

    // The FREE callback reports the driver's handle (possibly on another thread), which resolves
    // to the same allocation, which is removed with its binding.
    cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&cb, nullptr);
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAllocation(wrapped_handle).has_value());
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_BUFFER, Event::OP_DESTROY_BOUND, wrapped_handle, buffer_handle, 8192, 4096, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, wrapped_handle, wrapped_handle, 65536},
    });
    // A callback the layer cannot attribute to a vkAllocateMemory call (another thread, or no call in
    // progress) is still keyed by the reported handle, as before; a binding made with the wrapped
    // handle then goes to a placeholder whose size is unknown. Its BIND is replayed all the same.
    cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cb.memoryObjectId = memory_object_id + 1;
    DeviceMemoryReport::MemoryReportCallback(&cb, nullptr);
    DeviceMemoryReport::Get().OnAllocateMemory(device, reinterpret_cast<VkDeviceMemory>(wrapped_handle), 65536, 2);
    DeviceMemoryReport::Get().OnBindBufferMemory(buffer_handle, wrapped_handle, 0);
    EXPECT_TRUE(DeviceMemoryReportTestPeer::FindAllocation(driver_handle).has_value());
    TakeEvents();
    DeviceMemoryReport::Get().ReplayLiveAllocations(0);
    ClearVulkanMemoryReplayDoneForTesting(0);
    std::vector<VulkanMemoryEventData> replay = TakeEvents();
    ASSERT_EQ(replay.size(), 2u);
    const size_t bind_index = replay[0].operation == Event::OP_BIND ? 0 : 1;
    ExpectEvents({replay[bind_index]}, {
        {Event::SOURCE_BUFFER, Event::OP_BIND, wrapped_handle, buffer_handle, 8192, 0, VK_OBJECT_TYPE_UNKNOWN, 0, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT},
    });
    ExpectEvents({replay[1 - bind_index]}, {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, driver_handle, driver_handle, 65536},
    });
}

TEST_F(DeviceMemoryReportTests, AllocateMemoryCallDropsUnconsumedReport) {
    TEST_DESCRIPTION("Test that a report held back during a failed vkAllocateMemory is dropped");

    VkDeviceMemoryReportCallbackDataEXT cb = {};
    cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cb.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    cb.memoryObjectId = 0xA801;
    cb.size = 4096;
    cb.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    cb.objectHandle = 0xA901;
    {
        DeviceMemoryReport::ScopedAllocateMemoryCall allocate_call;
        DeviceMemoryReport::MemoryReportCallback(&cb, nullptr);
        // vkAllocateMemory failed, so OnAllocateMemory is not called.
    }
    EXPECT_TRUE(TakeEvents().empty());
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAllocation(0xA901).has_value());

    // Outside a vkAllocateMemory call, reports are applied directly.
    DeviceMemoryReport::MemoryReportCallback(&cb, nullptr);
    EXPECT_EQ(TakeEvents().size(), 1u);
}

namespace {

VkDeviceMemoryReportCallbackDataEXT MemoryReportData(VkDeviceMemoryReportEventTypeEXT type, uint64_t memory_object_id,
                                                     VkDeviceSize size, uint64_t object_handle) {
    VkDeviceMemoryReportCallbackDataEXT cb = {};
    cb.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    cb.type = type;
    cb.memoryObjectId = memory_object_id;
    cb.size = size;
    cb.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
    cb.objectHandle = object_handle;
    return cb;
}

// Returns a device with a VK_EXT_device_memory_report callback whose memory type i has flags[i].
VkDevice DeviceWithMemoryTypes(uint64_t device_handle, const std::vector<VkMemoryPropertyFlags>& flags) {
    VkDevice device = reinterpret_cast<VkDevice>(device_handle);
    DeviceMemoryReport::Get().SetHasMemoryReportCallback(device, true);
    VkPhysicalDeviceMemoryProperties properties = {};
    properties.memoryTypeCount = static_cast<uint32_t>(flags.size());
    for (size_t i = 0; i < flags.size(); ++i) properties.memoryTypes[i].propertyFlags = flags[i];
    DeviceMemoryReport::Get().SetDeviceMemoryProperties(device, properties);
    return device;
}

// As in vkAllocateMemory: reports are delivered from within the call, which returns @p returned_handle.
void AllocateWithinCall(VkDevice device, const std::vector<VkDeviceMemoryReportCallbackDataEXT>& reports,
                        uint64_t returned_handle, VkDeviceSize size, uint32_t memory_type_index) {
    DeviceMemoryReport::ScopedAllocateMemoryCall allocate_call;
    for (const auto& report : reports) DeviceMemoryReport::MemoryReportCallback(&report, nullptr);
    DeviceMemoryReport::Get().OnAllocateMemory(device, reinterpret_cast<VkDeviceMemory>(returned_handle), size,
                                               memory_type_index);
}

}  // namespace

TEST_F(DeviceMemoryReportTests, NestedAllocateMemoryCallsKeepTheirOwnReports) {
    TEST_DESCRIPTION("Test that a nested vkAllocateMemory scope holds back its own report and restores the outer scope");

    VkDevice device = DeviceWithMemoryTypes(0xC501, {0});
    const VkDeviceMemoryReportCallbackDataEXT outer_report =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xC601, 4096, 0xC701);
    const VkDeviceMemoryReportCallbackDataEXT inner_report =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xC602, 8192, 0xC702);
    const uint64_t outer_handle = 0xC801;
    const uint64_t inner_handle = 0xC802;
    {
        DeviceMemoryReport::ScopedAllocateMemoryCall outer_call;
        DeviceMemoryReport::MemoryReportCallback(&outer_report, nullptr);
        AllocateWithinCall(device, {inner_report}, inner_handle, 8192, 0);
        // The outer report was held back by the outer scope, not taken by the inner one.
        EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAllocation(outer_handle).has_value());
        DeviceMemoryReport::Get().OnAllocateMemory(device, reinterpret_cast<VkDeviceMemory>(outer_handle), 4096, 0);
    }
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, inner_handle, inner_handle, 8192},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, outer_handle, outer_handle, 4096},
    });

    // Once both scopes have ended, reports are applied directly.
    const VkDeviceMemoryReportCallbackDataEXT direct_report =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xC603, 1024, 0xC703);
    DeviceMemoryReport::MemoryReportCallback(&direct_report, nullptr);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, 0xC703, 0xC703, 1024},
    });
}

TEST_F(DeviceMemoryReportTests, WrappedImportsSharingMemoryObjectId) {
    TEST_DESCRIPTION(
        "Test that wrapped imports of the same external memory, which share a memoryObjectId, are each resolved by "
        "their own UNIMPORT");

    VkDevice device = DeviceWithMemoryTypes(0xD501, {0});
    // Two imports of one AHardwareBuffer: one memoryObjectId, two driver VkDeviceMemory handles,
    // each wrapped by a layer below.
    const uint64_t memory_object_id = 0xD601;
    VkDeviceMemoryReportCallbackDataEXT first =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_IMPORT_EXT, memory_object_id, 65536, 0xD701);
    VkDeviceMemoryReportCallbackDataEXT second =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_IMPORT_EXT, memory_object_id, 65536, 0xD702);
    const uint64_t first_handle = 0xD801;
    const uint64_t second_handle = 0xD802;
    AllocateWithinCall(device, {first}, first_handle, 65536, 0);
    AllocateWithinCall(device, {second}, second_handle, 65536, 0);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, first_handle, first_handle, 65536},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, second_handle, second_handle, 65536},
    });

    // Unimporting the first leaves the second live.
    first.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_UNIMPORT_EXT;
    DeviceMemoryReport::MemoryReportCallback(&first, nullptr);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, first_handle, first_handle, 65536},
    });
    EXPECT_TRUE(DeviceMemoryReportTestPeer::FindAllocation(second_handle).has_value());

    second.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_UNIMPORT_EXT;
    DeviceMemoryReport::MemoryReportCallback(&second, nullptr);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, second_handle, second_handle, 65536},
    });
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAppHandleForReportedHandle(0xD701).has_value());
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAppHandleForReportedHandle(0xD702).has_value());
}

TEST_F(DeviceMemoryReportTests, UnwrappedImportsSharingMemoryObjectId) {
    TEST_DESCRIPTION("Test that unwrapped imports sharing a memoryObjectId stay keyed by their own handles");

    VkDevice device = DeviceWithMemoryTypes(0xD511, {0});
    const uint64_t memory_object_id = 0xD611;
    VkDeviceMemoryReportCallbackDataEXT first =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_IMPORT_EXT, memory_object_id, 4096, 0xD711);
    VkDeviceMemoryReportCallbackDataEXT second =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_IMPORT_EXT, memory_object_id, 4096, 0xD712);
    AllocateWithinCall(device, {first}, 0xD711, 4096, 0);
    AllocateWithinCall(device, {second}, 0xD712, 4096, 0);
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAppHandleForReportedHandle(0xD711).has_value());
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAppHandleForReportedHandle(0xD712).has_value());
    TakeEvents();

    first.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_UNIMPORT_EXT;
    DeviceMemoryReport::MemoryReportCallback(&first, nullptr);
    second.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_UNIMPORT_EXT;
    DeviceMemoryReport::MemoryReportCallback(&second, nullptr);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, 0xD711, 0xD711, 4096},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, 0xD712, 0xD712, 4096},
    });
}

TEST_F(DeviceMemoryReportTests, StaleWrappedAllocationIsRetired) {
    TEST_DESCRIPTION(
        "Test that a wrapped handle returned again without a FREE retires the old allocation and its reported-handle "
        "mapping, and the new CREATE carries the new memory type's property flags");

    VkDevice device = DeviceWithMemoryTypes(0xE501, {VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT});
    const uint64_t wrapped_handle = 0xE801;
    VkDeviceMemoryReportCallbackDataEXT old_report =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xE601, 4096, 0xE701);
    VkDeviceMemoryReportCallbackDataEXT new_report =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xE602, 65536, 0xE702);
    AllocateWithinCall(device, {old_report}, wrapped_handle, 4096, 0);
    // No FREE arrives for the old allocation before the wrapped handle is returned again.
    AllocateWithinCall(device, {new_report}, wrapped_handle, 65536, 1);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, wrapped_handle, wrapped_handle, 4096, 0, VK_OBJECT_TYPE_UNKNOWN,
         VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, wrapped_handle, wrapped_handle, 4096},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, wrapped_handle, wrapped_handle, 65536, 0, VK_OBJECT_TYPE_UNKNOWN,
         VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT},
    });
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAppHandleForReportedHandle(0xE701).has_value());
    EXPECT_EQ(DeviceMemoryReportTestPeer::FindAppHandleForReportedHandle(0xE702), std::optional<uint64_t>(wrapped_handle));

    // A late FREE for the old allocation does not touch the new one.
    old_report.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&old_report, nullptr);
    EXPECT_TRUE(TakeEvents().empty());
    auto allocation = DeviceMemoryReportTestPeer::FindAllocation(wrapped_handle);
    ASSERT_TRUE(allocation.has_value());
    EXPECT_EQ(allocation->total_size, 65536u);

    new_report.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&new_report, nullptr);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, wrapped_handle, wrapped_handle, 65536},
    });
}

TEST_F(DeviceMemoryReportTests, ReusedReportedHandleForgetsStaleMapping) {
    TEST_DESCRIPTION(
        "Test that an unattributed allocation reported with a driver handle still mapped to a wrapped allocation "
        "replaces the mapping, so its FREE does not destroy the wrapped allocation");

    VkDevice device = DeviceWithMemoryTypes(0xE511, {0});
    const uint64_t driver_handle = 0xE711;
    const uint64_t wrapped_handle = 0xE811;
    AllocateWithinCall(device, {MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xE611, 4096, driver_handle)},
                       wrapped_handle, 4096, 0);
    // The FREE for the wrapped allocation was missed, and the driver reuses its handle for an
    // allocation reported outside vkAllocateMemory.
    VkDeviceMemoryReportCallbackDataEXT reused =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xE612, 8192, driver_handle);
    DeviceMemoryReport::MemoryReportCallback(&reused, nullptr);
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAppHandleForReportedHandle(driver_handle).has_value());

    reused.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&reused, nullptr);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, wrapped_handle, wrapped_handle, 4096},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, driver_handle, driver_handle, 8192},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, driver_handle, driver_handle, 8192},
    });
    EXPECT_TRUE(DeviceMemoryReportTestPeer::FindAllocation(wrapped_handle).has_value());
}

TEST_F(DeviceMemoryReportTests, FreeWithinAllocateMemoryDropsHeldReport) {
    TEST_DESCRIPTION(
        "Test that an allocation reported and freed within vkAllocateMemory is dropped, and the next one is recorded "
        "under the returned handle");

    VkDevice device = DeviceWithMemoryTypes(0xF501, {VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT});
    const uint64_t wrapped_handle = 0xF801;
    VkDeviceMemoryReportCallbackDataEXT temporary =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xF601, 4096, 0xF701);
    VkDeviceMemoryReportCallbackDataEXT temporary_free = temporary;
    temporary_free.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    VkDeviceMemoryReportCallbackDataEXT returned =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xF602, 65536, 0xF702);
    AllocateWithinCall(device, {temporary, temporary_free, returned}, wrapped_handle, 65536, 0);

    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, wrapped_handle, wrapped_handle, 65536, 0, VK_OBJECT_TYPE_UNKNOWN,
         VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT},
    });
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAllocation(0xF701).has_value());
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAllocation(0xF702).has_value());

    returned.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT;
    DeviceMemoryReport::MemoryReportCallback(&returned, nullptr);
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, wrapped_handle, wrapped_handle, 65536},
    });
}

TEST_F(DeviceMemoryReportTests, ReportFromAnotherThreadGetsPropertyFlags) {
    TEST_DESCRIPTION(
        "Test that an allocation reported on another thread before vkAllocateMemory returns is re-published with its "
        "memory property flags, and one reported after it returns carries them");

    VkDevice device = DeviceWithMemoryTypes(0xF511, {VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT});
    const uint64_t early_handle = 0xF711;
    const uint64_t late_handle = 0xF712;
    const VkDeviceMemoryReportCallbackDataEXT early =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xF611, 4096, early_handle);
    const VkDeviceMemoryReportCallbackDataEXT late =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT, 0xF612, 8192, late_handle);
    {
        DeviceMemoryReport::ScopedAllocateMemoryCall allocate_call;
        std::thread driver_thread([&early] { DeviceMemoryReport::MemoryReportCallback(&early, nullptr); });
        driver_thread.join();
        DeviceMemoryReport::Get().OnAllocateMemory(device, reinterpret_cast<VkDeviceMemory>(early_handle), 4096, 0);
    }
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, early_handle, early_handle, 4096},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_DESTROY, early_handle, early_handle, 4096},
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, early_handle, early_handle, 4096, 0, VK_OBJECT_TYPE_UNKNOWN,
         VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT},
    });

    // A second OnAllocateMemory with the same flags publishes nothing more.
    DeviceMemoryReport::Get().OnAllocateMemory(device, reinterpret_cast<VkDeviceMemory>(early_handle), 4096, 0);
    EXPECT_TRUE(TakeEvents().empty());

    {
        DeviceMemoryReport::ScopedAllocateMemoryCall allocate_call;
        DeviceMemoryReport::Get().OnAllocateMemory(device, reinterpret_cast<VkDeviceMemory>(late_handle), 8192, 0);
    }
    std::thread driver_thread([&late] { DeviceMemoryReport::MemoryReportCallback(&late, nullptr); });
    driver_thread.join();
    ExpectEvents(TakeEvents(), {
        {Event::SOURCE_DEVICE_MEMORY, Event::OP_CREATE, late_handle, late_handle, 8192, 0, VK_OBJECT_TYPE_UNKNOWN,
         VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT},
    });
}

TEST_F(DeviceMemoryReportTests, VulkanMemoryTrackerDataSourceOmitsAbsentFields) {
    TEST_DESCRIPTION("Test that offset, memory_property_flags, and usage_flags are only written where they apply");

    VulkanMemoryTrackerSession session(/*track_device_memory_usage=*/true, /*track_driver_memory_usage=*/true);
    // An application allocation without memory property flags, holding a buffer at offset 0.
    AllocateAppMemory(0xB401, 4096);
    DeviceMemoryReport::Get().SetAllocationMemoryProperties(0xB401, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
    DeviceMemoryReport::Get().OnCreateBuffer(0xB501, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 1024);
    DeviceMemoryReport::Get().OnBindBufferMemory(0xB501, 0xB401, 0);
    // A driver allocation owned by the buffer.
    VkDeviceMemoryReportCallbackDataEXT driver_report = {};
    driver_report.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
    driver_report.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
    driver_report.memoryObjectId = 0xB601;
    driver_report.size = 512;
    driver_report.objectType = VK_OBJECT_TYPE_BUFFER;
    driver_report.objectHandle = 0xB501;
    DeviceMemoryReport::MemoryReportCallback(&driver_report, nullptr);
    // Freeing the application allocation unbinds the buffer.
    VkDeviceMemoryReportCallbackDataEXT app_free =
        MemoryReportData(VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_FREE_EXT, 0xB402, 4096, 0xB401);
    DeviceMemoryReport::MemoryReportCallback(&app_free, nullptr);
    // memory_property_flags is only written on SOURCE_DEVICE_MEMORY OP_CREATE, whatever the event carries.
    VulkanMemoryEventData destroy_with_flags = {
        .source = Event::SOURCE_DEVICE_MEMORY,
        .operation = Event::OP_DESTROY,
        .device_memory = 0xB701,
        .object_handle = 0xB701,
        .memory_size = 1024,
        .memory_property_flags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT,
    };
    VulkanMemoryEventData bind_with_flags = {
        .source = Event::SOURCE_BUFFER,
        .operation = Event::OP_BIND,
        .device_memory = 0xB701,
        .object_handle = 0xB502,
        .memory_size = 1024,
        .memory_property_flags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT,
    };
    EmitVulkanMemoryEvent(destroy_with_flags);
    EmitVulkanMemoryEvent(bind_with_flags);
    const std::vector<DecodedEvent> events = session.Stop();

    ASSERT_EQ(events.size(), 7u);
    // OP_CREATE without memory property flags.
    EXPECT_EQ(events[0].operation, Event::OP_CREATE);
    EXPECT_FALSE(events[0].has_memory_property_flags);
    EXPECT_FALSE(events[0].has_usage_flags);
    // OP_BIND at offset 0.
    EXPECT_EQ(events[1].operation, Event::OP_BIND);
    EXPECT_FALSE(events[1].has_offset);
    EXPECT_FALSE(events[1].has_memory_property_flags);
    EXPECT_TRUE(events[1].has_usage_flags);
    // SOURCE_DRIVER with its owning buffer's usage_flags.
    EXPECT_EQ(events[2].source, Event::SOURCE_DRIVER);
    EXPECT_TRUE(events[2].has_usage_flags);
    EXPECT_EQ(events[2].usage_flags, static_cast<uint64_t>(VK_BUFFER_USAGE_VERTEX_BUFFER_BIT));
    EXPECT_FALSE(events[2].has_memory_property_flags);
    EXPECT_FALSE(events[2].has_offset);
    // OP_DESTROY_BOUND at offset 0, then OP_DESTROY of an allocation that has property flags.
    EXPECT_EQ(events[3].operation, Event::OP_DESTROY_BOUND);
    EXPECT_FALSE(events[3].has_offset);
    EXPECT_FALSE(events[3].has_memory_property_flags);
    EXPECT_EQ(events[4].operation, Event::OP_DESTROY);
    EXPECT_FALSE(events[4].has_memory_property_flags);
    EXPECT_FALSE(events[4].has_usage_flags);
    // Events given memory_property_flags that do not apply.
    EXPECT_EQ(events[5].operation, Event::OP_DESTROY);
    EXPECT_FALSE(events[5].has_memory_property_flags);
    EXPECT_EQ(events[6].operation, Event::OP_BIND);
    EXPECT_FALSE(events[6].has_memory_property_flags);
    EXPECT_FALSE(events[6].has_usage_flags);
}
