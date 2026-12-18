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

// Unit tests for the memory binding entry points of the DeviceMemoryReport layer.
//
// The layer's vk* entry points are linked directly into this test binary (the Vulkan loader is
// deliberately not linked), and every fake VkDevice is given a dispatch table built from the stub
// driver below. That makes it possible to exercise the layer's interception logic without a real
// Vulkan implementation.

#include "device_memory_report.h"
#include "device_memory_report_perfetto.h"
#include "test_devicememoryreport_peer.h"
#include "vk_layer_table.h"

#include <vulkan/vulkan.h>

#include <gtest/gtest.h>

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

// Sizes returned by the stub driver's memory requirement queries.
VkDeviceSize g_buffer_requirements_size = 0;
VkDeviceSize g_image_requirements_size = 0;

// Number of times the stub driver's memory requirement queries were called.
int g_buffer_requirements_queries = 0;
int g_image_requirements_queries = 0;

// Tracks whether the queried buffer/image had already been bound in the stub driver when
// vkGet*MemoryRequirements was invoked.
std::unordered_set<VkBuffer> g_bound_buffers;
std::unordered_set<VkImage> g_bound_images;
bool g_buffer_bound_at_last_requirements_query = false;
bool g_image_bound_at_last_requirements_query = false;

template <typename HandleType>
HandleType MakeHandle(uintptr_t value) {
    return reinterpret_cast<HandleType>(value);
}

template <typename HandleType>
uint64_t AsObjectHandle(HandleType handle) {
    return reinterpret_cast<uint64_t>(handle);
}

uintptr_t g_next_handle = 0x10000;

VKAPI_ATTR VkResult VKAPI_CALL StubCreateBuffer(VkDevice, const VkBufferCreateInfo*, const VkAllocationCallbacks*, VkBuffer* pBuffer) {
    if (pBuffer != nullptr) {
        *pBuffer = MakeHandle<VkBuffer>(++g_next_handle);
    }
    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL StubDestroyBuffer(VkDevice, VkBuffer buffer, const VkAllocationCallbacks*) {
    g_bound_buffers.erase(buffer);
}

VKAPI_ATTR VkResult VKAPI_CALL StubCreateImage(VkDevice, const VkImageCreateInfo*, const VkAllocationCallbacks*, VkImage* pImage) {
    if (pImage != nullptr) {
        *pImage = MakeHandle<VkImage>(++g_next_handle);
    }
    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL StubDestroyImage(VkDevice, VkImage image, const VkAllocationCallbacks*) {
    g_bound_images.erase(image);
}

// When set, the stub driver reports its allocations through the VK_EXT_device_memory_report
// callback from within vkAllocateMemory, as drivers typically do.
bool g_stub_reports_allocations = false;
// XORed into the handle the stub driver reports, to simulate a layer below that wraps handles.
uint64_t g_stub_reported_handle_xor = 0;

VKAPI_ATTR VkResult VKAPI_CALL StubAllocateMemory(VkDevice, const VkMemoryAllocateInfo* pAllocateInfo, const VkAllocationCallbacks*,
                                                  VkDeviceMemory* pMemory) {
    if (pMemory != nullptr) {
        *pMemory = MakeHandle<VkDeviceMemory>(++g_next_handle);
        if (g_stub_reports_allocations) {
            VkDeviceMemoryReportCallbackDataEXT callback_data = {};
            callback_data.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_REPORT_CALLBACK_DATA_EXT;
            callback_data.type = VK_DEVICE_MEMORY_REPORT_EVENT_TYPE_ALLOCATE_EXT;
            callback_data.memoryObjectId = g_next_handle;
            callback_data.size = pAllocateInfo->allocationSize;
            callback_data.objectType = VK_OBJECT_TYPE_DEVICE_MEMORY;
            callback_data.objectHandle = AsObjectHandle(*pMemory) ^ g_stub_reported_handle_xor;
            DeviceMemoryReport::MemoryReportCallback(&callback_data, nullptr);
        }
    }
    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL StubFreeMemory(VkDevice, VkDeviceMemory, const VkAllocationCallbacks*) {}

VKAPI_ATTR VkResult VKAPI_CALL StubBindBufferMemory(VkDevice, VkBuffer buffer, VkDeviceMemory, VkDeviceSize) {
    g_bound_buffers.insert(buffer);
    return VK_SUCCESS;
}

VKAPI_ATTR VkResult VKAPI_CALL StubBindImageMemory(VkDevice, VkImage image, VkDeviceMemory, VkDeviceSize) {
    g_bound_images.insert(image);
    return VK_SUCCESS;
}

VKAPI_ATTR VkResult VKAPI_CALL StubBindBufferMemory2(VkDevice, uint32_t bindInfoCount, const VkBindBufferMemoryInfo* pBindInfos) {
    for (uint32_t i = 0; i < bindInfoCount && pBindInfos != nullptr; ++i) {
        g_bound_buffers.insert(pBindInfos[i].buffer);
    }
    return VK_SUCCESS;
}

VKAPI_ATTR VkResult VKAPI_CALL StubBindImageMemory2(VkDevice, uint32_t bindInfoCount, const VkBindImageMemoryInfo* pBindInfos) {
    for (uint32_t i = 0; i < bindInfoCount && pBindInfos != nullptr; ++i) {
        g_bound_images.insert(pBindInfos[i].image);
    }
    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL StubGetBufferMemoryRequirements(VkDevice, VkBuffer buffer, VkMemoryRequirements* pMemoryRequirements) {
    ++g_buffer_requirements_queries;
    g_buffer_bound_at_last_requirements_query = g_bound_buffers.count(buffer) > 0;
    pMemoryRequirements->size = g_buffer_requirements_size;
    pMemoryRequirements->alignment = 256;
    pMemoryRequirements->memoryTypeBits = 1;
}

VKAPI_ATTR void VKAPI_CALL StubGetImageMemoryRequirements(VkDevice, VkImage image, VkMemoryRequirements* pMemoryRequirements) {
    ++g_image_requirements_queries;
    g_image_bound_at_last_requirements_query = g_bound_images.count(image) > 0;
    pMemoryRequirements->size = g_image_requirements_size;
    pMemoryRequirements->alignment = 256;
    pMemoryRequirements->memoryTypeBits = 1;
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL StubGetDeviceProcAddr(VkDevice, const char* pName) {
    if (pName == nullptr) return nullptr;
    const std::string name(pName);

    if (name == "vkCreateBuffer") return reinterpret_cast<PFN_vkVoidFunction>(StubCreateBuffer);
    if (name == "vkDestroyBuffer") return reinterpret_cast<PFN_vkVoidFunction>(StubDestroyBuffer);
    if (name == "vkCreateImage") return reinterpret_cast<PFN_vkVoidFunction>(StubCreateImage);
    if (name == "vkDestroyImage") return reinterpret_cast<PFN_vkVoidFunction>(StubDestroyImage);
    if (name == "vkAllocateMemory") return reinterpret_cast<PFN_vkVoidFunction>(StubAllocateMemory);
    if (name == "vkFreeMemory") return reinterpret_cast<PFN_vkVoidFunction>(StubFreeMemory);
    if (name == "vkBindBufferMemory") return reinterpret_cast<PFN_vkVoidFunction>(StubBindBufferMemory);
    if (name == "vkBindImageMemory") return reinterpret_cast<PFN_vkVoidFunction>(StubBindImageMemory);
    if (name == "vkBindBufferMemory2" || name == "vkBindBufferMemory2KHR") {
        return reinterpret_cast<PFN_vkVoidFunction>(StubBindBufferMemory2);
    }
    if (name == "vkBindImageMemory2" || name == "vkBindImageMemory2KHR") {
        return reinterpret_cast<PFN_vkVoidFunction>(StubBindImageMemory2);
    }
    if (name == "vkGetBufferMemoryRequirements") return reinterpret_cast<PFN_vkVoidFunction>(StubGetBufferMemoryRequirements);
    if (name == "vkGetImageMemoryRequirements") return reinterpret_cast<PFN_vkVoidFunction>(StubGetImageMemoryRequirements);

    // Everything else is not implemented by the stub driver.
    return nullptr;
}

// A dispatchable Vulkan object begins with a pointer to its dispatch table, and the layer uses that
// pointer as the key into its own dispatch table map. This fake device therefore just points at
// itself, which also gives every instance a distinct key.
class FakeDevice {
   public:
    FakeDevice() {
        dispatch_key_ = this;
        initDeviceTable(handle(), StubGetDeviceProcAddr);
    }

    ~FakeDevice() { destroy_device_dispatch_table(get_dispatch_key(handle())); }

    FakeDevice(const FakeDevice&) = delete;
    FakeDevice& operator=(const FakeDevice&) = delete;

    VkDevice handle() { return reinterpret_cast<VkDevice>(this); }

   private:
    void* dispatch_key_ = nullptr;
};

class DeviceMemoryReportDispatchTests : public ::testing::Test {
   protected:
    void SetUp() override {
        DeviceMemoryReport::Get().Reset();
        g_buffer_requirements_size = 0;
        g_image_requirements_size = 0;
        g_buffer_requirements_queries = 0;
        g_image_requirements_queries = 0;
        g_bound_buffers.clear();
        g_bound_images.clear();
        g_buffer_bound_at_last_requirements_query = false;
        g_image_bound_at_last_requirements_query = false;
        g_stub_reports_allocations = false;
        g_stub_reported_handle_xor = 0;
    }

    void TearDown() override {
        SetVulkanMemoryEventHookForTesting({});
        DeviceMemoryReport::Get().Reset();
    }

    // Records every emitted event with @p operation (or every event, for OP_UNSPECIFIED) into
    // events_, which outlives the test body, so the hook never refers to a destroyed object even if
    // an assertion returns early. TearDown removes the hook.
    void CaptureEvents(perfetto::protos::pbzero::VulkanMemoryEvent::Operation operation =
                           perfetto::protos::pbzero::VulkanMemoryEvent::OP_UNSPECIFIED) {
        events_.clear();
        SetVulkanMemoryEventHookForTesting([this, operation](const VulkanMemoryEventData& event) {
            if (operation == perfetto::protos::pbzero::VulkanMemoryEvent::OP_UNSPECIFIED || event.operation == operation) {
                events_.push_back(event);
            }
        });
    }

    std::vector<VulkanMemoryEventData> events_;
};

TEST_F(DeviceMemoryReportDispatchTests, ProactiveMemoryRequirementsQuery) {
    FakeDevice device;
    g_image_requirements_size = 16384;
    g_buffer_requirements_size = 2048;

    VkImageCreateInfo image_info = {};
    image_info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image_info.imageType = VK_IMAGE_TYPE_2D;
    image_info.format = VK_FORMAT_R8G8B8A8_UNORM;
    image_info.extent = {64, 64, 1};
    image_info.mipLevels = 1;
    image_info.arrayLayers = 1;
    image_info.samples = VK_SAMPLE_COUNT_1_BIT;
    image_info.tiling = VK_IMAGE_TILING_OPTIMAL;
    image_info.usage = VK_IMAGE_USAGE_SAMPLED_BIT;
    image_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    image_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImage image = VK_NULL_HANDLE;
    ASSERT_EQ(vkCreateImage(device.handle(), &image_info, nullptr, &image), VK_SUCCESS);
    // Image sizes are not queried at creation, but once the image is bound to memory.
    EXPECT_EQ(g_image_requirements_queries, 0);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image)), 0u);

    VkDeviceMemory memory = MakeHandle<VkDeviceMemory>(0xA1000);
    EXPECT_EQ(vkBindImageMemory(device.handle(), image, memory, 0), VK_SUCCESS);
    EXPECT_EQ(g_image_requirements_queries, 1);
    EXPECT_TRUE(g_image_bound_at_last_requirements_query);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image)), 16384u);

    VkBufferCreateInfo buffer_info = {};
    buffer_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer_info.size = 1024;
    buffer_info.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    buffer_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    VkBuffer buffer = VK_NULL_HANDLE;
    ASSERT_EQ(vkCreateBuffer(device.handle(), &buffer_info, nullptr, &buffer), VK_SUCCESS);
    EXPECT_EQ(g_buffer_requirements_queries, 1);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_BUFFER, AsObjectHandle(buffer)), 2048u);

    vkDestroyImage(device.handle(), image, nullptr);
    vkDestroyBuffer(device.handle(), buffer, nullptr);
}

TEST_F(DeviceMemoryReportDispatchTests, CreateImageSkipsMemoryRequirementsForAndroidHardwareBufferUntilBound) {
    // Calling vkGetImageMemoryRequirements on an AHardwareBuffer-backed VkImage before memory is
    // bound violates VUID-vkGetImageMemoryRequirements-image-04004 and causes drivers to report a
    // worst-case upper bound (b/578430447). The layer must defer the query until the image is bound.
    FakeDevice device;
    g_image_requirements_size = 33554432;

    VkExternalMemoryImageCreateInfo external_info = {};
    external_info.sType = VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO;
    external_info.handleTypes = VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID;

    VkImageCreateInfo image_info = {};
    image_info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image_info.pNext = &external_info;
    image_info.imageType = VK_IMAGE_TYPE_2D;
    image_info.format = VK_FORMAT_R8G8B8A8_UNORM;
    image_info.extent = {1080, 2424, 1};
    image_info.mipLevels = 1;
    image_info.arrayLayers = 1;
    image_info.samples = VK_SAMPLE_COUNT_1_BIT;
    image_info.tiling = VK_IMAGE_TILING_OPTIMAL;
    image_info.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    image_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    image_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImage image = VK_NULL_HANDLE;
    ASSERT_EQ(vkCreateImage(device.handle(), &image_info, nullptr, &image), VK_SUCCESS);
    EXPECT_EQ(g_image_requirements_queries, 0);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image)), 0u);

    // Once the AHardwareBuffer memory is bound, the post-bind size is queried and clamped to the
    // imported VkDeviceMemory allocation size.
    CaptureEvents(perfetto::protos::pbzero::VulkanMemoryEvent::OP_BIND);
    const std::vector<VulkanMemoryEventData>& events = events_;

    VkMemoryAllocateInfo alloc_info = {};
    alloc_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    alloc_info.allocationSize = 10592256;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    ASSERT_EQ(vkAllocateMemory(device.handle(), &alloc_info, nullptr, &memory), VK_SUCCESS);

    VkBindImageMemoryInfo bind_info = {};
    bind_info.sType = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO;
    bind_info.image = image;
    bind_info.memory = memory;
    bind_info.memoryOffset = 0;
    EXPECT_EQ(vkBindImageMemory2(device.handle(), 1, &bind_info), VK_SUCCESS);
    EXPECT_EQ(g_image_requirements_queries, 1);
    EXPECT_TRUE(g_image_bound_at_last_requirements_query);
    ASSERT_EQ(events.size(), 1u);
    EXPECT_EQ(events[0].object_handle, AsObjectHandle(image));
    EXPECT_EQ(events[0].memory_size, 10592256u);
    EXPECT_EQ(events[0].usage_flags,
              std::optional<uint64_t>(VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT));

    // Also verify the Vulkan 1.0 vkBindImageMemory path queries requirements only after binding.
    VkImage image_v1 = VK_NULL_HANDLE;
    ASSERT_EQ(vkCreateImage(device.handle(), &image_info, nullptr, &image_v1), VK_SUCCESS);
    EXPECT_EQ(g_image_requirements_queries, 1);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image_v1)), 0u);

    VkDeviceMemory memory_v1 = VK_NULL_HANDLE;
    ASSERT_EQ(vkAllocateMemory(device.handle(), &alloc_info, nullptr, &memory_v1), VK_SUCCESS);
    EXPECT_EQ(vkBindImageMemory(device.handle(), image_v1, memory_v1, 0), VK_SUCCESS);
    EXPECT_EQ(g_image_requirements_queries, 2);
    EXPECT_TRUE(g_image_bound_at_last_requirements_query);
    ASSERT_EQ(events.size(), 2u);
    EXPECT_EQ(events[1].object_handle, AsObjectHandle(image_v1));
    EXPECT_EQ(events[1].memory_size, 10592256u);
    SetVulkanMemoryEventHookForTesting({});

    vkDestroyImage(device.handle(), image_v1, nullptr);
    vkFreeMemory(device.handle(), memory_v1, nullptr);
    vkDestroyImage(device.handle(), image, nullptr);
    vkFreeMemory(device.handle(), memory, nullptr);
}

TEST_F(DeviceMemoryReportDispatchTests, BindBufferMemoryQueriesUnknownResourceSize) {
    // A buffer whose size was never recorded (for example when the application created it before
    // the layer was active) must have its size queried from the driver at bind time, otherwise the
    // suballocation cannot be sized and the binding is dropped.
    FakeDevice device;
    VkBuffer buffer = MakeHandle<VkBuffer>(0xB1000);
    VkDeviceMemory memory = MakeHandle<VkDeviceMemory>(0xB1001);

    ASSERT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_BUFFER, AsObjectHandle(buffer)), 0u);

    g_buffer_requirements_size = 4096;
    EXPECT_EQ(vkBindBufferMemory(device.handle(), buffer, memory, 0), VK_SUCCESS);

    EXPECT_EQ(g_buffer_requirements_queries, 1);
    EXPECT_TRUE(g_buffer_bound_at_last_requirements_query);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_BUFFER, AsObjectHandle(buffer)), 4096u);
}

TEST_F(DeviceMemoryReportDispatchTests, BindImageMemoryQueriesUnknownResourceSize) {
    FakeDevice device;
    VkImage image = MakeHandle<VkImage>(0xB2000);
    VkDeviceMemory memory = MakeHandle<VkDeviceMemory>(0xB2001);

    ASSERT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image)), 0u);

    g_image_requirements_size = 65536;
    EXPECT_EQ(vkBindImageMemory(device.handle(), image, memory, 0), VK_SUCCESS);

    EXPECT_EQ(g_image_requirements_queries, 1);
    EXPECT_TRUE(g_image_bound_at_last_requirements_query);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image)), 65536u);
}

TEST_F(DeviceMemoryReportDispatchTests, BindMemory2QueriesUnknownResourceSizes) {
    FakeDevice device;
    VkDeviceMemory memory = MakeHandle<VkDeviceMemory>(0xB3000);

    VkBuffer buffer = MakeHandle<VkBuffer>(0xB3001);
    VkBuffer buffer_khr = MakeHandle<VkBuffer>(0xB3002);
    VkImage image = MakeHandle<VkImage>(0xB3003);
    VkImage image_khr = MakeHandle<VkImage>(0xB3004);

    g_buffer_requirements_size = 1024;
    g_image_requirements_size = 8192;

    VkBindBufferMemoryInfo buffer_bind = {};
    buffer_bind.sType = VK_STRUCTURE_TYPE_BIND_BUFFER_MEMORY_INFO;
    buffer_bind.buffer = buffer;
    buffer_bind.memory = memory;
    buffer_bind.memoryOffset = 0;
    EXPECT_EQ(vkBindBufferMemory2(device.handle(), 1, &buffer_bind), VK_SUCCESS);

    buffer_bind.buffer = buffer_khr;
    buffer_bind.memoryOffset = 1024;
    EXPECT_EQ(vkBindBufferMemory2KHR(device.handle(), 1, &buffer_bind), VK_SUCCESS);

    VkBindImageMemoryInfo image_bind = {};
    image_bind.sType = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO;
    image_bind.image = image;
    image_bind.memory = memory;
    image_bind.memoryOffset = 8192;
    EXPECT_EQ(vkBindImageMemory2(device.handle(), 1, &image_bind), VK_SUCCESS);

    image_bind.image = image_khr;
    image_bind.memoryOffset = 16384;
    EXPECT_EQ(vkBindImageMemory2KHR(device.handle(), 1, &image_bind), VK_SUCCESS);

    EXPECT_EQ(g_buffer_requirements_queries, 2);
    EXPECT_EQ(g_image_requirements_queries, 2);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_BUFFER, AsObjectHandle(buffer)), 1024u);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_BUFFER, AsObjectHandle(buffer_khr)), 1024u);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image)), 8192u);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image_khr)), 8192u);
}

TEST_F(DeviceMemoryReportDispatchTests, BindMemoryKeepsAlreadyRecordedSizes) {
    // Sizes that are already known must not be re-queried or overwritten at bind time.
    FakeDevice device;
    VkBuffer buffer = MakeHandle<VkBuffer>(0xB4000);
    VkImage image = MakeHandle<VkImage>(0xB4001);
    VkDeviceMemory memory = MakeHandle<VkDeviceMemory>(0xB4002);

    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_BUFFER, AsObjectHandle(buffer), 2048);
    DeviceMemoryReport::Get().OnRecordResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image), 4096);

    g_buffer_requirements_size = 999;
    g_image_requirements_size = 999;

    EXPECT_EQ(vkBindBufferMemory(device.handle(), buffer, memory, 0), VK_SUCCESS);
    EXPECT_EQ(vkBindImageMemory(device.handle(), image, memory, 2048), VK_SUCCESS);

    EXPECT_EQ(g_buffer_requirements_queries, 0);
    EXPECT_EQ(g_image_requirements_queries, 0);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_BUFFER, AsObjectHandle(buffer)), 2048u);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image)), 4096u);
}

TEST_F(DeviceMemoryReportDispatchTests, BindImageMemory2SkipsDisjointImagePlaneBind) {
    // When binding an image plane with VkBindImagePlaneMemoryInfo in the pNext chain (even if not first),
    // vkGetImageMemoryRequirements must not be queried because disjoint images require
    // vkGetImageMemoryRequirements2 with plane aspect specified.
    FakeDevice device;
    VkImage image = MakeHandle<VkImage>(0xB4800);
    VkDeviceMemory memory = MakeHandle<VkDeviceMemory>(0xB4801);

    ASSERT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image)), 0u);

    VkBindImagePlaneMemoryInfo plane_info = {};
    plane_info.sType = VK_STRUCTURE_TYPE_BIND_IMAGE_PLANE_MEMORY_INFO;
    plane_info.pNext = nullptr;
    plane_info.planeAspect = VK_IMAGE_ASPECT_PLANE_0_BIT;

    VkBindImageMemoryDeviceGroupInfo device_group_info = {};
    device_group_info.sType = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_DEVICE_GROUP_INFO;
    device_group_info.pNext = &plane_info;

    VkBindImageMemoryInfo image_bind = {};
    image_bind.sType = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO;
    image_bind.pNext = &device_group_info;
    image_bind.image = image;
    image_bind.memory = memory;
    image_bind.memoryOffset = 0;

    EXPECT_EQ(vkBindImageMemory2(device.handle(), 1, &image_bind), VK_SUCCESS);

    EXPECT_EQ(g_image_requirements_queries, 0);
    EXPECT_EQ(DeviceMemoryReport::Get().GetRecordedResourceSize(VK_OBJECT_TYPE_IMAGE, AsObjectHandle(image)), 0u);
}

TEST_F(DeviceMemoryReportDispatchTests, AllocateMemoryKeysReportedAllocationByReturnedHandle) {
    // A layer below that wraps handles makes the callback report a different VkDeviceMemory handle
    // from the one vkAllocateMemory returns, which is the one vkBind*Memory then uses.
    FakeDevice device;
    DeviceMemoryReport::Get().SetHasMemoryReportCallback(device.handle(), true);
    VkPhysicalDeviceMemoryProperties memory_properties = {};
    memory_properties.memoryTypeCount = 1;
    memory_properties.memoryTypes[0].propertyFlags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    DeviceMemoryReport::Get().SetDeviceMemoryProperties(device.handle(), memory_properties);
    g_stub_reports_allocations = true;
    g_stub_reported_handle_xor = 0xF0000000;
    g_buffer_requirements_size = 4096;
    CaptureEvents(perfetto::protos::pbzero::VulkanMemoryEvent::OP_CREATE);
    const std::vector<VulkanMemoryEventData>& creates = events_;

    VkMemoryAllocateInfo alloc_info = {};
    alloc_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    alloc_info.allocationSize = 65536;
    alloc_info.memoryTypeIndex = 0;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    ASSERT_EQ(vkAllocateMemory(device.handle(), &alloc_info, nullptr, &memory), VK_SUCCESS);
    VkBuffer buffer = MakeHandle<VkBuffer>(0xB9001);
    ASSERT_EQ(vkBindBufferMemory(device.handle(), buffer, memory, 0), VK_SUCCESS);
    SetVulkanMemoryEventHookForTesting({});

    auto allocation = DeviceMemoryReportTestPeer::FindAllocation(AsObjectHandle(memory));
    ASSERT_TRUE(allocation.has_value());
    EXPECT_EQ(allocation->total_size, 65536u);
    EXPECT_EQ(allocation->sub_allocations.size(), 1u);
    EXPECT_FALSE(DeviceMemoryReportTestPeer::FindAllocation(AsObjectHandle(memory) ^ g_stub_reported_handle_xor).has_value());
    // The live CREATE carries the memory type's property flags, which Trace Processor needs to
    // classify the buffers bound into the allocation.
    ASSERT_EQ(creates.size(), 1u);
    EXPECT_EQ(creates[0].device_memory, AsObjectHandle(memory));
    EXPECT_EQ(creates[0].memory_property_flags,
              static_cast<uint32_t>(VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT));
}

TEST_F(DeviceMemoryReportDispatchTests, AllocateMemoryWithoutReportCallbackCarriesPropertyFlags) {
    // Without VK_EXT_device_memory_report, the layer emits the CREATE itself from vkAllocateMemory.
    FakeDevice device;
    VkPhysicalDeviceMemoryProperties memory_properties = {};
    memory_properties.memoryTypeCount = 2;
    memory_properties.memoryTypes[1].propertyFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT;
    DeviceMemoryReport::Get().SetDeviceMemoryProperties(device.handle(), memory_properties);
    CaptureEvents(perfetto::protos::pbzero::VulkanMemoryEvent::OP_CREATE);
    const std::vector<VulkanMemoryEventData>& creates = events_;

    VkMemoryAllocateInfo alloc_info = {};
    alloc_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    alloc_info.allocationSize = 8192;
    alloc_info.memoryTypeIndex = 1;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    ASSERT_EQ(vkAllocateMemory(device.handle(), &alloc_info, nullptr, &memory), VK_SUCCESS);
    SetVulkanMemoryEventHookForTesting({});

    ASSERT_EQ(creates.size(), 1u);
    EXPECT_EQ(creates[0].device_memory, AsObjectHandle(memory));
    EXPECT_EQ(creates[0].memory_size, 8192u);
    EXPECT_EQ(creates[0].memory_property_flags,
              static_cast<uint32_t>(VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT));
}

TEST_F(DeviceMemoryReportDispatchTests, DoesNotProvideDebugNamingEntryPoints) {
    // Debug object names are published by VK_LAYER_GOOGLE_DebugMarker. This layer must not hand out
    // naming entry points of its own when nothing below it implements them.
    FakeDevice device;
    for (const char* name : {"vkSetDebugUtilsObjectNameEXT", "vkSetDebugUtilsObjectTagEXT", "vkCmdBeginDebugUtilsLabelEXT",
                             "vkDebugMarkerSetObjectNameEXT", "vkCmdDebugMarkerBeginEXT"}) {
        EXPECT_EQ(vkGetDeviceProcAddr(device.handle(), name), nullptr) << name;
    }
}

VKAPI_ATTR VkResult VKAPI_CALL StubEnumerateDeviceExtensionPropertiesWithOverlap(
    VkPhysicalDevice, const char*, uint32_t* pPropertyCount, VkExtensionProperties* pProperties) {
    static const VkExtensionProperties driver_extensions[] = {
        {VK_KHR_SWAPCHAIN_EXTENSION_NAME, 70},
        {VK_EXT_DEVICE_MEMORY_REPORT_EXTENSION_NAME, VK_EXT_DEVICE_MEMORY_REPORT_SPEC_VERSION},
    };
    return util_GetExtensionProperties(2, driver_extensions, pPropertyCount, pProperties);
}

// Controls whether the stub driver reports the deviceMemoryReport feature as supported.
bool g_stub_supports_memory_report_feature = false;

// What the stub driver's vkCreateDevice saw in the pNext chain, captured during the call.
int g_create_device_feature_struct_count = 0;
VkBool32 g_create_device_feature_value = VK_FALSE;
const void* g_create_device_feature_address = nullptr;

VKAPI_ATTR void VKAPI_CALL StubGetPhysicalDeviceFeatures2(VkPhysicalDevice, VkPhysicalDeviceFeatures2* pFeatures) {
    for (auto* s = reinterpret_cast<VkBaseOutStructure*>(pFeatures->pNext); s != nullptr; s = s->pNext) {
        if (s->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_MEMORY_REPORT_FEATURES_EXT) {
            reinterpret_cast<VkPhysicalDeviceDeviceMemoryReportFeaturesEXT*>(s)->deviceMemoryReport =
                g_stub_supports_memory_report_feature ? VK_TRUE : VK_FALSE;
        }
    }
}

// The device created by the stub driver. Like FakeDevice, its first word is its own dispatch key.
struct StubCreatedDevice {
    void* dispatch_key = this;
};
StubCreatedDevice g_stub_created_device;

VKAPI_ATTR VkResult VKAPI_CALL StubCreateDevice(VkPhysicalDevice, const VkDeviceCreateInfo* pCreateInfo,
                                                const VkAllocationCallbacks*, VkDevice* pDevice) {
    for (auto* s = reinterpret_cast<const VkBaseInStructure*>(pCreateInfo->pNext); s != nullptr; s = s->pNext) {
        if (s->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_MEMORY_REPORT_FEATURES_EXT) {
            ++g_create_device_feature_struct_count;
            g_create_device_feature_value =
                reinterpret_cast<const VkPhysicalDeviceDeviceMemoryReportFeaturesEXT*>(s)->deviceMemoryReport;
            g_create_device_feature_address = s;
        }
    }
    *pDevice = reinterpret_cast<VkDevice>(&g_stub_created_device);
    return VK_SUCCESS;
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL StubGetInstanceProcAddr(VkInstance, const char* pName) {
    if (pName == nullptr) return nullptr;
    const std::string name(pName);
    if (name == "vkEnumerateDeviceExtensionProperties") {
        return reinterpret_cast<PFN_vkVoidFunction>(StubEnumerateDeviceExtensionPropertiesWithOverlap);
    }
    if (name == "vkGetPhysicalDeviceFeatures2") return reinterpret_cast<PFN_vkVoidFunction>(StubGetPhysicalDeviceFeatures2);
    if (name == "vkCreateDevice") return reinterpret_cast<PFN_vkVoidFunction>(StubCreateDevice);
    return nullptr;
}

class FakeInstance {
   public:
    FakeInstance() {
        dispatch_key_ = this;
        initInstanceTable(handle(), StubGetInstanceProcAddr);
    }

    ~FakeInstance() { destroy_instance_dispatch_table(get_dispatch_key(handle())); }

    FakeInstance(const FakeInstance&) = delete;
    FakeInstance& operator=(const FakeInstance&) = delete;

    VkInstance handle() { return reinterpret_cast<VkInstance>(this); }
    VkPhysicalDevice physical_device() { return reinterpret_cast<VkPhysicalDevice>(this); }

   private:
    void* dispatch_key_ = nullptr;
};

TEST_F(DeviceMemoryReportDispatchTests, EnumerateDeviceExtensionPropertiesDeduplicatesAndHandlesIncomplete) {
    FakeInstance instance;
    VkPhysicalDevice physical_device = instance.physical_device();

    // Downstream exposes VK_KHR_swapchain + VK_EXT_device_memory_report (2 extensions).
    // The layer's VK_EXT_device_memory_report is a duplicate, so both the count query and the fill
    // query must report 2 extensions.
    uint32_t count = 0;
    EXPECT_EQ(vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &count, nullptr), VK_SUCCESS);
    EXPECT_EQ(count, 2u);

    // Passing non-null pProperties with count == 0 or count < 2 must return VK_INCOMPLETE.
    std::vector<VkExtensionProperties> properties(2);
    uint32_t zero_count = 0;
    EXPECT_EQ(vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &zero_count, properties.data()), VK_INCOMPLETE);
    EXPECT_EQ(zero_count, 0u);

    uint32_t partial_count = 1;
    EXPECT_EQ(vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &partial_count, properties.data()), VK_INCOMPLETE);
    EXPECT_EQ(partial_count, 1u);

    uint32_t full_count = 2;
    EXPECT_EQ(vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &full_count, properties.data()), VK_SUCCESS);
    EXPECT_EQ(full_count, 2u);
    for (const auto& property : properties) {
        EXPECT_STRNE(property.extensionName, VK_EXT_DEBUG_MARKER_EXTENSION_NAME);
    }
}

// Runs the layer's vkCreateDevice against the stub driver, with an optional application pNext chain.
class CreateDeviceTests : public DeviceMemoryReportDispatchTests {
   protected:
    void SetUp() override {
        DeviceMemoryReportDispatchTests::SetUp();
        g_stub_supports_memory_report_feature = false;
        g_create_device_feature_struct_count = 0;
        g_create_device_feature_value = VK_FALSE;
        g_create_device_feature_address = nullptr;
    }

    VkResult CreateDevice(const void* app_chain) {
        VkLayerDeviceLink link = {};
        link.pfnNextGetInstanceProcAddr = StubGetInstanceProcAddr;
        link.pfnNextGetDeviceProcAddr = StubGetDeviceProcAddr;
        VkLayerDeviceCreateInfo layer_info = {};
        layer_info.sType = VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO;
        layer_info.pNext = app_chain;
        layer_info.function = VK_LAYER_LINK_INFO;
        layer_info.u.pLayerInfo = &link;
        VkDeviceCreateInfo create_info = {};
        create_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        create_info.pNext = &layer_info;

        VkDevice device = VK_NULL_HANDLE;
        VkResult result = vkCreateDevice(instance_.physical_device(), &create_info, nullptr, &device);
        if (result == VK_SUCCESS) {
            destroy_device_dispatch_table(get_dispatch_key(device));
        }
        return result;
    }

    FakeInstance instance_;
};

TEST_F(CreateDeviceTests, EnablesMemoryReportFeatureWhenSupported) {
    g_stub_supports_memory_report_feature = true;

    ASSERT_EQ(CreateDevice(nullptr), VK_SUCCESS);

    EXPECT_EQ(g_create_device_feature_struct_count, 1);
    EXPECT_EQ(g_create_device_feature_value, VK_TRUE);
}

TEST_F(CreateDeviceTests, LeavesMemoryReportFeatureOffWhenUnsupported) {
    g_stub_supports_memory_report_feature = false;

    ASSERT_EQ(CreateDevice(nullptr), VK_SUCCESS);

    EXPECT_EQ(g_create_device_feature_struct_count, 0);
}

TEST_F(CreateDeviceTests, ReusesApplicationFeatureStructAndRestoresIt) {
    // The application chains the feature struct with the feature off. The layer must enable it on that
    // struct (not chain a duplicate) and put the application's value back after vkCreateDevice.
    g_stub_supports_memory_report_feature = true;
    VkPhysicalDeviceDeviceMemoryReportFeaturesEXT app_features = {};
    app_features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_MEMORY_REPORT_FEATURES_EXT;
    app_features.deviceMemoryReport = VK_FALSE;

    ASSERT_EQ(CreateDevice(&app_features), VK_SUCCESS);

    EXPECT_EQ(g_create_device_feature_struct_count, 1);
    EXPECT_EQ(g_create_device_feature_address, &app_features);
    EXPECT_EQ(g_create_device_feature_value, VK_TRUE);
    EXPECT_EQ(app_features.deviceMemoryReport, VK_FALSE);
}

}  // namespace

