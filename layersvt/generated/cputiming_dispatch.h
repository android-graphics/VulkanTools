
/* Copyright (c) 2015-2026 Valve Corporation
 * Copyright (c) 2015-2026 LunarG, Inc.
 * Copyright (c) 2015-2017, 2019, 2021 Google Inc.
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
 *
 */

/*
 * This file is generated from the Khronos Vulkan XML API Registry.
 */

#pragma once

// This file defines the CPUTiming dispatch implementations and must be included from
// exactly one translation unit (cputiming.cpp).

#include "common/dispatch_downstream.h"

#include "timer.h"

#include <cstring>

// The intercepts are named after the Vulkan commands. They live in an anonymous namespace
// inside namespace cputiming so they have internal linkage and do not collide with the
// Vulkan loader exports when linked into the same binary (e.g. tests).
namespace cputiming {
namespace {

// Autogen instance functions

VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDevices(VkInstance instance, uint32_t* pPhysicalDeviceCount, VkPhysicalDevice* pPhysicalDevices) {
    Timer timer(CPUTimingCategory::VkInstance, "vkEnumeratePhysicalDevices");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::EnumeratePhysicalDevices>(instance, pPhysicalDeviceCount, pPhysicalDevices);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFeatures(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures* pFeatures) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceFeatures");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceFeatures>(physicalDevice, pFeatures);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkFormatProperties* pFormatProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceFormatProperties");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceFormatProperties>(physicalDevice, format, pFormatProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceImageFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkImageType type, VkImageTiling tiling, VkImageUsageFlags usage, VkImageCreateFlags flags, VkImageFormatProperties* pImageFormatProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceImageFormatProperties");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceImageFormatProperties>(physicalDevice, format, type, tiling, usage, flags, pImageFormatProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceProperties");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceProperties>(physicalDevice, pProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties* pQueueFamilyProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceQueueFamilyProperties");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceQueueFamilyProperties>(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties* pMemoryProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceMemoryProperties");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceMemoryProperties>(physicalDevice, pMemoryProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceSparseImageFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkImageType type, VkSampleCountFlagBits samples, VkImageUsageFlags usage, VkImageTiling tiling, uint32_t* pPropertyCount, VkSparseImageFormatProperties* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSparseImageFormatProperties");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSparseImageFormatProperties>(physicalDevice, format, type, samples, usage, tiling, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDeviceGroups(VkInstance instance, uint32_t* pPhysicalDeviceGroupCount, VkPhysicalDeviceGroupProperties* pPhysicalDeviceGroupProperties) {
    Timer timer(CPUTimingCategory::VkInstance, "vkEnumeratePhysicalDeviceGroups");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::EnumeratePhysicalDeviceGroups>(instance, pPhysicalDeviceGroupCount, pPhysicalDeviceGroupProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFeatures2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures2* pFeatures) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceFeatures2");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceFeatures2>(physicalDevice, pFeatures);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceProperties2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties2* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceProperties2");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceProperties2>(physicalDevice, pProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFormatProperties2(VkPhysicalDevice physicalDevice, VkFormat format, VkFormatProperties2* pFormatProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceFormatProperties2");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceFormatProperties2>(physicalDevice, format, pFormatProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceImageFormatProperties2(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceImageFormatInfo2* pImageFormatInfo, VkImageFormatProperties2* pImageFormatProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceImageFormatProperties2");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceImageFormatProperties2>(physicalDevice, pImageFormatInfo, pImageFormatProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyProperties2(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties2* pQueueFamilyProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceQueueFamilyProperties2");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceQueueFamilyProperties2>(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties2* pMemoryProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceMemoryProperties2");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceMemoryProperties2>(physicalDevice, pMemoryProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceSparseImageFormatProperties2(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSparseImageFormatInfo2* pFormatInfo, uint32_t* pPropertyCount, VkSparseImageFormatProperties2* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSparseImageFormatProperties2");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSparseImageFormatProperties2>(physicalDevice, pFormatInfo, pPropertyCount, pProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceExternalBufferProperties(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalBufferInfo* pExternalBufferInfo, VkExternalBufferProperties* pExternalBufferProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceExternalBufferProperties");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceExternalBufferProperties>(physicalDevice, pExternalBufferInfo, pExternalBufferProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceExternalFenceProperties(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalFenceInfo* pExternalFenceInfo, VkExternalFenceProperties* pExternalFenceProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceExternalFenceProperties");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceExternalFenceProperties>(physicalDevice, pExternalFenceInfo, pExternalFenceProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceExternalSemaphoreProperties(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalSemaphoreInfo* pExternalSemaphoreInfo, VkExternalSemaphoreProperties* pExternalSemaphoreProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceExternalSemaphoreProperties");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceExternalSemaphoreProperties>(physicalDevice, pExternalSemaphoreInfo, pExternalSemaphoreProperties);
}
VKAPI_ATTR void VKAPI_CALL vkDestroySurfaceKHR(VkInstance instance, VkSurfaceKHR surface, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkInstance, "vkDestroySurfaceKHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::DestroySurfaceKHR>(instance, surface, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, VkSurfaceKHR surface, VkBool32* pSupported) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSurfaceSupportKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSurfaceSupportKHR>(physicalDevice, queueFamilyIndex, surface, pSupported);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceCapabilitiesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkSurfaceCapabilitiesKHR* pSurfaceCapabilities) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSurfaceCapabilitiesKHR>(physicalDevice, surface, pSurfaceCapabilities);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceFormatsKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pSurfaceFormatCount, VkSurfaceFormatKHR* pSurfaceFormats) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSurfaceFormatsKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSurfaceFormatsKHR>(physicalDevice, surface, pSurfaceFormatCount, pSurfaceFormats);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfacePresentModesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pPresentModeCount, VkPresentModeKHR* pPresentModes) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSurfacePresentModesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSurfacePresentModesKHR>(physicalDevice, surface, pPresentModeCount, pPresentModes);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDevicePresentRectanglesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pRectCount, VkRect2D* pRects) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDevicePresentRectanglesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDevicePresentRectanglesKHR>(physicalDevice, surface, pRectCount, pRects);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceDisplayPropertiesKHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayPropertiesKHR* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceDisplayPropertiesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceDisplayPropertiesKHR>(physicalDevice, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceDisplayPlanePropertiesKHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayPlanePropertiesKHR* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceDisplayPlanePropertiesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceDisplayPlanePropertiesKHR>(physicalDevice, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDisplayPlaneSupportedDisplaysKHR(VkPhysicalDevice physicalDevice, uint32_t planeIndex, uint32_t* pDisplayCount, VkDisplayKHR* pDisplays) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetDisplayPlaneSupportedDisplaysKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetDisplayPlaneSupportedDisplaysKHR>(physicalDevice, planeIndex, pDisplayCount, pDisplays);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDisplayModePropertiesKHR(VkPhysicalDevice physicalDevice, VkDisplayKHR display, uint32_t* pPropertyCount, VkDisplayModePropertiesKHR* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetDisplayModePropertiesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetDisplayModePropertiesKHR>(physicalDevice, display, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDisplayModeKHR(VkPhysicalDevice physicalDevice, VkDisplayKHR display, const VkDisplayModeCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDisplayModeKHR* pMode) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkCreateDisplayModeKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateDisplayModeKHR>(physicalDevice, display, pCreateInfo, pAllocator, pMode);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDisplayPlaneCapabilitiesKHR(VkPhysicalDevice physicalDevice, VkDisplayModeKHR mode, uint32_t planeIndex, VkDisplayPlaneCapabilitiesKHR* pCapabilities) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetDisplayPlaneCapabilitiesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetDisplayPlaneCapabilitiesKHR>(physicalDevice, mode, planeIndex, pCapabilities);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDisplayPlaneSurfaceKHR(VkInstance instance, const VkDisplaySurfaceCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateDisplayPlaneSurfaceKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateDisplayPlaneSurfaceKHR>(instance, pCreateInfo, pAllocator, pSurface);
}
#if defined(VK_USE_PLATFORM_XLIB_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateXlibSurfaceKHR(VkInstance instance, const VkXlibSurfaceCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateXlibSurfaceKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateXlibSurfaceKHR>(instance, pCreateInfo, pAllocator, pSurface);
}
VKAPI_ATTR VkBool32 VKAPI_CALL vkGetPhysicalDeviceXlibPresentationSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, Display* dpy, VisualID visualID) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceXlibPresentationSupportKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceXlibPresentationSupportKHR>(physicalDevice, queueFamilyIndex, dpy, visualID);
}
#endif  // VK_USE_PLATFORM_XLIB_KHR
#if defined(VK_USE_PLATFORM_XCB_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateXcbSurfaceKHR(VkInstance instance, const VkXcbSurfaceCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateXcbSurfaceKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateXcbSurfaceKHR>(instance, pCreateInfo, pAllocator, pSurface);
}
VKAPI_ATTR VkBool32 VKAPI_CALL vkGetPhysicalDeviceXcbPresentationSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, xcb_connection_t* connection, xcb_visualid_t visual_id) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceXcbPresentationSupportKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceXcbPresentationSupportKHR>(physicalDevice, queueFamilyIndex, connection, visual_id);
}
#endif  // VK_USE_PLATFORM_XCB_KHR
#if defined(VK_USE_PLATFORM_WAYLAND_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateWaylandSurfaceKHR(VkInstance instance, const VkWaylandSurfaceCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateWaylandSurfaceKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateWaylandSurfaceKHR>(instance, pCreateInfo, pAllocator, pSurface);
}
VKAPI_ATTR VkBool32 VKAPI_CALL vkGetPhysicalDeviceWaylandPresentationSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, struct wl_display* display) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceWaylandPresentationSupportKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceWaylandPresentationSupportKHR>(physicalDevice, queueFamilyIndex, display);
}
#endif  // VK_USE_PLATFORM_WAYLAND_KHR
#if defined(VK_USE_PLATFORM_ANDROID_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateAndroidSurfaceKHR(VkInstance instance, const VkAndroidSurfaceCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateAndroidSurfaceKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateAndroidSurfaceKHR>(instance, pCreateInfo, pAllocator, pSurface);
}
#endif  // VK_USE_PLATFORM_ANDROID_KHR
#if defined(VK_USE_PLATFORM_WIN32_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateWin32SurfaceKHR(VkInstance instance, const VkWin32SurfaceCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateWin32SurfaceKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateWin32SurfaceKHR>(instance, pCreateInfo, pAllocator, pSurface);
}
VKAPI_ATTR VkBool32 VKAPI_CALL vkGetPhysicalDeviceWin32PresentationSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceWin32PresentationSupportKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceWin32PresentationSupportKHR>(physicalDevice, queueFamilyIndex);
}
#endif  // VK_USE_PLATFORM_WIN32_KHR
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceVideoCapabilitiesKHR(VkPhysicalDevice physicalDevice, const VkVideoProfileInfoKHR* pVideoProfile, VkVideoCapabilitiesKHR* pCapabilities) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceVideoCapabilitiesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceVideoCapabilitiesKHR>(physicalDevice, pVideoProfile, pCapabilities);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceVideoFormatPropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceVideoFormatInfoKHR* pVideoFormatInfo, uint32_t* pVideoFormatPropertyCount, VkVideoFormatPropertiesKHR* pVideoFormatProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceVideoFormatPropertiesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceVideoFormatPropertiesKHR>(physicalDevice, pVideoFormatInfo, pVideoFormatPropertyCount, pVideoFormatProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFeatures2KHR(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures2* pFeatures) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceFeatures2KHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceFeatures2KHR>(physicalDevice, pFeatures);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceProperties2KHR(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties2* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceProperties2KHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceProperties2KHR>(physicalDevice, pProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFormatProperties2KHR(VkPhysicalDevice physicalDevice, VkFormat format, VkFormatProperties2* pFormatProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceFormatProperties2KHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceFormatProperties2KHR>(physicalDevice, format, pFormatProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceImageFormatProperties2KHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceImageFormatInfo2* pImageFormatInfo, VkImageFormatProperties2* pImageFormatProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceImageFormatProperties2KHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceImageFormatProperties2KHR>(physicalDevice, pImageFormatInfo, pImageFormatProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyProperties2KHR(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties2* pQueueFamilyProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceQueueFamilyProperties2KHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceQueueFamilyProperties2KHR>(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties2KHR(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties2* pMemoryProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceMemoryProperties2KHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceMemoryProperties2KHR>(physicalDevice, pMemoryProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceSparseImageFormatProperties2KHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSparseImageFormatInfo2* pFormatInfo, uint32_t* pPropertyCount, VkSparseImageFormatProperties2* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSparseImageFormatProperties2KHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSparseImageFormatProperties2KHR>(physicalDevice, pFormatInfo, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDeviceGroupsKHR(VkInstance instance, uint32_t* pPhysicalDeviceGroupCount, VkPhysicalDeviceGroupProperties* pPhysicalDeviceGroupProperties) {
    Timer timer(CPUTimingCategory::VkInstance, "vkEnumeratePhysicalDeviceGroupsKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::EnumeratePhysicalDeviceGroupsKHR>(instance, pPhysicalDeviceGroupCount, pPhysicalDeviceGroupProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceExternalBufferPropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalBufferInfo* pExternalBufferInfo, VkExternalBufferProperties* pExternalBufferProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceExternalBufferPropertiesKHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceExternalBufferPropertiesKHR>(physicalDevice, pExternalBufferInfo, pExternalBufferProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceExternalSemaphorePropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalSemaphoreInfo* pExternalSemaphoreInfo, VkExternalSemaphoreProperties* pExternalSemaphoreProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceExternalSemaphorePropertiesKHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceExternalSemaphorePropertiesKHR>(physicalDevice, pExternalSemaphoreInfo, pExternalSemaphoreProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceExternalFencePropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalFenceInfo* pExternalFenceInfo, VkExternalFenceProperties* pExternalFenceProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceExternalFencePropertiesKHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceExternalFencePropertiesKHR>(physicalDevice, pExternalFenceInfo, pExternalFenceProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, uint32_t* pCounterCount, VkPerformanceCounterKHR* pCounters, VkPerformanceCounterDescriptionKHR* pCounterDescriptions) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::EnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR>(physicalDevice, queueFamilyIndex, pCounterCount, pCounters, pCounterDescriptions);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR(VkPhysicalDevice physicalDevice, const VkQueryPoolPerformanceCreateInfoKHR* pPerformanceQueryCreateInfo, uint32_t* pNumPasses) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR>(physicalDevice, pPerformanceQueryCreateInfo, pNumPasses);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceCapabilities2KHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR* pSurfaceInfo, VkSurfaceCapabilities2KHR* pSurfaceCapabilities) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSurfaceCapabilities2KHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSurfaceCapabilities2KHR>(physicalDevice, pSurfaceInfo, pSurfaceCapabilities);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceFormats2KHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR* pSurfaceInfo, uint32_t* pSurfaceFormatCount, VkSurfaceFormat2KHR* pSurfaceFormats) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSurfaceFormats2KHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSurfaceFormats2KHR>(physicalDevice, pSurfaceInfo, pSurfaceFormatCount, pSurfaceFormats);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceDisplayProperties2KHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayProperties2KHR* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceDisplayProperties2KHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceDisplayProperties2KHR>(physicalDevice, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceDisplayPlaneProperties2KHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkDisplayPlaneProperties2KHR* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceDisplayPlaneProperties2KHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceDisplayPlaneProperties2KHR>(physicalDevice, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDisplayModeProperties2KHR(VkPhysicalDevice physicalDevice, VkDisplayKHR display, uint32_t* pPropertyCount, VkDisplayModeProperties2KHR* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetDisplayModeProperties2KHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetDisplayModeProperties2KHR>(physicalDevice, display, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDisplayPlaneCapabilities2KHR(VkPhysicalDevice physicalDevice, const VkDisplayPlaneInfo2KHR* pDisplayPlaneInfo, VkDisplayPlaneCapabilities2KHR* pCapabilities) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetDisplayPlaneCapabilities2KHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetDisplayPlaneCapabilities2KHR>(physicalDevice, pDisplayPlaneInfo, pCapabilities);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceFragmentShadingRatesKHR(VkPhysicalDevice physicalDevice, uint32_t* pFragmentShadingRateCount, VkPhysicalDeviceFragmentShadingRateKHR* pFragmentShadingRates) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceFragmentShadingRatesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceFragmentShadingRatesKHR>(physicalDevice, pFragmentShadingRateCount, pFragmentShadingRates);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceVideoEncodeQualityLevelInfoKHR* pQualityLevelInfo, VkVideoEncodeQualityLevelPropertiesKHR* pQualityLevelProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR>(physicalDevice, pQualityLevelInfo, pQualityLevelProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkCooperativeMatrixPropertiesKHR* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceCooperativeMatrixPropertiesKHR>(physicalDevice, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceCalibrateableTimeDomainsKHR(VkPhysicalDevice physicalDevice, uint32_t* pTimeDomainCount, VkTimeDomainKHR* pTimeDomains) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceCalibrateableTimeDomainsKHR");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceCalibrateableTimeDomainsKHR>(physicalDevice, pTimeDomainCount, pTimeDomains);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDebugReportCallbackEXT(VkInstance instance, const VkDebugReportCallbackCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugReportCallbackEXT* pCallback) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateDebugReportCallbackEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateDebugReportCallbackEXT>(instance, pCreateInfo, pAllocator, pCallback);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyDebugReportCallbackEXT(VkInstance instance, VkDebugReportCallbackEXT callback, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkInstance, "vkDestroyDebugReportCallbackEXT");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::DestroyDebugReportCallbackEXT>(instance, callback, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkDebugReportMessageEXT(VkInstance instance, VkDebugReportFlagsEXT flags, VkDebugReportObjectTypeEXT objectType, uint64_t object, size_t location, int32_t messageCode, const char* pLayerPrefix, const char* pMessage) {
    Timer timer(CPUTimingCategory::VkInstance, "vkDebugReportMessageEXT");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::DebugReportMessageEXT>(instance, flags, objectType, object, location, messageCode, pLayerPrefix, pMessage);
}
#if defined(VK_USE_PLATFORM_GGP)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateStreamDescriptorSurfaceGGP(VkInstance instance, const VkStreamDescriptorSurfaceCreateInfoGGP* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateStreamDescriptorSurfaceGGP");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateStreamDescriptorSurfaceGGP>(instance, pCreateInfo, pAllocator, pSurface);
}
#endif  // VK_USE_PLATFORM_GGP
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceExternalImageFormatPropertiesNV(VkPhysicalDevice physicalDevice, VkFormat format, VkImageType type, VkImageTiling tiling, VkImageUsageFlags usage, VkImageCreateFlags flags, VkExternalMemoryHandleTypeFlagsNV externalHandleType, VkExternalImageFormatPropertiesNV* pExternalImageFormatProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceExternalImageFormatPropertiesNV");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceExternalImageFormatPropertiesNV>(physicalDevice, format, type, tiling, usage, flags, externalHandleType, pExternalImageFormatProperties);
}
#if defined(VK_USE_PLATFORM_VI_NN)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateViSurfaceNN(VkInstance instance, const VkViSurfaceCreateInfoNN* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateViSurfaceNN");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateViSurfaceNN>(instance, pCreateInfo, pAllocator, pSurface);
}
#endif  // VK_USE_PLATFORM_VI_NN
VKAPI_ATTR VkResult VKAPI_CALL vkReleaseDisplayEXT(VkPhysicalDevice physicalDevice, VkDisplayKHR display) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkReleaseDisplayEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::ReleaseDisplayEXT>(physicalDevice, display);
}
#if defined(VK_USE_PLATFORM_XLIB_XRANDR_EXT)
VKAPI_ATTR VkResult VKAPI_CALL vkAcquireXlibDisplayEXT(VkPhysicalDevice physicalDevice, Display* dpy, VkDisplayKHR display) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkAcquireXlibDisplayEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::AcquireXlibDisplayEXT>(physicalDevice, dpy, display);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetRandROutputDisplayEXT(VkPhysicalDevice physicalDevice, Display* dpy, RROutput rrOutput, VkDisplayKHR* pDisplay) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetRandROutputDisplayEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetRandROutputDisplayEXT>(physicalDevice, dpy, rrOutput, pDisplay);
}
#endif  // VK_USE_PLATFORM_XLIB_XRANDR_EXT
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceCapabilities2EXT(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkSurfaceCapabilities2EXT* pSurfaceCapabilities) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSurfaceCapabilities2EXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSurfaceCapabilities2EXT>(physicalDevice, surface, pSurfaceCapabilities);
}
#if defined(VK_USE_PLATFORM_IOS_MVK)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateIOSSurfaceMVK(VkInstance instance, const VkIOSSurfaceCreateInfoMVK* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateIOSSurfaceMVK");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateIOSSurfaceMVK>(instance, pCreateInfo, pAllocator, pSurface);
}
#endif  // VK_USE_PLATFORM_IOS_MVK
#if defined(VK_USE_PLATFORM_MACOS_MVK)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateMacOSSurfaceMVK(VkInstance instance, const VkMacOSSurfaceCreateInfoMVK* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateMacOSSurfaceMVK");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateMacOSSurfaceMVK>(instance, pCreateInfo, pAllocator, pSurface);
}
#endif  // VK_USE_PLATFORM_MACOS_MVK
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugUtilsMessengerEXT* pMessenger) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateDebugUtilsMessengerEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateDebugUtilsMessengerEXT>(instance, pCreateInfo, pAllocator, pMessenger);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT messenger, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkInstance, "vkDestroyDebugUtilsMessengerEXT");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::DestroyDebugUtilsMessengerEXT>(instance, messenger, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkSubmitDebugUtilsMessageEXT(VkInstance instance, VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageTypes, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) {
    Timer timer(CPUTimingCategory::VkInstance, "vkSubmitDebugUtilsMessageEXT");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::SubmitDebugUtilsMessageEXT>(instance, messageSeverity, messageTypes, pCallbackData);
}
VKAPI_ATTR VkDeviceSize VKAPI_CALL vkGetPhysicalDeviceDescriptorSizeEXT(VkPhysicalDevice physicalDevice, VkDescriptorType descriptorType) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceDescriptorSizeEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceDescriptorSizeEXT>(physicalDevice, descriptorType);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceMultisamplePropertiesEXT(VkPhysicalDevice physicalDevice, VkSampleCountFlagBits samples, VkMultisamplePropertiesEXT* pMultisampleProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceMultisamplePropertiesEXT");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceMultisamplePropertiesEXT>(physicalDevice, samples, pMultisampleProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceCalibrateableTimeDomainsEXT(VkPhysicalDevice physicalDevice, uint32_t* pTimeDomainCount, VkTimeDomainKHR* pTimeDomains) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceCalibrateableTimeDomainsEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceCalibrateableTimeDomainsEXT>(physicalDevice, pTimeDomainCount, pTimeDomains);
}
#if defined(VK_USE_PLATFORM_FUCHSIA)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateImagePipeSurfaceFUCHSIA(VkInstance instance, const VkImagePipeSurfaceCreateInfoFUCHSIA* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateImagePipeSurfaceFUCHSIA");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateImagePipeSurfaceFUCHSIA>(instance, pCreateInfo, pAllocator, pSurface);
}
#endif  // VK_USE_PLATFORM_FUCHSIA
#if defined(VK_USE_PLATFORM_METAL_EXT)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateMetalSurfaceEXT(VkInstance instance, const VkMetalSurfaceCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateMetalSurfaceEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateMetalSurfaceEXT>(instance, pCreateInfo, pAllocator, pSurface);
}
#endif  // VK_USE_PLATFORM_METAL_EXT
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceCooperativeMatrixPropertiesNV(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkCooperativeMatrixPropertiesNV* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceCooperativeMatrixPropertiesNV");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceCooperativeMatrixPropertiesNV>(physicalDevice, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV(VkPhysicalDevice physicalDevice, uint32_t* pCombinationCount, VkFramebufferMixedSamplesCombinationNV* pCombinations) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV>(physicalDevice, pCombinationCount, pCombinations);
}
#if defined(VK_USE_PLATFORM_WIN32_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfacePresentModes2EXT(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceSurfaceInfo2KHR* pSurfaceInfo, uint32_t* pPresentModeCount, VkPresentModeKHR* pPresentModes) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceSurfacePresentModes2EXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceSurfacePresentModes2EXT>(physicalDevice, pSurfaceInfo, pPresentModeCount, pPresentModes);
}
#endif  // VK_USE_PLATFORM_WIN32_KHR
VKAPI_ATTR VkResult VKAPI_CALL vkCreateHeadlessSurfaceEXT(VkInstance instance, const VkHeadlessSurfaceCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateHeadlessSurfaceEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateHeadlessSurfaceEXT>(instance, pCreateInfo, pAllocator, pSurface);
}
VKAPI_ATTR VkResult VKAPI_CALL vkAcquireDrmDisplayEXT(VkPhysicalDevice physicalDevice, int32_t drmFd, VkDisplayKHR display) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkAcquireDrmDisplayEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::AcquireDrmDisplayEXT>(physicalDevice, drmFd, display);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDrmDisplayEXT(VkPhysicalDevice physicalDevice, int32_t drmFd, uint32_t connectorId, VkDisplayKHR* display) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetDrmDisplayEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetDrmDisplayEXT>(physicalDevice, drmFd, connectorId, display);
}
#if defined(VK_USE_PLATFORM_WIN32_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkAcquireWinrtDisplayNV(VkPhysicalDevice physicalDevice, VkDisplayKHR display) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkAcquireWinrtDisplayNV");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::AcquireWinrtDisplayNV>(physicalDevice, display);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetWinrtDisplayNV(VkPhysicalDevice physicalDevice, uint32_t deviceRelativeId, VkDisplayKHR* pDisplay) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetWinrtDisplayNV");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetWinrtDisplayNV>(physicalDevice, deviceRelativeId, pDisplay);
}
#endif  // VK_USE_PLATFORM_WIN32_KHR
#if defined(VK_USE_PLATFORM_DIRECTFB_EXT)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDirectFBSurfaceEXT(VkInstance instance, const VkDirectFBSurfaceCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateDirectFBSurfaceEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateDirectFBSurfaceEXT>(instance, pCreateInfo, pAllocator, pSurface);
}
VKAPI_ATTR VkBool32 VKAPI_CALL vkGetPhysicalDeviceDirectFBPresentationSupportEXT(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, IDirectFB* dfb) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceDirectFBPresentationSupportEXT");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceDirectFBPresentationSupportEXT>(physicalDevice, queueFamilyIndex, dfb);
}
#endif  // VK_USE_PLATFORM_DIRECTFB_EXT
#if defined(VK_USE_PLATFORM_SCREEN_QNX)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateScreenSurfaceQNX(VkInstance instance, const VkScreenSurfaceCreateInfoQNX* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateScreenSurfaceQNX");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateScreenSurfaceQNX>(instance, pCreateInfo, pAllocator, pSurface);
}
VKAPI_ATTR VkBool32 VKAPI_CALL vkGetPhysicalDeviceScreenPresentationSupportQNX(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, struct _screen_window* window) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceScreenPresentationSupportQNX");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceScreenPresentationSupportQNX>(physicalDevice, queueFamilyIndex, window);
}
#endif  // VK_USE_PLATFORM_SCREEN_QNX
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceExternalTensorPropertiesARM(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceExternalTensorInfoARM* pExternalTensorInfo, VkExternalTensorPropertiesARM* pExternalTensorProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceExternalTensorPropertiesARM");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceExternalTensorPropertiesARM>(physicalDevice, pExternalTensorInfo, pExternalTensorProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceOpticalFlowImageFormatsNV(VkPhysicalDevice physicalDevice, const VkOpticalFlowImageFormatInfoNV* pOpticalFlowImageFormatInfo, uint32_t* pFormatCount, VkOpticalFlowImageFormatPropertiesNV* pImageFormatProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceOpticalFlowImageFormatsNV");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceOpticalFlowImageFormatsNV>(physicalDevice, pOpticalFlowImageFormatInfo, pFormatCount, pImageFormatProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceCooperativeVectorPropertiesNV(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkCooperativeVectorPropertiesNV* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceCooperativeVectorPropertiesNV");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceCooperativeVectorPropertiesNV>(physicalDevice, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, uint32_t* pQueueFamilyDataGraphPropertyCount, VkQueueFamilyDataGraphPropertiesARM* pQueueFamilyDataGraphProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceQueueFamilyDataGraphPropertiesARM>(physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphPropertyCount, pQueueFamilyDataGraphProperties);
}
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM(VkPhysicalDevice physicalDevice, const VkPhysicalDeviceQueueFamilyDataGraphProcessingEngineInfoARM* pQueueFamilyDataGraphProcessingEngineInfo, VkQueueFamilyDataGraphProcessingEnginePropertiesARM* pQueueFamilyDataGraphProcessingEngineProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM");
    layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM>(physicalDevice, pQueueFamilyDataGraphProcessingEngineInfo, pQueueFamilyDataGraphProcessingEngineProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, const VkQueueFamilyDataGraphPropertiesARM* pQueueFamilyDataGraphProperties, VkBaseOutStructure* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM>(physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphProperties, pProperties);
}
#if defined(VK_USE_PLATFORM_OHOS)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateSurfaceOHOS(VkInstance instance, const VkSurfaceCreateInfoOHOS* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateSurfaceOHOS");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateSurfaceOHOS>(instance, pCreateInfo, pAllocator, pSurface);
}
#endif  // VK_USE_PLATFORM_OHOS
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV(VkPhysicalDevice physicalDevice, uint32_t* pPropertyCount, VkCooperativeMatrixFlexibleDimensionsPropertiesNV* pProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV>(physicalDevice, pPropertyCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, uint32_t* pCounterCount, VkPerformanceCounterARM* pCounters, VkPerformanceCounterDescriptionARM* pCounterDescriptions) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::EnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM>(physicalDevice, queueFamilyIndex, pCounterCount, pCounters, pCounterDescriptions);
}
VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDeviceShaderInstrumentationMetricsARM(VkPhysicalDevice physicalDevice, uint32_t* pDescriptionCount, VkShaderInstrumentationMetricDescriptionARM* pDescriptions) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkEnumeratePhysicalDeviceShaderInstrumentationMetricsARM");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::EnumeratePhysicalDeviceShaderInstrumentationMetricsARM>(physicalDevice, pDescriptionCount, pDescriptions);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, const VkQueueFamilyDataGraphPropertiesARM* pQueueFamilyDataGraphProperties, const VkDataGraphOpticalFlowImageFormatInfoARM* pOpticalFlowImageFormatInfo, uint32_t* pFormatCount, VkDataGraphOpticalFlowImageFormatPropertiesARM* pImageFormatProperties) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM>(physicalDevice, queueFamilyIndex, pQueueFamilyDataGraphProperties, pOpticalFlowImageFormatInfo, pFormatCount, pImageFormatProperties);
}
#if defined(VK_USE_PLATFORM_UBM_SEC)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateUbmSurfaceSEC(VkInstance instance, const VkUbmSurfaceCreateInfoSEC* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSurfaceKHR* pSurface) {
    Timer timer(CPUTimingCategory::VkInstance, "vkCreateUbmSurfaceSEC");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::CreateUbmSurfaceSEC>(instance, pCreateInfo, pAllocator, pSurface);
}
VKAPI_ATTR VkBool32 VKAPI_CALL vkGetPhysicalDeviceUbmPresentationSupportSEC(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, struct ubm_device* device) {
    Timer timer(CPUTimingCategory::VkPhysicalDevice, "vkGetPhysicalDeviceUbmPresentationSupportSEC");
    return layersvt::DispatchDownstream<&VkuInstanceDispatchTable::GetPhysicalDeviceUbmPresentationSupportSEC>(physicalDevice, queueFamilyIndex, device);
}
#endif  // VK_USE_PLATFORM_UBM_SEC

// Autogen device functions

VKAPI_ATTR void VKAPI_CALL vkGetDeviceQueue(VkDevice device, uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue* pQueue) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceQueue");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceQueue>(device, queueFamilyIndex, queueIndex, pQueue);
}
VKAPI_ATTR VkResult VKAPI_CALL vkQueueSubmit(VkQueue queue, uint32_t submitCount, const VkSubmitInfo* pSubmits, VkFence fence) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueSubmit");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueSubmit>(queue, submitCount, pSubmits, fence);
}
VKAPI_ATTR VkResult VKAPI_CALL vkQueueWaitIdle(VkQueue queue) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueWaitIdle");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueWaitIdle>(queue);
}
VKAPI_ATTR VkResult VKAPI_CALL vkDeviceWaitIdle(VkDevice device) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDeviceWaitIdle");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DeviceWaitIdle>(device);
}
VKAPI_ATTR VkResult VKAPI_CALL vkAllocateMemory(VkDevice device, const VkMemoryAllocateInfo* pAllocateInfo, const VkAllocationCallbacks* pAllocator, VkDeviceMemory* pMemory) {
    Timer timer(CPUTimingCategory::VkDevice, "vkAllocateMemory");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::AllocateMemory>(device, pAllocateInfo, pAllocator, pMemory);
}
VKAPI_ATTR void VKAPI_CALL vkFreeMemory(VkDevice device, VkDeviceMemory memory, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkFreeMemory");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::FreeMemory>(device, memory, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkMapMemory(VkDevice device, VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize size, VkMemoryMapFlags flags, void** ppData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkMapMemory");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::MapMemory>(device, memory, offset, size, flags, ppData);
}
VKAPI_ATTR void VKAPI_CALL vkUnmapMemory(VkDevice device, VkDeviceMemory memory) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUnmapMemory");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UnmapMemory>(device, memory);
}
VKAPI_ATTR VkResult VKAPI_CALL vkFlushMappedMemoryRanges(VkDevice device, uint32_t memoryRangeCount, const VkMappedMemoryRange* pMemoryRanges) {
    Timer timer(CPUTimingCategory::VkDevice, "vkFlushMappedMemoryRanges");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::FlushMappedMemoryRanges>(device, memoryRangeCount, pMemoryRanges);
}
VKAPI_ATTR VkResult VKAPI_CALL vkInvalidateMappedMemoryRanges(VkDevice device, uint32_t memoryRangeCount, const VkMappedMemoryRange* pMemoryRanges) {
    Timer timer(CPUTimingCategory::VkDevice, "vkInvalidateMappedMemoryRanges");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::InvalidateMappedMemoryRanges>(device, memoryRangeCount, pMemoryRanges);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceMemoryCommitment(VkDevice device, VkDeviceMemory memory, VkDeviceSize* pCommittedMemoryInBytes) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceMemoryCommitment");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceMemoryCommitment>(device, memory, pCommittedMemoryInBytes);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory(VkDevice device, VkBuffer buffer, VkDeviceMemory memory, VkDeviceSize memoryOffset) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindBufferMemory");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindBufferMemory>(device, buffer, memory, memoryOffset);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindImageMemory(VkDevice device, VkImage image, VkDeviceMemory memory, VkDeviceSize memoryOffset) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindImageMemory");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindImageMemory>(device, image, memory, memoryOffset);
}
VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements(VkDevice device, VkBuffer buffer, VkMemoryRequirements* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetBufferMemoryRequirements");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetBufferMemoryRequirements>(device, buffer, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetImageMemoryRequirements(VkDevice device, VkImage image, VkMemoryRequirements* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageMemoryRequirements");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageMemoryRequirements>(device, image, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetImageSparseMemoryRequirements(VkDevice device, VkImage image, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements* pSparseMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageSparseMemoryRequirements");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageSparseMemoryRequirements>(device, image, pSparseMemoryRequirementCount, pSparseMemoryRequirements);
}
VKAPI_ATTR VkResult VKAPI_CALL vkQueueBindSparse(VkQueue queue, uint32_t bindInfoCount, const VkBindSparseInfo* pBindInfo, VkFence fence) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueBindSparse");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueBindSparse>(queue, bindInfoCount, pBindInfo, fence);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateFence(VkDevice device, const VkFenceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFence* pFence) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateFence");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateFence>(device, pCreateInfo, pAllocator, pFence);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyFence(VkDevice device, VkFence fence, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyFence");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyFence>(device, fence, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkResetFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences) {
    Timer timer(CPUTimingCategory::VkDevice, "vkResetFences");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ResetFences>(device, fenceCount, pFences);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetFenceStatus(VkDevice device, VkFence fence) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetFenceStatus");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetFenceStatus>(device, fence);
}
VKAPI_ATTR VkResult VKAPI_CALL vkWaitForFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences, VkBool32 waitAll, uint64_t timeout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkWaitForFences");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::WaitForFences>(device, fenceCount, pFences, waitAll, timeout);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateSemaphore(VkDevice device, const VkSemaphoreCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSemaphore* pSemaphore) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateSemaphore");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateSemaphore>(device, pCreateInfo, pAllocator, pSemaphore);
}
VKAPI_ATTR void VKAPI_CALL vkDestroySemaphore(VkDevice device, VkSemaphore semaphore, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroySemaphore");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroySemaphore>(device, semaphore, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateQueryPool(VkDevice device, const VkQueryPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkQueryPool* pQueryPool) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateQueryPool");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateQueryPool>(device, pCreateInfo, pAllocator, pQueryPool);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyQueryPool(VkDevice device, VkQueryPool queryPool, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyQueryPool");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyQueryPool>(device, queryPool, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetQueryPoolResults(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, size_t dataSize, void* pData, VkDeviceSize stride, VkQueryResultFlags flags) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetQueryPoolResults");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetQueryPoolResults>(device, queryPool, firstQuery, queryCount, dataSize, pData, stride, flags);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateBuffer(VkDevice device, const VkBufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBuffer* pBuffer) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateBuffer");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateBuffer>(device, pCreateInfo, pAllocator, pBuffer);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyBuffer(VkDevice device, VkBuffer buffer, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyBuffer");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyBuffer>(device, buffer, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateImage(VkDevice device, const VkImageCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImage* pImage) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateImage");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateImage>(device, pCreateInfo, pAllocator, pImage);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyImage(VkDevice device, VkImage image, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyImage");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyImage>(device, image, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkGetImageSubresourceLayout(VkDevice device, VkImage image, const VkImageSubresource* pSubresource, VkSubresourceLayout* pLayout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageSubresourceLayout");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageSubresourceLayout>(device, image, pSubresource, pLayout);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateImageView(VkDevice device, const VkImageViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImageView* pView) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateImageView");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateImageView>(device, pCreateInfo, pAllocator, pView);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyImageView(VkDevice device, VkImageView imageView, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyImageView");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyImageView>(device, imageView, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateCommandPool(VkDevice device, const VkCommandPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCommandPool* pCommandPool) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateCommandPool");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateCommandPool>(device, pCreateInfo, pAllocator, pCommandPool);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyCommandPool(VkDevice device, VkCommandPool commandPool, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyCommandPool");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyCommandPool>(device, commandPool, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkResetCommandPool(VkDevice device, VkCommandPool commandPool, VkCommandPoolResetFlags flags) {
    Timer timer(CPUTimingCategory::VkDevice, "vkResetCommandPool");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ResetCommandPool>(device, commandPool, flags);
}
VKAPI_ATTR VkResult VKAPI_CALL vkAllocateCommandBuffers(VkDevice device, const VkCommandBufferAllocateInfo* pAllocateInfo, VkCommandBuffer* pCommandBuffers) {
    Timer timer(CPUTimingCategory::VkDevice, "vkAllocateCommandBuffers");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::AllocateCommandBuffers>(device, pAllocateInfo, pCommandBuffers);
}
VKAPI_ATTR void VKAPI_CALL vkFreeCommandBuffers(VkDevice device, VkCommandPool commandPool, uint32_t commandBufferCount, const VkCommandBuffer* pCommandBuffers) {
    Timer timer(CPUTimingCategory::VkDevice, "vkFreeCommandBuffers");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::FreeCommandBuffers>(device, commandPool, commandBufferCount, pCommandBuffers);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBeginCommandBuffer(VkCommandBuffer commandBuffer, const VkCommandBufferBeginInfo* pBeginInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkBeginCommandBuffer");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BeginCommandBuffer>(commandBuffer, pBeginInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkEndCommandBuffer(VkCommandBuffer commandBuffer) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkEndCommandBuffer");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::EndCommandBuffer>(commandBuffer);
}
VKAPI_ATTR VkResult VKAPI_CALL vkResetCommandBuffer(VkCommandBuffer commandBuffer, VkCommandBufferResetFlags flags) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkResetCommandBuffer");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ResetCommandBuffer>(commandBuffer, flags);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyBuffer(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferCopy* pRegions) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyBuffer");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyBuffer>(commandBuffer, srcBuffer, dstBuffer, regionCount, pRegions);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageCopy* pRegions) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyImage");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyImage>(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyBufferToImage(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkBufferImageCopy* pRegions) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyBufferToImage");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyBufferToImage>(commandBuffer, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyImageToBuffer(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferImageCopy* pRegions) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyImageToBuffer");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyImageToBuffer>(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions);
}
VKAPI_ATTR void VKAPI_CALL vkCmdUpdateBuffer(VkCommandBuffer commandBuffer, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize dataSize, const void* pData) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdUpdateBuffer");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdUpdateBuffer>(commandBuffer, dstBuffer, dstOffset, dataSize, pData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdFillBuffer(VkCommandBuffer commandBuffer, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize size, uint32_t data) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdFillBuffer");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdFillBuffer>(commandBuffer, dstBuffer, dstOffset, size, data);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPipelineBarrier(VkCommandBuffer commandBuffer, VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask, VkDependencyFlags dependencyFlags, uint32_t memoryBarrierCount, const VkMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const VkBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier* pImageMemoryBarriers) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPipelineBarrier");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPipelineBarrier>(commandBuffer, srcStageMask, dstStageMask, dependencyFlags, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginQuery(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query, VkQueryControlFlags flags) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginQuery");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginQuery>(commandBuffer, queryPool, query, flags);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndQuery(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndQuery");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndQuery>(commandBuffer, queryPool, query);
}
VKAPI_ATTR void VKAPI_CALL vkCmdResetQueryPool(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdResetQueryPool");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdResetQueryPool>(commandBuffer, queryPool, firstQuery, queryCount);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWriteTimestamp(VkCommandBuffer commandBuffer, VkPipelineStageFlagBits pipelineStage, VkQueryPool queryPool, uint32_t query) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWriteTimestamp");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWriteTimestamp>(commandBuffer, pipelineStage, queryPool, query);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyQueryPoolResults(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize stride, VkQueryResultFlags flags) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyQueryPoolResults");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyQueryPoolResults>(commandBuffer, queryPool, firstQuery, queryCount, dstBuffer, dstOffset, stride, flags);
}
VKAPI_ATTR void VKAPI_CALL vkCmdExecuteCommands(VkCommandBuffer commandBuffer, uint32_t commandBufferCount, const VkCommandBuffer* pCommandBuffers) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdExecuteCommands");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdExecuteCommands>(commandBuffer, commandBufferCount, pCommandBuffers);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateEvent(VkDevice device, const VkEventCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkEvent* pEvent) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateEvent");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateEvent>(device, pCreateInfo, pAllocator, pEvent);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyEvent(VkDevice device, VkEvent event, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyEvent");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyEvent>(device, event, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetEventStatus(VkDevice device, VkEvent event) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetEventStatus");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetEventStatus>(device, event);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSetEvent(VkDevice device, VkEvent event) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetEvent");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetEvent>(device, event);
}
VKAPI_ATTR VkResult VKAPI_CALL vkResetEvent(VkDevice device, VkEvent event) {
    Timer timer(CPUTimingCategory::VkDevice, "vkResetEvent");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ResetEvent>(device, event);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateBufferView(VkDevice device, const VkBufferViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBufferView* pView) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateBufferView");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateBufferView>(device, pCreateInfo, pAllocator, pView);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyBufferView(VkDevice device, VkBufferView bufferView, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyBufferView");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyBufferView>(device, bufferView, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateShaderModule(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderModule* pShaderModule) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateShaderModule");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateShaderModule>(device, pCreateInfo, pAllocator, pShaderModule);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyShaderModule(VkDevice device, VkShaderModule shaderModule, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyShaderModule");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyShaderModule>(device, shaderModule, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreatePipelineCache(VkDevice device, const VkPipelineCacheCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineCache* pPipelineCache) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreatePipelineCache");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreatePipelineCache>(device, pCreateInfo, pAllocator, pPipelineCache);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyPipelineCache(VkDevice device, VkPipelineCache pipelineCache, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyPipelineCache");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyPipelineCache>(device, pipelineCache, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPipelineCacheData(VkDevice device, VkPipelineCache pipelineCache, size_t* pDataSize, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPipelineCacheData");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPipelineCacheData>(device, pipelineCache, pDataSize, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkMergePipelineCaches(VkDevice device, VkPipelineCache dstCache, uint32_t srcCacheCount, const VkPipelineCache* pSrcCaches) {
    Timer timer(CPUTimingCategory::VkDevice, "vkMergePipelineCaches");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::MergePipelineCaches>(device, dstCache, srcCacheCount, pSrcCaches);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateComputePipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkComputePipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateComputePipelines");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateComputePipelines>(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyPipeline(VkDevice device, VkPipeline pipeline, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyPipeline");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyPipeline>(device, pipeline, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreatePipelineLayout(VkDevice device, const VkPipelineLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineLayout* pPipelineLayout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreatePipelineLayout");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreatePipelineLayout>(device, pCreateInfo, pAllocator, pPipelineLayout);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyPipelineLayout(VkDevice device, VkPipelineLayout pipelineLayout, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyPipelineLayout");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyPipelineLayout>(device, pipelineLayout, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateSampler(VkDevice device, const VkSamplerCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSampler* pSampler) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateSampler");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateSampler>(device, pCreateInfo, pAllocator, pSampler);
}
VKAPI_ATTR void VKAPI_CALL vkDestroySampler(VkDevice device, VkSampler sampler, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroySampler");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroySampler>(device, sampler, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorSetLayout(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorSetLayout* pSetLayout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateDescriptorSetLayout");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateDescriptorSetLayout>(device, pCreateInfo, pAllocator, pSetLayout);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorSetLayout(VkDevice device, VkDescriptorSetLayout descriptorSetLayout, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyDescriptorSetLayout");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyDescriptorSetLayout>(device, descriptorSetLayout, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorPool(VkDevice device, const VkDescriptorPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorPool* pDescriptorPool) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateDescriptorPool");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateDescriptorPool>(device, pCreateInfo, pAllocator, pDescriptorPool);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyDescriptorPool");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyDescriptorPool>(device, descriptorPool, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkResetDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, VkDescriptorPoolResetFlags flags) {
    Timer timer(CPUTimingCategory::VkDevice, "vkResetDescriptorPool");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ResetDescriptorPool>(device, descriptorPool, flags);
}
VKAPI_ATTR VkResult VKAPI_CALL vkAllocateDescriptorSets(VkDevice device, const VkDescriptorSetAllocateInfo* pAllocateInfo, VkDescriptorSet* pDescriptorSets) {
    Timer timer(CPUTimingCategory::VkDevice, "vkAllocateDescriptorSets");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::AllocateDescriptorSets>(device, pAllocateInfo, pDescriptorSets);
}
VKAPI_ATTR VkResult VKAPI_CALL vkFreeDescriptorSets(VkDevice device, VkDescriptorPool descriptorPool, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets) {
    Timer timer(CPUTimingCategory::VkDevice, "vkFreeDescriptorSets");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::FreeDescriptorSets>(device, descriptorPool, descriptorSetCount, pDescriptorSets);
}
VKAPI_ATTR void VKAPI_CALL vkUpdateDescriptorSets(VkDevice device, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites, uint32_t descriptorCopyCount, const VkCopyDescriptorSet* pDescriptorCopies) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUpdateDescriptorSets");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UpdateDescriptorSets>(device, descriptorWriteCount, pDescriptorWrites, descriptorCopyCount, pDescriptorCopies);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindPipeline(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindPipeline");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindPipeline>(commandBuffer, pipelineBindPoint, pipeline);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindDescriptorSets(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets, uint32_t dynamicOffsetCount, const uint32_t* pDynamicOffsets) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindDescriptorSets");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindDescriptorSets>(commandBuffer, pipelineBindPoint, layout, firstSet, descriptorSetCount, pDescriptorSets, dynamicOffsetCount, pDynamicOffsets);
}
VKAPI_ATTR void VKAPI_CALL vkCmdClearColorImage(VkCommandBuffer commandBuffer, VkImage image, VkImageLayout imageLayout, const VkClearColorValue* pColor, uint32_t rangeCount, const VkImageSubresourceRange* pRanges) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdClearColorImage");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdClearColorImage>(commandBuffer, image, imageLayout, pColor, rangeCount, pRanges);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDispatch(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDispatch");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDispatch>(commandBuffer, groupCountX, groupCountY, groupCountZ);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDispatchIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDispatchIndirect");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDispatchIndirect>(commandBuffer, buffer, offset);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetEvent(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags stageMask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetEvent");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetEvent>(commandBuffer, event, stageMask);
}
VKAPI_ATTR void VKAPI_CALL vkCmdResetEvent(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags stageMask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdResetEvent");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdResetEvent>(commandBuffer, event, stageMask);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWaitEvents(VkCommandBuffer commandBuffer, uint32_t eventCount, const VkEvent* pEvents, VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask, uint32_t memoryBarrierCount, const VkMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const VkBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier* pImageMemoryBarriers) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWaitEvents");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWaitEvents>(commandBuffer, eventCount, pEvents, srcStageMask, dstStageMask, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushConstants(VkCommandBuffer commandBuffer, VkPipelineLayout layout, VkShaderStageFlags stageFlags, uint32_t offset, uint32_t size, const void* pValues) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushConstants");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushConstants>(commandBuffer, layout, stageFlags, offset, size, pValues);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateGraphicsPipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkGraphicsPipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateGraphicsPipelines");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateGraphicsPipelines>(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateFramebuffer(VkDevice device, const VkFramebufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFramebuffer* pFramebuffer) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateFramebuffer");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateFramebuffer>(device, pCreateInfo, pAllocator, pFramebuffer);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyFramebuffer(VkDevice device, VkFramebuffer framebuffer, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyFramebuffer");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyFramebuffer>(device, framebuffer, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateRenderPass(VkDevice device, const VkRenderPassCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateRenderPass");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateRenderPass>(device, pCreateInfo, pAllocator, pRenderPass);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyRenderPass(VkDevice device, VkRenderPass renderPass, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyRenderPass");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyRenderPass>(device, renderPass, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkGetRenderAreaGranularity(VkDevice device, VkRenderPass renderPass, VkExtent2D* pGranularity) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetRenderAreaGranularity");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetRenderAreaGranularity>(device, renderPass, pGranularity);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetViewport(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewport* pViewports) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetViewport");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetViewport>(commandBuffer, firstViewport, viewportCount, pViewports);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetScissor(VkCommandBuffer commandBuffer, uint32_t firstScissor, uint32_t scissorCount, const VkRect2D* pScissors) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetScissor");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetScissor>(commandBuffer, firstScissor, scissorCount, pScissors);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetLineWidth(VkCommandBuffer commandBuffer, float lineWidth) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetLineWidth");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetLineWidth>(commandBuffer, lineWidth);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthBias(VkCommandBuffer commandBuffer, float depthBiasConstantFactor, float depthBiasClamp, float depthBiasSlopeFactor) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthBias");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthBias>(commandBuffer, depthBiasConstantFactor, depthBiasClamp, depthBiasSlopeFactor);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetBlendConstants(VkCommandBuffer commandBuffer, const float blendConstants[4]) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetBlendConstants");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetBlendConstants>(commandBuffer, blendConstants);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthBounds(VkCommandBuffer commandBuffer, float minDepthBounds, float maxDepthBounds) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthBounds");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthBounds>(commandBuffer, minDepthBounds, maxDepthBounds);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilCompareMask(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t compareMask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetStencilCompareMask");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetStencilCompareMask>(commandBuffer, faceMask, compareMask);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilWriteMask(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t writeMask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetStencilWriteMask");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetStencilWriteMask>(commandBuffer, faceMask, writeMask);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilReference(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, uint32_t reference) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetStencilReference");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetStencilReference>(commandBuffer, faceMask, reference);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindIndexBuffer(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkIndexType indexType) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindIndexBuffer");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindIndexBuffer>(commandBuffer, buffer, offset, indexType);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindVertexBuffers(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindVertexBuffers");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindVertexBuffers>(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDraw(VkCommandBuffer commandBuffer, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDraw");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDraw>(commandBuffer, vertexCount, instanceCount, firstVertex, firstInstance);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexed(VkCommandBuffer commandBuffer, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndexed");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndexed>(commandBuffer, indexCount, instanceCount, firstIndex, vertexOffset, firstInstance);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndirect");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndirect>(commandBuffer, buffer, offset, drawCount, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexedIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndexedIndirect");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndexedIndirect>(commandBuffer, buffer, offset, drawCount, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBlitImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageBlit* pRegions, VkFilter filter) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBlitImage");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBlitImage>(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions, filter);
}
VKAPI_ATTR void VKAPI_CALL vkCmdClearDepthStencilImage(VkCommandBuffer commandBuffer, VkImage image, VkImageLayout imageLayout, const VkClearDepthStencilValue* pDepthStencil, uint32_t rangeCount, const VkImageSubresourceRange* pRanges) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdClearDepthStencilImage");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdClearDepthStencilImage>(commandBuffer, image, imageLayout, pDepthStencil, rangeCount, pRanges);
}
VKAPI_ATTR void VKAPI_CALL vkCmdClearAttachments(VkCommandBuffer commandBuffer, uint32_t attachmentCount, const VkClearAttachment* pAttachments, uint32_t rectCount, const VkClearRect* pRects) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdClearAttachments");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdClearAttachments>(commandBuffer, attachmentCount, pAttachments, rectCount, pRects);
}
VKAPI_ATTR void VKAPI_CALL vkCmdResolveImage(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkImageResolve* pRegions) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdResolveImage");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdResolveImage>(commandBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout, regionCount, pRegions);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginRenderPass(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo* pRenderPassBegin, VkSubpassContents contents) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginRenderPass");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginRenderPass>(commandBuffer, pRenderPassBegin, contents);
}
VKAPI_ATTR void VKAPI_CALL vkCmdNextSubpass(VkCommandBuffer commandBuffer, VkSubpassContents contents) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdNextSubpass");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdNextSubpass>(commandBuffer, contents);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndRenderPass(VkCommandBuffer commandBuffer) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndRenderPass");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndRenderPass>(commandBuffer);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory2(VkDevice device, uint32_t bindInfoCount, const VkBindBufferMemoryInfo* pBindInfos) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindBufferMemory2");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindBufferMemory2>(device, bindInfoCount, pBindInfos);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindImageMemory2(VkDevice device, uint32_t bindInfoCount, const VkBindImageMemoryInfo* pBindInfos) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindImageMemory2");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindImageMemory2>(device, bindInfoCount, pBindInfos);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceGroupPeerMemoryFeatures(VkDevice device, uint32_t heapIndex, uint32_t localDeviceIndex, uint32_t remoteDeviceIndex, VkPeerMemoryFeatureFlags* pPeerMemoryFeatures) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceGroupPeerMemoryFeatures");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceGroupPeerMemoryFeatures>(device, heapIndex, localDeviceIndex, remoteDeviceIndex, pPeerMemoryFeatures);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDeviceMask(VkCommandBuffer commandBuffer, uint32_t deviceMask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDeviceMask");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDeviceMask>(commandBuffer, deviceMask);
}
VKAPI_ATTR void VKAPI_CALL vkGetImageMemoryRequirements2(VkDevice device, const VkImageMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageMemoryRequirements2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageMemoryRequirements2>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements2(VkDevice device, const VkBufferMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetBufferMemoryRequirements2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetBufferMemoryRequirements2>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetImageSparseMemoryRequirements2(VkDevice device, const VkImageSparseMemoryRequirementsInfo2* pInfo, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements2* pSparseMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageSparseMemoryRequirements2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageSparseMemoryRequirements2>(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkTrimCommandPool(VkDevice device, VkCommandPool commandPool, VkCommandPoolTrimFlags flags) {
    Timer timer(CPUTimingCategory::VkDevice, "vkTrimCommandPool");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::TrimCommandPool>(device, commandPool, flags);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceQueue2(VkDevice device, const VkDeviceQueueInfo2* pQueueInfo, VkQueue* pQueue) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceQueue2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceQueue2>(device, pQueueInfo, pQueue);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDispatchBase(VkCommandBuffer commandBuffer, uint32_t baseGroupX, uint32_t baseGroupY, uint32_t baseGroupZ, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDispatchBase");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDispatchBase>(commandBuffer, baseGroupX, baseGroupY, baseGroupZ, groupCountX, groupCountY, groupCountZ);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorUpdateTemplate(VkDevice device, const VkDescriptorUpdateTemplateCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorUpdateTemplate* pDescriptorUpdateTemplate) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateDescriptorUpdateTemplate");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateDescriptorUpdateTemplate>(device, pCreateInfo, pAllocator, pDescriptorUpdateTemplate);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorUpdateTemplate(VkDevice device, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyDescriptorUpdateTemplate");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyDescriptorUpdateTemplate>(device, descriptorUpdateTemplate, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkUpdateDescriptorSetWithTemplate(VkDevice device, VkDescriptorSet descriptorSet, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUpdateDescriptorSetWithTemplate");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UpdateDescriptorSetWithTemplate>(device, descriptorSet, descriptorUpdateTemplate, pData);
}
VKAPI_ATTR void VKAPI_CALL vkGetDescriptorSetLayoutSupport(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, VkDescriptorSetLayoutSupport* pSupport) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDescriptorSetLayoutSupport");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDescriptorSetLayoutSupport>(device, pCreateInfo, pSupport);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateSamplerYcbcrConversion(VkDevice device, const VkSamplerYcbcrConversionCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSamplerYcbcrConversion* pYcbcrConversion) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateSamplerYcbcrConversion");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateSamplerYcbcrConversion>(device, pCreateInfo, pAllocator, pYcbcrConversion);
}
VKAPI_ATTR void VKAPI_CALL vkDestroySamplerYcbcrConversion(VkDevice device, VkSamplerYcbcrConversion ycbcrConversion, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroySamplerYcbcrConversion");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroySamplerYcbcrConversion>(device, ycbcrConversion, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkResetQueryPool(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount) {
    Timer timer(CPUTimingCategory::VkDevice, "vkResetQueryPool");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ResetQueryPool>(device, queryPool, firstQuery, queryCount);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSemaphoreCounterValue(VkDevice device, VkSemaphore semaphore, uint64_t* pValue) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSemaphoreCounterValue");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSemaphoreCounterValue>(device, semaphore, pValue);
}
VKAPI_ATTR VkResult VKAPI_CALL vkWaitSemaphores(VkDevice device, const VkSemaphoreWaitInfo* pWaitInfo, uint64_t timeout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkWaitSemaphores");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::WaitSemaphores>(device, pWaitInfo, timeout);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSignalSemaphore(VkDevice device, const VkSemaphoreSignalInfo* pSignalInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSignalSemaphore");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SignalSemaphore>(device, pSignalInfo);
}
VKAPI_ATTR VkDeviceAddress VKAPI_CALL vkGetBufferDeviceAddress(VkDevice device, const VkBufferDeviceAddressInfo* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetBufferDeviceAddress");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetBufferDeviceAddress>(device, pInfo);
}
VKAPI_ATTR uint64_t VKAPI_CALL vkGetBufferOpaqueCaptureAddress(VkDevice device, const VkBufferDeviceAddressInfo* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetBufferOpaqueCaptureAddress");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetBufferOpaqueCaptureAddress>(device, pInfo);
}
VKAPI_ATTR uint64_t VKAPI_CALL vkGetDeviceMemoryOpaqueCaptureAddress(VkDevice device, const VkDeviceMemoryOpaqueCaptureAddressInfo* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceMemoryOpaqueCaptureAddress");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceMemoryOpaqueCaptureAddress>(device, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndirectCount(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndirectCount");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndirectCount>(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexedIndirectCount(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndexedIndirectCount");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndexedIndirectCount>(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateRenderPass2(VkDevice device, const VkRenderPassCreateInfo2* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateRenderPass2");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateRenderPass2>(device, pCreateInfo, pAllocator, pRenderPass);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginRenderPass2(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo* pRenderPassBegin, const VkSubpassBeginInfo* pSubpassBeginInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginRenderPass2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginRenderPass2>(commandBuffer, pRenderPassBegin, pSubpassBeginInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdNextSubpass2(VkCommandBuffer commandBuffer, const VkSubpassBeginInfo* pSubpassBeginInfo, const VkSubpassEndInfo* pSubpassEndInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdNextSubpass2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdNextSubpass2>(commandBuffer, pSubpassBeginInfo, pSubpassEndInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndRenderPass2(VkCommandBuffer commandBuffer, const VkSubpassEndInfo* pSubpassEndInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndRenderPass2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndRenderPass2>(commandBuffer, pSubpassEndInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreatePrivateDataSlot(VkDevice device, const VkPrivateDataSlotCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPrivateDataSlot* pPrivateDataSlot) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreatePrivateDataSlot");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreatePrivateDataSlot>(device, pCreateInfo, pAllocator, pPrivateDataSlot);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyPrivateDataSlot(VkDevice device, VkPrivateDataSlot privateDataSlot, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyPrivateDataSlot");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyPrivateDataSlot>(device, privateDataSlot, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSetPrivateData(VkDevice device, VkObjectType objectType, uint64_t objectHandle, VkPrivateDataSlot privateDataSlot, uint64_t data) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetPrivateData");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetPrivateData>(device, objectType, objectHandle, privateDataSlot, data);
}
VKAPI_ATTR void VKAPI_CALL vkGetPrivateData(VkDevice device, VkObjectType objectType, uint64_t objectHandle, VkPrivateDataSlot privateDataSlot, uint64_t* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPrivateData");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPrivateData>(device, objectType, objectHandle, privateDataSlot, pData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPipelineBarrier2(VkCommandBuffer commandBuffer, const VkDependencyInfo* pDependencyInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPipelineBarrier2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPipelineBarrier2>(commandBuffer, pDependencyInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWriteTimestamp2(VkCommandBuffer commandBuffer, VkPipelineStageFlags2 stage, VkQueryPool queryPool, uint32_t query) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWriteTimestamp2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWriteTimestamp2>(commandBuffer, stage, queryPool, query);
}
VKAPI_ATTR VkResult VKAPI_CALL vkQueueSubmit2(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2* pSubmits, VkFence fence) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueSubmit2");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueSubmit2>(queue, submitCount, pSubmits, fence);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyBuffer2(VkCommandBuffer commandBuffer, const VkCopyBufferInfo2* pCopyBufferInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyBuffer2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyBuffer2>(commandBuffer, pCopyBufferInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyImage2(VkCommandBuffer commandBuffer, const VkCopyImageInfo2* pCopyImageInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyImage2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyImage2>(commandBuffer, pCopyImageInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyBufferToImage2(VkCommandBuffer commandBuffer, const VkCopyBufferToImageInfo2* pCopyBufferToImageInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyBufferToImage2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyBufferToImage2>(commandBuffer, pCopyBufferToImageInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyImageToBuffer2(VkCommandBuffer commandBuffer, const VkCopyImageToBufferInfo2* pCopyImageToBufferInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyImageToBuffer2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyImageToBuffer2>(commandBuffer, pCopyImageToBufferInfo);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceBufferMemoryRequirements(VkDevice device, const VkDeviceBufferMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceBufferMemoryRequirements");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceBufferMemoryRequirements>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceImageMemoryRequirements(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceImageMemoryRequirements");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceImageMemoryRequirements>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceImageSparseMemoryRequirements(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements2* pSparseMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceImageSparseMemoryRequirements");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceImageSparseMemoryRequirements>(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetEvent2(VkCommandBuffer commandBuffer, VkEvent event, const VkDependencyInfo* pDependencyInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetEvent2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetEvent2>(commandBuffer, event, pDependencyInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdResetEvent2(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags2 stageMask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdResetEvent2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdResetEvent2>(commandBuffer, event, stageMask);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWaitEvents2(VkCommandBuffer commandBuffer, uint32_t eventCount, const VkEvent* pEvents, const VkDependencyInfo* pDependencyInfos) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWaitEvents2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWaitEvents2>(commandBuffer, eventCount, pEvents, pDependencyInfos);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBlitImage2(VkCommandBuffer commandBuffer, const VkBlitImageInfo2* pBlitImageInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBlitImage2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBlitImage2>(commandBuffer, pBlitImageInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdResolveImage2(VkCommandBuffer commandBuffer, const VkResolveImageInfo2* pResolveImageInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdResolveImage2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdResolveImage2>(commandBuffer, pResolveImageInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginRendering(VkCommandBuffer commandBuffer, const VkRenderingInfo* pRenderingInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginRendering");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginRendering>(commandBuffer, pRenderingInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndRendering(VkCommandBuffer commandBuffer) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndRendering");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndRendering>(commandBuffer);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetCullMode(VkCommandBuffer commandBuffer, VkCullModeFlags cullMode) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetCullMode");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetCullMode>(commandBuffer, cullMode);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetFrontFace(VkCommandBuffer commandBuffer, VkFrontFace frontFace) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetFrontFace");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetFrontFace>(commandBuffer, frontFace);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetPrimitiveTopology(VkCommandBuffer commandBuffer, VkPrimitiveTopology primitiveTopology) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetPrimitiveTopology");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetPrimitiveTopology>(commandBuffer, primitiveTopology);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetViewportWithCount(VkCommandBuffer commandBuffer, uint32_t viewportCount, const VkViewport* pViewports) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetViewportWithCount");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetViewportWithCount>(commandBuffer, viewportCount, pViewports);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetScissorWithCount(VkCommandBuffer commandBuffer, uint32_t scissorCount, const VkRect2D* pScissors) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetScissorWithCount");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetScissorWithCount>(commandBuffer, scissorCount, pScissors);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindVertexBuffers2(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets, const VkDeviceSize* pSizes, const VkDeviceSize* pStrides) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindVertexBuffers2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindVertexBuffers2>(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes, pStrides);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthTestEnable(VkCommandBuffer commandBuffer, VkBool32 depthTestEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthTestEnable");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthTestEnable>(commandBuffer, depthTestEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthWriteEnable(VkCommandBuffer commandBuffer, VkBool32 depthWriteEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthWriteEnable");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthWriteEnable>(commandBuffer, depthWriteEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthCompareOp(VkCommandBuffer commandBuffer, VkCompareOp depthCompareOp) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthCompareOp");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthCompareOp>(commandBuffer, depthCompareOp);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthBoundsTestEnable(VkCommandBuffer commandBuffer, VkBool32 depthBoundsTestEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthBoundsTestEnable");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthBoundsTestEnable>(commandBuffer, depthBoundsTestEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilTestEnable(VkCommandBuffer commandBuffer, VkBool32 stencilTestEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetStencilTestEnable");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetStencilTestEnable>(commandBuffer, stencilTestEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilOp(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, VkStencilOp failOp, VkStencilOp passOp, VkStencilOp depthFailOp, VkCompareOp compareOp) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetStencilOp");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetStencilOp>(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetRasterizerDiscardEnable(VkCommandBuffer commandBuffer, VkBool32 rasterizerDiscardEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetRasterizerDiscardEnable");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetRasterizerDiscardEnable>(commandBuffer, rasterizerDiscardEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthBiasEnable(VkCommandBuffer commandBuffer, VkBool32 depthBiasEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthBiasEnable");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthBiasEnable>(commandBuffer, depthBiasEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetPrimitiveRestartEnable(VkCommandBuffer commandBuffer, VkBool32 primitiveRestartEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetPrimitiveRestartEnable");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetPrimitiveRestartEnable>(commandBuffer, primitiveRestartEnable);
}
VKAPI_ATTR VkResult VKAPI_CALL vkMapMemory2(VkDevice device, const VkMemoryMapInfo* pMemoryMapInfo, void** ppData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkMapMemory2");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::MapMemory2>(device, pMemoryMapInfo, ppData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkUnmapMemory2(VkDevice device, const VkMemoryUnmapInfo* pMemoryUnmapInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUnmapMemory2");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UnmapMemory2>(device, pMemoryUnmapInfo);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceImageSubresourceLayout(VkDevice device, const VkDeviceImageSubresourceInfo* pInfo, VkSubresourceLayout2* pLayout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceImageSubresourceLayout");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceImageSubresourceLayout>(device, pInfo, pLayout);
}
VKAPI_ATTR void VKAPI_CALL vkGetImageSubresourceLayout2(VkDevice device, VkImage image, const VkImageSubresource2* pSubresource, VkSubresourceLayout2* pLayout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageSubresourceLayout2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageSubresourceLayout2>(device, image, pSubresource, pLayout);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyMemoryToImage(VkDevice device, const VkCopyMemoryToImageInfo* pCopyMemoryToImageInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyMemoryToImage");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyMemoryToImage>(device, pCopyMemoryToImageInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyImageToMemory(VkDevice device, const VkCopyImageToMemoryInfo* pCopyImageToMemoryInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyImageToMemory");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyImageToMemory>(device, pCopyImageToMemoryInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyImageToImage(VkDevice device, const VkCopyImageToImageInfo* pCopyImageToImageInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyImageToImage");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyImageToImage>(device, pCopyImageToImageInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkTransitionImageLayout(VkDevice device, uint32_t transitionCount, const VkHostImageLayoutTransitionInfo* pTransitions) {
    Timer timer(CPUTimingCategory::VkDevice, "vkTransitionImageLayout");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::TransitionImageLayout>(device, transitionCount, pTransitions);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushDescriptorSet(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t set, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushDescriptorSet");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushDescriptorSet>(commandBuffer, pipelineBindPoint, layout, set, descriptorWriteCount, pDescriptorWrites);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushDescriptorSetWithTemplate(VkCommandBuffer commandBuffer, VkDescriptorUpdateTemplate descriptorUpdateTemplate, VkPipelineLayout layout, uint32_t set, const void* pData) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushDescriptorSetWithTemplate");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushDescriptorSetWithTemplate>(commandBuffer, descriptorUpdateTemplate, layout, set, pData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindDescriptorSets2(VkCommandBuffer commandBuffer, const VkBindDescriptorSetsInfo* pBindDescriptorSetsInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindDescriptorSets2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindDescriptorSets2>(commandBuffer, pBindDescriptorSetsInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushConstants2(VkCommandBuffer commandBuffer, const VkPushConstantsInfo* pPushConstantsInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushConstants2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushConstants2>(commandBuffer, pPushConstantsInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushDescriptorSet2(VkCommandBuffer commandBuffer, const VkPushDescriptorSetInfo* pPushDescriptorSetInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushDescriptorSet2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushDescriptorSet2>(commandBuffer, pPushDescriptorSetInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushDescriptorSetWithTemplate2(VkCommandBuffer commandBuffer, const VkPushDescriptorSetWithTemplateInfo* pPushDescriptorSetWithTemplateInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushDescriptorSetWithTemplate2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushDescriptorSetWithTemplate2>(commandBuffer, pPushDescriptorSetWithTemplateInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetLineStipple(VkCommandBuffer commandBuffer, uint32_t lineStippleFactor, uint16_t lineStipplePattern) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetLineStipple");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetLineStipple>(commandBuffer, lineStippleFactor, lineStipplePattern);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindIndexBuffer2(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkDeviceSize size, VkIndexType indexType) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindIndexBuffer2");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindIndexBuffer2>(commandBuffer, buffer, offset, size, indexType);
}
VKAPI_ATTR void VKAPI_CALL vkGetRenderingAreaGranularity(VkDevice device, const VkRenderingAreaInfo* pRenderingAreaInfo, VkExtent2D* pGranularity) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetRenderingAreaGranularity");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetRenderingAreaGranularity>(device, pRenderingAreaInfo, pGranularity);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetRenderingAttachmentLocations(VkCommandBuffer commandBuffer, const VkRenderingAttachmentLocationInfo* pLocationInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetRenderingAttachmentLocations");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetRenderingAttachmentLocations>(commandBuffer, pLocationInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetRenderingInputAttachmentIndices(VkCommandBuffer commandBuffer, const VkRenderingInputAttachmentIndexInfo* pInputAttachmentIndexInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetRenderingInputAttachmentIndices");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetRenderingInputAttachmentIndices>(commandBuffer, pInputAttachmentIndexInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateSwapchainKHR(VkDevice device, const VkSwapchainCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSwapchainKHR* pSwapchain) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateSwapchainKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateSwapchainKHR>(device, pCreateInfo, pAllocator, pSwapchain);
}
VKAPI_ATTR void VKAPI_CALL vkDestroySwapchainKHR(VkDevice device, VkSwapchainKHR swapchain, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroySwapchainKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroySwapchainKHR>(device, swapchain, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSwapchainImagesKHR(VkDevice device, VkSwapchainKHR swapchain, uint32_t* pSwapchainImageCount, VkImage* pSwapchainImages) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSwapchainImagesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSwapchainImagesKHR>(device, swapchain, pSwapchainImageCount, pSwapchainImages);
}
VKAPI_ATTR VkResult VKAPI_CALL vkAcquireNextImageKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t timeout, VkSemaphore semaphore, VkFence fence, uint32_t* pImageIndex) {
    Timer timer(CPUTimingCategory::VkDevice, "vkAcquireNextImageKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::AcquireNextImageKHR>(device, swapchain, timeout, semaphore, fence, pImageIndex);
}
VKAPI_ATTR VkResult VKAPI_CALL vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR* pPresentInfo) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueuePresentKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueuePresentKHR>(queue, pPresentInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDeviceGroupPresentCapabilitiesKHR(VkDevice device, VkDeviceGroupPresentCapabilitiesKHR* pDeviceGroupPresentCapabilities) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceGroupPresentCapabilitiesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceGroupPresentCapabilitiesKHR>(device, pDeviceGroupPresentCapabilities);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDeviceGroupSurfacePresentModesKHR(VkDevice device, VkSurfaceKHR surface, VkDeviceGroupPresentModeFlagsKHR* pModes) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceGroupSurfacePresentModesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceGroupSurfacePresentModesKHR>(device, surface, pModes);
}
VKAPI_ATTR VkResult VKAPI_CALL vkAcquireNextImage2KHR(VkDevice device, const VkAcquireNextImageInfoKHR* pAcquireInfo, uint32_t* pImageIndex) {
    Timer timer(CPUTimingCategory::VkDevice, "vkAcquireNextImage2KHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::AcquireNextImage2KHR>(device, pAcquireInfo, pImageIndex);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateSharedSwapchainsKHR(VkDevice device, uint32_t swapchainCount, const VkSwapchainCreateInfoKHR* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkSwapchainKHR* pSwapchains) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateSharedSwapchainsKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateSharedSwapchainsKHR>(device, swapchainCount, pCreateInfos, pAllocator, pSwapchains);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateVideoSessionKHR(VkDevice device, const VkVideoSessionCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkVideoSessionKHR* pVideoSession) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateVideoSessionKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateVideoSessionKHR>(device, pCreateInfo, pAllocator, pVideoSession);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyVideoSessionKHR(VkDevice device, VkVideoSessionKHR videoSession, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyVideoSessionKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyVideoSessionKHR>(device, videoSession, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetVideoSessionMemoryRequirementsKHR(VkDevice device, VkVideoSessionKHR videoSession, uint32_t* pMemoryRequirementsCount, VkVideoSessionMemoryRequirementsKHR* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetVideoSessionMemoryRequirementsKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetVideoSessionMemoryRequirementsKHR>(device, videoSession, pMemoryRequirementsCount, pMemoryRequirements);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindVideoSessionMemoryKHR(VkDevice device, VkVideoSessionKHR videoSession, uint32_t bindSessionMemoryInfoCount, const VkBindVideoSessionMemoryInfoKHR* pBindSessionMemoryInfos) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindVideoSessionMemoryKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindVideoSessionMemoryKHR>(device, videoSession, bindSessionMemoryInfoCount, pBindSessionMemoryInfos);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateVideoSessionParametersKHR(VkDevice device, const VkVideoSessionParametersCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkVideoSessionParametersKHR* pVideoSessionParameters) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateVideoSessionParametersKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateVideoSessionParametersKHR>(device, pCreateInfo, pAllocator, pVideoSessionParameters);
}
VKAPI_ATTR VkResult VKAPI_CALL vkUpdateVideoSessionParametersKHR(VkDevice device, VkVideoSessionParametersKHR videoSessionParameters, const VkVideoSessionParametersUpdateInfoKHR* pUpdateInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUpdateVideoSessionParametersKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UpdateVideoSessionParametersKHR>(device, videoSessionParameters, pUpdateInfo);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyVideoSessionParametersKHR(VkDevice device, VkVideoSessionParametersKHR videoSessionParameters, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyVideoSessionParametersKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyVideoSessionParametersKHR>(device, videoSessionParameters, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginVideoCodingKHR(VkCommandBuffer commandBuffer, const VkVideoBeginCodingInfoKHR* pBeginInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginVideoCodingKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginVideoCodingKHR>(commandBuffer, pBeginInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndVideoCodingKHR(VkCommandBuffer commandBuffer, const VkVideoEndCodingInfoKHR* pEndCodingInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndVideoCodingKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndVideoCodingKHR>(commandBuffer, pEndCodingInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdControlVideoCodingKHR(VkCommandBuffer commandBuffer, const VkVideoCodingControlInfoKHR* pCodingControlInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdControlVideoCodingKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdControlVideoCodingKHR>(commandBuffer, pCodingControlInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDecodeVideoKHR(VkCommandBuffer commandBuffer, const VkVideoDecodeInfoKHR* pDecodeInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDecodeVideoKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDecodeVideoKHR>(commandBuffer, pDecodeInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginRenderingKHR(VkCommandBuffer commandBuffer, const VkRenderingInfo* pRenderingInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginRenderingKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginRenderingKHR>(commandBuffer, pRenderingInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndRenderingKHR(VkCommandBuffer commandBuffer) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndRenderingKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndRenderingKHR>(commandBuffer);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceGroupPeerMemoryFeaturesKHR(VkDevice device, uint32_t heapIndex, uint32_t localDeviceIndex, uint32_t remoteDeviceIndex, VkPeerMemoryFeatureFlags* pPeerMemoryFeatures) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceGroupPeerMemoryFeaturesKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceGroupPeerMemoryFeaturesKHR>(device, heapIndex, localDeviceIndex, remoteDeviceIndex, pPeerMemoryFeatures);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDeviceMaskKHR(VkCommandBuffer commandBuffer, uint32_t deviceMask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDeviceMaskKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDeviceMaskKHR>(commandBuffer, deviceMask);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDispatchBaseKHR(VkCommandBuffer commandBuffer, uint32_t baseGroupX, uint32_t baseGroupY, uint32_t baseGroupZ, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDispatchBaseKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDispatchBaseKHR>(commandBuffer, baseGroupX, baseGroupY, baseGroupZ, groupCountX, groupCountY, groupCountZ);
}
VKAPI_ATTR void VKAPI_CALL vkTrimCommandPoolKHR(VkDevice device, VkCommandPool commandPool, VkCommandPoolTrimFlags flags) {
    Timer timer(CPUTimingCategory::VkDevice, "vkTrimCommandPoolKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::TrimCommandPoolKHR>(device, commandPool, flags);
}
#if defined(VK_USE_PLATFORM_WIN32_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryWin32HandleKHR(VkDevice device, const VkMemoryGetWin32HandleInfoKHR* pGetWin32HandleInfo, HANDLE* pHandle) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryWin32HandleKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryWin32HandleKHR>(device, pGetWin32HandleInfo, pHandle);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryWin32HandlePropertiesKHR(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, HANDLE handle, VkMemoryWin32HandlePropertiesKHR* pMemoryWin32HandleProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryWin32HandlePropertiesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryWin32HandlePropertiesKHR>(device, handleType, handle, pMemoryWin32HandleProperties);
}
#endif  // VK_USE_PLATFORM_WIN32_KHR
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryFdKHR(VkDevice device, const VkMemoryGetFdInfoKHR* pGetFdInfo, int* pFd) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryFdKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryFdKHR>(device, pGetFdInfo, pFd);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryFdPropertiesKHR(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, int fd, VkMemoryFdPropertiesKHR* pMemoryFdProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryFdPropertiesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryFdPropertiesKHR>(device, handleType, fd, pMemoryFdProperties);
}
#if defined(VK_USE_PLATFORM_WIN32_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkImportSemaphoreWin32HandleKHR(VkDevice device, const VkImportSemaphoreWin32HandleInfoKHR* pImportSemaphoreWin32HandleInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkImportSemaphoreWin32HandleKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ImportSemaphoreWin32HandleKHR>(device, pImportSemaphoreWin32HandleInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSemaphoreWin32HandleKHR(VkDevice device, const VkSemaphoreGetWin32HandleInfoKHR* pGetWin32HandleInfo, HANDLE* pHandle) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSemaphoreWin32HandleKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSemaphoreWin32HandleKHR>(device, pGetWin32HandleInfo, pHandle);
}
#endif  // VK_USE_PLATFORM_WIN32_KHR
VKAPI_ATTR VkResult VKAPI_CALL vkImportSemaphoreFdKHR(VkDevice device, const VkImportSemaphoreFdInfoKHR* pImportSemaphoreFdInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkImportSemaphoreFdKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ImportSemaphoreFdKHR>(device, pImportSemaphoreFdInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSemaphoreFdKHR(VkDevice device, const VkSemaphoreGetFdInfoKHR* pGetFdInfo, int* pFd) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSemaphoreFdKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSemaphoreFdKHR>(device, pGetFdInfo, pFd);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushDescriptorSetKHR(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t set, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushDescriptorSetKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushDescriptorSetKHR>(commandBuffer, pipelineBindPoint, layout, set, descriptorWriteCount, pDescriptorWrites);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushDescriptorSetWithTemplateKHR(VkCommandBuffer commandBuffer, VkDescriptorUpdateTemplate descriptorUpdateTemplate, VkPipelineLayout layout, uint32_t set, const void* pData) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushDescriptorSetWithTemplateKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushDescriptorSetWithTemplateKHR>(commandBuffer, descriptorUpdateTemplate, layout, set, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorUpdateTemplateKHR(VkDevice device, const VkDescriptorUpdateTemplateCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorUpdateTemplate* pDescriptorUpdateTemplate) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateDescriptorUpdateTemplateKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateDescriptorUpdateTemplateKHR>(device, pCreateInfo, pAllocator, pDescriptorUpdateTemplate);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorUpdateTemplateKHR(VkDevice device, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyDescriptorUpdateTemplateKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyDescriptorUpdateTemplateKHR>(device, descriptorUpdateTemplate, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkUpdateDescriptorSetWithTemplateKHR(VkDevice device, VkDescriptorSet descriptorSet, VkDescriptorUpdateTemplate descriptorUpdateTemplate, const void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUpdateDescriptorSetWithTemplateKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UpdateDescriptorSetWithTemplateKHR>(device, descriptorSet, descriptorUpdateTemplate, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateRenderPass2KHR(VkDevice device, const VkRenderPassCreateInfo2* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateRenderPass2KHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateRenderPass2KHR>(device, pCreateInfo, pAllocator, pRenderPass);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginRenderPass2KHR(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo* pRenderPassBegin, const VkSubpassBeginInfo* pSubpassBeginInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginRenderPass2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginRenderPass2KHR>(commandBuffer, pRenderPassBegin, pSubpassBeginInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdNextSubpass2KHR(VkCommandBuffer commandBuffer, const VkSubpassBeginInfo* pSubpassBeginInfo, const VkSubpassEndInfo* pSubpassEndInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdNextSubpass2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdNextSubpass2KHR>(commandBuffer, pSubpassBeginInfo, pSubpassEndInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndRenderPass2KHR(VkCommandBuffer commandBuffer, const VkSubpassEndInfo* pSubpassEndInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndRenderPass2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndRenderPass2KHR>(commandBuffer, pSubpassEndInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSwapchainStatusKHR(VkDevice device, VkSwapchainKHR swapchain) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSwapchainStatusKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSwapchainStatusKHR>(device, swapchain);
}
#if defined(VK_USE_PLATFORM_WIN32_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkImportFenceWin32HandleKHR(VkDevice device, const VkImportFenceWin32HandleInfoKHR* pImportFenceWin32HandleInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkImportFenceWin32HandleKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ImportFenceWin32HandleKHR>(device, pImportFenceWin32HandleInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetFenceWin32HandleKHR(VkDevice device, const VkFenceGetWin32HandleInfoKHR* pGetWin32HandleInfo, HANDLE* pHandle) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetFenceWin32HandleKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetFenceWin32HandleKHR>(device, pGetWin32HandleInfo, pHandle);
}
#endif  // VK_USE_PLATFORM_WIN32_KHR
VKAPI_ATTR VkResult VKAPI_CALL vkImportFenceFdKHR(VkDevice device, const VkImportFenceFdInfoKHR* pImportFenceFdInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkImportFenceFdKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ImportFenceFdKHR>(device, pImportFenceFdInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetFenceFdKHR(VkDevice device, const VkFenceGetFdInfoKHR* pGetFdInfo, int* pFd) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetFenceFdKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetFenceFdKHR>(device, pGetFdInfo, pFd);
}
VKAPI_ATTR VkResult VKAPI_CALL vkAcquireProfilingLockKHR(VkDevice device, const VkAcquireProfilingLockInfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkAcquireProfilingLockKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::AcquireProfilingLockKHR>(device, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkReleaseProfilingLockKHR(VkDevice device) {
    Timer timer(CPUTimingCategory::VkDevice, "vkReleaseProfilingLockKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ReleaseProfilingLockKHR>(device);
}
VKAPI_ATTR void VKAPI_CALL vkGetImageMemoryRequirements2KHR(VkDevice device, const VkImageMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageMemoryRequirements2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageMemoryRequirements2KHR>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements2KHR(VkDevice device, const VkBufferMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetBufferMemoryRequirements2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetBufferMemoryRequirements2KHR>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetImageSparseMemoryRequirements2KHR(VkDevice device, const VkImageSparseMemoryRequirementsInfo2* pInfo, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements2* pSparseMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageSparseMemoryRequirements2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageSparseMemoryRequirements2KHR>(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateSamplerYcbcrConversionKHR(VkDevice device, const VkSamplerYcbcrConversionCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSamplerYcbcrConversion* pYcbcrConversion) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateSamplerYcbcrConversionKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateSamplerYcbcrConversionKHR>(device, pCreateInfo, pAllocator, pYcbcrConversion);
}
VKAPI_ATTR void VKAPI_CALL vkDestroySamplerYcbcrConversionKHR(VkDevice device, VkSamplerYcbcrConversion ycbcrConversion, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroySamplerYcbcrConversionKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroySamplerYcbcrConversionKHR>(device, ycbcrConversion, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory2KHR(VkDevice device, uint32_t bindInfoCount, const VkBindBufferMemoryInfo* pBindInfos) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindBufferMemory2KHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindBufferMemory2KHR>(device, bindInfoCount, pBindInfos);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindImageMemory2KHR(VkDevice device, uint32_t bindInfoCount, const VkBindImageMemoryInfo* pBindInfos) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindImageMemory2KHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindImageMemory2KHR>(device, bindInfoCount, pBindInfos);
}
VKAPI_ATTR void VKAPI_CALL vkGetDescriptorSetLayoutSupportKHR(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, VkDescriptorSetLayoutSupport* pSupport) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDescriptorSetLayoutSupportKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDescriptorSetLayoutSupportKHR>(device, pCreateInfo, pSupport);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndirectCountKHR(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndirectCountKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndirectCountKHR>(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexedIndirectCountKHR(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndexedIndirectCountKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndexedIndirectCountKHR>(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSemaphoreCounterValueKHR(VkDevice device, VkSemaphore semaphore, uint64_t* pValue) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSemaphoreCounterValueKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSemaphoreCounterValueKHR>(device, semaphore, pValue);
}
VKAPI_ATTR VkResult VKAPI_CALL vkWaitSemaphoresKHR(VkDevice device, const VkSemaphoreWaitInfo* pWaitInfo, uint64_t timeout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkWaitSemaphoresKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::WaitSemaphoresKHR>(device, pWaitInfo, timeout);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSignalSemaphoreKHR(VkDevice device, const VkSemaphoreSignalInfo* pSignalInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSignalSemaphoreKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SignalSemaphoreKHR>(device, pSignalInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetFragmentShadingRateKHR(VkCommandBuffer commandBuffer, const VkExtent2D* pFragmentSize, const VkFragmentShadingRateCombinerOpKHR combinerOps[2]) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetFragmentShadingRateKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetFragmentShadingRateKHR>(commandBuffer, pFragmentSize, combinerOps);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetRenderingAttachmentLocationsKHR(VkCommandBuffer commandBuffer, const VkRenderingAttachmentLocationInfo* pLocationInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetRenderingAttachmentLocationsKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetRenderingAttachmentLocationsKHR>(commandBuffer, pLocationInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetRenderingInputAttachmentIndicesKHR(VkCommandBuffer commandBuffer, const VkRenderingInputAttachmentIndexInfo* pInputAttachmentIndexInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetRenderingInputAttachmentIndicesKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetRenderingInputAttachmentIndicesKHR>(commandBuffer, pInputAttachmentIndexInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkWaitForPresentKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t presentId, uint64_t timeout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkWaitForPresentKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::WaitForPresentKHR>(device, swapchain, presentId, timeout);
}
VKAPI_ATTR VkDeviceAddress VKAPI_CALL vkGetBufferDeviceAddressKHR(VkDevice device, const VkBufferDeviceAddressInfo* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetBufferDeviceAddressKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetBufferDeviceAddressKHR>(device, pInfo);
}
VKAPI_ATTR uint64_t VKAPI_CALL vkGetBufferOpaqueCaptureAddressKHR(VkDevice device, const VkBufferDeviceAddressInfo* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetBufferOpaqueCaptureAddressKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetBufferOpaqueCaptureAddressKHR>(device, pInfo);
}
VKAPI_ATTR uint64_t VKAPI_CALL vkGetDeviceMemoryOpaqueCaptureAddressKHR(VkDevice device, const VkDeviceMemoryOpaqueCaptureAddressInfo* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceMemoryOpaqueCaptureAddressKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceMemoryOpaqueCaptureAddressKHR>(device, pInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDeferredOperationKHR(VkDevice device, const VkAllocationCallbacks* pAllocator, VkDeferredOperationKHR* pDeferredOperation) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateDeferredOperationKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateDeferredOperationKHR>(device, pAllocator, pDeferredOperation);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyDeferredOperationKHR(VkDevice device, VkDeferredOperationKHR operation, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyDeferredOperationKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyDeferredOperationKHR>(device, operation, pAllocator);
}
VKAPI_ATTR uint32_t VKAPI_CALL vkGetDeferredOperationMaxConcurrencyKHR(VkDevice device, VkDeferredOperationKHR operation) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeferredOperationMaxConcurrencyKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeferredOperationMaxConcurrencyKHR>(device, operation);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDeferredOperationResultKHR(VkDevice device, VkDeferredOperationKHR operation) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeferredOperationResultKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeferredOperationResultKHR>(device, operation);
}
VKAPI_ATTR VkResult VKAPI_CALL vkDeferredOperationJoinKHR(VkDevice device, VkDeferredOperationKHR operation) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDeferredOperationJoinKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DeferredOperationJoinKHR>(device, operation);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPipelineExecutablePropertiesKHR(VkDevice device, const VkPipelineInfoKHR* pPipelineInfo, uint32_t* pExecutableCount, VkPipelineExecutablePropertiesKHR* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPipelineExecutablePropertiesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPipelineExecutablePropertiesKHR>(device, pPipelineInfo, pExecutableCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPipelineExecutableStatisticsKHR(VkDevice device, const VkPipelineExecutableInfoKHR* pExecutableInfo, uint32_t* pStatisticCount, VkPipelineExecutableStatisticKHR* pStatistics) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPipelineExecutableStatisticsKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPipelineExecutableStatisticsKHR>(device, pExecutableInfo, pStatisticCount, pStatistics);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPipelineExecutableInternalRepresentationsKHR(VkDevice device, const VkPipelineExecutableInfoKHR* pExecutableInfo, uint32_t* pInternalRepresentationCount, VkPipelineExecutableInternalRepresentationKHR* pInternalRepresentations) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPipelineExecutableInternalRepresentationsKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPipelineExecutableInternalRepresentationsKHR>(device, pExecutableInfo, pInternalRepresentationCount, pInternalRepresentations);
}
VKAPI_ATTR VkResult VKAPI_CALL vkMapMemory2KHR(VkDevice device, const VkMemoryMapInfo* pMemoryMapInfo, void** ppData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkMapMemory2KHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::MapMemory2KHR>(device, pMemoryMapInfo, ppData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkUnmapMemory2KHR(VkDevice device, const VkMemoryUnmapInfo* pMemoryUnmapInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUnmapMemory2KHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UnmapMemory2KHR>(device, pMemoryUnmapInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetEncodedVideoSessionParametersKHR(VkDevice device, const VkVideoEncodeSessionParametersGetInfoKHR* pVideoSessionParametersInfo, VkVideoEncodeSessionParametersFeedbackInfoKHR* pFeedbackInfo, size_t* pDataSize, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetEncodedVideoSessionParametersKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetEncodedVideoSessionParametersKHR>(device, pVideoSessionParametersInfo, pFeedbackInfo, pDataSize, pData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEncodeVideoKHR(VkCommandBuffer commandBuffer, const VkVideoEncodeInfoKHR* pEncodeInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdEncodeVideoKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEncodeVideoKHR>(commandBuffer, pEncodeInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetEvent2KHR(VkCommandBuffer commandBuffer, VkEvent event, const VkDependencyInfo* pDependencyInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetEvent2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetEvent2KHR>(commandBuffer, event, pDependencyInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdResetEvent2KHR(VkCommandBuffer commandBuffer, VkEvent event, VkPipelineStageFlags2 stageMask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdResetEvent2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdResetEvent2KHR>(commandBuffer, event, stageMask);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWaitEvents2KHR(VkCommandBuffer commandBuffer, uint32_t eventCount, const VkEvent* pEvents, const VkDependencyInfo* pDependencyInfos) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWaitEvents2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWaitEvents2KHR>(commandBuffer, eventCount, pEvents, pDependencyInfos);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPipelineBarrier2KHR(VkCommandBuffer commandBuffer, const VkDependencyInfo* pDependencyInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPipelineBarrier2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPipelineBarrier2KHR>(commandBuffer, pDependencyInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWriteTimestamp2KHR(VkCommandBuffer commandBuffer, VkPipelineStageFlags2 stage, VkQueryPool queryPool, uint32_t query) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWriteTimestamp2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWriteTimestamp2KHR>(commandBuffer, stage, queryPool, query);
}
VKAPI_ATTR VkResult VKAPI_CALL vkQueueSubmit2KHR(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2* pSubmits, VkFence fence) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueSubmit2KHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueSubmit2KHR>(queue, submitCount, pSubmits, fence);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindIndexBuffer3KHR(VkCommandBuffer commandBuffer, const VkBindIndexBuffer3InfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindIndexBuffer3KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindIndexBuffer3KHR>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindVertexBuffers3KHR(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBindVertexBuffer3InfoKHR* pBindingInfos) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindVertexBuffers3KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindVertexBuffers3KHR>(commandBuffer, firstBinding, bindingCount, pBindingInfos);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndirect2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirect2InfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndirect2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndirect2KHR>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexedIndirect2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirect2InfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndexedIndirect2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndexedIndirect2KHR>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDispatchIndirect2KHR(VkCommandBuffer commandBuffer, const VkDispatchIndirect2InfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDispatchIndirect2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDispatchIndirect2KHR>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyMemoryKHR(VkCommandBuffer commandBuffer, const VkCopyDeviceMemoryInfoKHR* pCopyMemoryInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyMemoryKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyMemoryKHR>(commandBuffer, pCopyMemoryInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyMemoryToImageKHR(VkCommandBuffer commandBuffer, const VkCopyDeviceMemoryImageInfoKHR* pCopyMemoryInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyMemoryToImageKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyMemoryToImageKHR>(commandBuffer, pCopyMemoryInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyImageToMemoryKHR(VkCommandBuffer commandBuffer, const VkCopyDeviceMemoryImageInfoKHR* pCopyMemoryInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyImageToMemoryKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyImageToMemoryKHR>(commandBuffer, pCopyMemoryInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdUpdateMemoryKHR(VkCommandBuffer commandBuffer, const VkDeviceAddressRangeKHR* pDstRange, VkAddressCommandFlagsKHR dstFlags, VkDeviceSize dataSize, const void* pData) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdUpdateMemoryKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdUpdateMemoryKHR>(commandBuffer, pDstRange, dstFlags, dataSize, pData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdFillMemoryKHR(VkCommandBuffer commandBuffer, const VkDeviceAddressRangeKHR* pDstRange, VkAddressCommandFlagsKHR dstFlags, uint32_t data) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdFillMemoryKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdFillMemoryKHR>(commandBuffer, pDstRange, dstFlags, data);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyQueryPoolResultsToMemoryKHR(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, const VkStridedDeviceAddressRangeKHR* pDstRange, VkAddressCommandFlagsKHR dstFlags, VkQueryResultFlags queryResultFlags) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyQueryPoolResultsToMemoryKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyQueryPoolResultsToMemoryKHR>(commandBuffer, queryPool, firstQuery, queryCount, pDstRange, dstFlags, queryResultFlags);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndirectCount2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirectCount2InfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndirectCount2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndirectCount2KHR>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexedIndirectCount2KHR(VkCommandBuffer commandBuffer, const VkDrawIndirectCount2InfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndexedIndirectCount2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndexedIndirectCount2KHR>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginConditionalRendering2EXT(VkCommandBuffer commandBuffer, const VkConditionalRenderingBeginInfo2EXT* pConditionalRenderingBegin) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginConditionalRendering2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginConditionalRendering2EXT>(commandBuffer, pConditionalRenderingBegin);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindTransformFeedbackBuffers2EXT(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBindTransformFeedbackBuffer2InfoEXT* pBindingInfos) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindTransformFeedbackBuffers2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindTransformFeedbackBuffers2EXT>(commandBuffer, firstBinding, bindingCount, pBindingInfos);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginTransformFeedback2EXT(VkCommandBuffer commandBuffer, uint32_t firstCounterRange, uint32_t counterRangeCount, const VkBindTransformFeedbackBuffer2InfoEXT* pCounterInfos) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginTransformFeedback2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginTransformFeedback2EXT>(commandBuffer, firstCounterRange, counterRangeCount, pCounterInfos);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndTransformFeedback2EXT(VkCommandBuffer commandBuffer, uint32_t firstCounterRange, uint32_t counterRangeCount, const VkBindTransformFeedbackBuffer2InfoEXT* pCounterInfos) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndTransformFeedback2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndTransformFeedback2EXT>(commandBuffer, firstCounterRange, counterRangeCount, pCounterInfos);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndirectByteCount2EXT(VkCommandBuffer commandBuffer, uint32_t instanceCount, uint32_t firstInstance, const VkBindTransformFeedbackBuffer2InfoEXT* pCounterInfo, uint32_t counterOffset, uint32_t vertexStride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndirectByteCount2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndirectByteCount2EXT>(commandBuffer, instanceCount, firstInstance, pCounterInfo, counterOffset, vertexStride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawMeshTasksIndirect2EXT(VkCommandBuffer commandBuffer, const VkDrawIndirect2InfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawMeshTasksIndirect2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawMeshTasksIndirect2EXT>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawMeshTasksIndirectCount2EXT(VkCommandBuffer commandBuffer, const VkDrawIndirectCount2InfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawMeshTasksIndirectCount2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawMeshTasksIndirectCount2EXT>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWriteMarkerToMemoryAMD(VkCommandBuffer commandBuffer, const VkMemoryMarkerInfoAMD* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWriteMarkerToMemoryAMD");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWriteMarkerToMemoryAMD>(commandBuffer, pInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateAccelerationStructure2KHR(VkDevice device, const VkAccelerationStructureCreateInfo2KHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkAccelerationStructureKHR* pAccelerationStructure) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateAccelerationStructure2KHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateAccelerationStructure2KHR>(device, pCreateInfo, pAllocator, pAccelerationStructure);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyBuffer2KHR(VkCommandBuffer commandBuffer, const VkCopyBufferInfo2* pCopyBufferInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyBuffer2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyBuffer2KHR>(commandBuffer, pCopyBufferInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyImage2KHR(VkCommandBuffer commandBuffer, const VkCopyImageInfo2* pCopyImageInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyImage2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyImage2KHR>(commandBuffer, pCopyImageInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyBufferToImage2KHR(VkCommandBuffer commandBuffer, const VkCopyBufferToImageInfo2* pCopyBufferToImageInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyBufferToImage2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyBufferToImage2KHR>(commandBuffer, pCopyBufferToImageInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyImageToBuffer2KHR(VkCommandBuffer commandBuffer, const VkCopyImageToBufferInfo2* pCopyImageToBufferInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyImageToBuffer2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyImageToBuffer2KHR>(commandBuffer, pCopyImageToBufferInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBlitImage2KHR(VkCommandBuffer commandBuffer, const VkBlitImageInfo2* pBlitImageInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBlitImage2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBlitImage2KHR>(commandBuffer, pBlitImageInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdResolveImage2KHR(VkCommandBuffer commandBuffer, const VkResolveImageInfo2* pResolveImageInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdResolveImage2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdResolveImage2KHR>(commandBuffer, pResolveImageInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdTraceRaysIndirect2KHR(VkCommandBuffer commandBuffer, VkDeviceAddress indirectDeviceAddress) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdTraceRaysIndirect2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdTraceRaysIndirect2KHR>(commandBuffer, indirectDeviceAddress);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceBufferMemoryRequirementsKHR(VkDevice device, const VkDeviceBufferMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceBufferMemoryRequirementsKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceBufferMemoryRequirementsKHR>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceImageMemoryRequirementsKHR(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceImageMemoryRequirementsKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceImageMemoryRequirementsKHR>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceImageSparseMemoryRequirementsKHR(VkDevice device, const VkDeviceImageMemoryRequirements* pInfo, uint32_t* pSparseMemoryRequirementCount, VkSparseImageMemoryRequirements2* pSparseMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceImageSparseMemoryRequirementsKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceImageSparseMemoryRequirementsKHR>(device, pInfo, pSparseMemoryRequirementCount, pSparseMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindIndexBuffer2KHR(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkDeviceSize size, VkIndexType indexType) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindIndexBuffer2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindIndexBuffer2KHR>(commandBuffer, buffer, offset, size, indexType);
}
VKAPI_ATTR void VKAPI_CALL vkGetRenderingAreaGranularityKHR(VkDevice device, const VkRenderingAreaInfo* pRenderingAreaInfo, VkExtent2D* pGranularity) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetRenderingAreaGranularityKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetRenderingAreaGranularityKHR>(device, pRenderingAreaInfo, pGranularity);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceImageSubresourceLayoutKHR(VkDevice device, const VkDeviceImageSubresourceInfo* pInfo, VkSubresourceLayout2* pLayout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceImageSubresourceLayoutKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceImageSubresourceLayoutKHR>(device, pInfo, pLayout);
}
VKAPI_ATTR void VKAPI_CALL vkGetImageSubresourceLayout2KHR(VkDevice device, VkImage image, const VkImageSubresource2* pSubresource, VkSubresourceLayout2* pLayout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageSubresourceLayout2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageSubresourceLayout2KHR>(device, image, pSubresource, pLayout);
}
VKAPI_ATTR VkResult VKAPI_CALL vkWaitForPresent2KHR(VkDevice device, VkSwapchainKHR swapchain, const VkPresentWait2InfoKHR* pPresentWait2Info) {
    Timer timer(CPUTimingCategory::VkDevice, "vkWaitForPresent2KHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::WaitForPresent2KHR>(device, swapchain, pPresentWait2Info);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreatePipelineBinariesKHR(VkDevice device, const VkPipelineBinaryCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineBinaryHandlesInfoKHR* pBinaries) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreatePipelineBinariesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreatePipelineBinariesKHR>(device, pCreateInfo, pAllocator, pBinaries);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyPipelineBinaryKHR(VkDevice device, VkPipelineBinaryKHR pipelineBinary, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyPipelineBinaryKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyPipelineBinaryKHR>(device, pipelineBinary, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPipelineKeyKHR(VkDevice device, const VkPipelineCreateInfoKHR* pPipelineCreateInfo, VkPipelineBinaryKeyKHR* pPipelineKey) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPipelineKeyKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPipelineKeyKHR>(device, pPipelineCreateInfo, pPipelineKey);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPipelineBinaryDataKHR(VkDevice device, const VkPipelineBinaryDataInfoKHR* pInfo, VkPipelineBinaryKeyKHR* pPipelineBinaryKey, size_t* pPipelineBinaryDataSize, void* pPipelineBinaryData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPipelineBinaryDataKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPipelineBinaryDataKHR>(device, pInfo, pPipelineBinaryKey, pPipelineBinaryDataSize, pPipelineBinaryData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkReleaseCapturedPipelineDataKHR(VkDevice device, const VkReleaseCapturedPipelineDataInfoKHR* pInfo, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkReleaseCapturedPipelineDataKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ReleaseCapturedPipelineDataKHR>(device, pInfo, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkReleaseSwapchainImagesKHR(VkDevice device, const VkReleaseSwapchainImagesInfoKHR* pReleaseInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkReleaseSwapchainImagesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ReleaseSwapchainImagesKHR>(device, pReleaseInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetLineStippleKHR(VkCommandBuffer commandBuffer, uint32_t lineStippleFactor, uint16_t lineStipplePattern) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetLineStippleKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetLineStippleKHR>(commandBuffer, lineStippleFactor, lineStipplePattern);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetCalibratedTimestampsKHR(VkDevice device, uint32_t timestampCount, const VkCalibratedTimestampInfoKHR* pTimestampInfos, uint64_t* pTimestamps, uint64_t* pMaxDeviation) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetCalibratedTimestampsKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetCalibratedTimestampsKHR>(device, timestampCount, pTimestampInfos, pTimestamps, pMaxDeviation);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindDescriptorSets2KHR(VkCommandBuffer commandBuffer, const VkBindDescriptorSetsInfo* pBindDescriptorSetsInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindDescriptorSets2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindDescriptorSets2KHR>(commandBuffer, pBindDescriptorSetsInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushConstants2KHR(VkCommandBuffer commandBuffer, const VkPushConstantsInfo* pPushConstantsInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushConstants2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushConstants2KHR>(commandBuffer, pPushConstantsInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushDescriptorSet2KHR(VkCommandBuffer commandBuffer, const VkPushDescriptorSetInfo* pPushDescriptorSetInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushDescriptorSet2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushDescriptorSet2KHR>(commandBuffer, pPushDescriptorSetInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushDescriptorSetWithTemplate2KHR(VkCommandBuffer commandBuffer, const VkPushDescriptorSetWithTemplateInfo* pPushDescriptorSetWithTemplateInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushDescriptorSetWithTemplate2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushDescriptorSetWithTemplate2KHR>(commandBuffer, pPushDescriptorSetWithTemplateInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDescriptorBufferOffsets2EXT(VkCommandBuffer commandBuffer, const VkSetDescriptorBufferOffsetsInfoEXT* pSetDescriptorBufferOffsetsInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDescriptorBufferOffsets2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDescriptorBufferOffsets2EXT>(commandBuffer, pSetDescriptorBufferOffsetsInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindDescriptorBufferEmbeddedSamplers2EXT(VkCommandBuffer commandBuffer, const VkBindDescriptorBufferEmbeddedSamplersInfoEXT* pBindDescriptorBufferEmbeddedSamplersInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindDescriptorBufferEmbeddedSamplers2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindDescriptorBufferEmbeddedSamplers2EXT>(commandBuffer, pBindDescriptorBufferEmbeddedSamplersInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyMemoryIndirectKHR(VkCommandBuffer commandBuffer, const VkCopyMemoryIndirectInfoKHR* pCopyMemoryIndirectInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyMemoryIndirectKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyMemoryIndirectKHR>(commandBuffer, pCopyMemoryIndirectInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyMemoryToImageIndirectKHR(VkCommandBuffer commandBuffer, const VkCopyMemoryToImageIndirectInfoKHR* pCopyMemoryToImageIndirectInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyMemoryToImageIndirectKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyMemoryToImageIndirectKHR>(commandBuffer, pCopyMemoryToImageIndirectInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDeviceFaultReportsKHR(VkDevice device, uint64_t timeout, uint32_t* pFaultCounts, VkDeviceFaultInfoKHR* pFaultInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceFaultReportsKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceFaultReportsKHR>(device, timeout, pFaultCounts, pFaultInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDeviceFaultDebugInfoKHR(VkDevice device, VkDeviceFaultDebugInfoKHR* pDebugInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceFaultDebugInfoKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceFaultDebugInfoKHR>(device, pDebugInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndRendering2KHR(VkCommandBuffer commandBuffer, const VkRenderingEndInfoKHR* pRenderingEndInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndRendering2KHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndRendering2KHR>(commandBuffer, pRenderingEndInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkDebugMarkerSetObjectTagEXT(VkDevice device, const VkDebugMarkerObjectTagInfoEXT* pTagInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDebugMarkerSetObjectTagEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DebugMarkerSetObjectTagEXT>(device, pTagInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkDebugMarkerSetObjectNameEXT(VkDevice device, const VkDebugMarkerObjectNameInfoEXT* pNameInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDebugMarkerSetObjectNameEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DebugMarkerSetObjectNameEXT>(device, pNameInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDebugMarkerBeginEXT(VkCommandBuffer commandBuffer, const VkDebugMarkerMarkerInfoEXT* pMarkerInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdDebugMarkerBeginEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDebugMarkerBeginEXT>(commandBuffer, pMarkerInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDebugMarkerEndEXT(VkCommandBuffer commandBuffer) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdDebugMarkerEndEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDebugMarkerEndEXT>(commandBuffer);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDebugMarkerInsertEXT(VkCommandBuffer commandBuffer, const VkDebugMarkerMarkerInfoEXT* pMarkerInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDebugMarkerInsertEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDebugMarkerInsertEXT>(commandBuffer, pMarkerInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindTransformFeedbackBuffersEXT(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets, const VkDeviceSize* pSizes) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindTransformFeedbackBuffersEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindTransformFeedbackBuffersEXT>(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginTransformFeedbackEXT(VkCommandBuffer commandBuffer, uint32_t firstCounterBuffer, uint32_t counterBufferCount, const VkBuffer* pCounterBuffers, const VkDeviceSize* pCounterBufferOffsets) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginTransformFeedbackEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginTransformFeedbackEXT>(commandBuffer, firstCounterBuffer, counterBufferCount, pCounterBuffers, pCounterBufferOffsets);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndTransformFeedbackEXT(VkCommandBuffer commandBuffer, uint32_t firstCounterBuffer, uint32_t counterBufferCount, const VkBuffer* pCounterBuffers, const VkDeviceSize* pCounterBufferOffsets) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndTransformFeedbackEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndTransformFeedbackEXT>(commandBuffer, firstCounterBuffer, counterBufferCount, pCounterBuffers, pCounterBufferOffsets);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginQueryIndexedEXT(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query, VkQueryControlFlags flags, uint32_t index) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginQueryIndexedEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginQueryIndexedEXT>(commandBuffer, queryPool, query, flags, index);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndQueryIndexedEXT(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t query, uint32_t index) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndQueryIndexedEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndQueryIndexedEXT>(commandBuffer, queryPool, query, index);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndirectByteCountEXT(VkCommandBuffer commandBuffer, uint32_t instanceCount, uint32_t firstInstance, VkBuffer counterBuffer, VkDeviceSize counterBufferOffset, uint32_t counterOffset, uint32_t vertexStride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndirectByteCountEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndirectByteCountEXT>(commandBuffer, instanceCount, firstInstance, counterBuffer, counterBufferOffset, counterOffset, vertexStride);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateCuModuleNVX(VkDevice device, const VkCuModuleCreateInfoNVX* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCuModuleNVX* pModule) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateCuModuleNVX");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateCuModuleNVX>(device, pCreateInfo, pAllocator, pModule);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateCuFunctionNVX(VkDevice device, const VkCuFunctionCreateInfoNVX* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCuFunctionNVX* pFunction) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateCuFunctionNVX");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateCuFunctionNVX>(device, pCreateInfo, pAllocator, pFunction);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyCuModuleNVX(VkDevice device, VkCuModuleNVX module, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyCuModuleNVX");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyCuModuleNVX>(device, module, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyCuFunctionNVX(VkDevice device, VkCuFunctionNVX function, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyCuFunctionNVX");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyCuFunctionNVX>(device, function, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCuLaunchKernelNVX(VkCommandBuffer commandBuffer, const VkCuLaunchInfoNVX* pLaunchInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCuLaunchKernelNVX");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCuLaunchKernelNVX>(commandBuffer, pLaunchInfo);
}
VKAPI_ATTR uint32_t VKAPI_CALL vkGetImageViewHandleNVX(VkDevice device, const VkImageViewHandleInfoNVX* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageViewHandleNVX");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageViewHandleNVX>(device, pInfo);
}
VKAPI_ATTR uint64_t VKAPI_CALL vkGetImageViewHandle64NVX(VkDevice device, const VkImageViewHandleInfoNVX* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageViewHandle64NVX");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageViewHandle64NVX>(device, pInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetImageViewAddressNVX(VkDevice device, VkImageView imageView, VkImageViewAddressPropertiesNVX* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageViewAddressNVX");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageViewAddressNVX>(device, imageView, pProperties);
}
VKAPI_ATTR uint64_t VKAPI_CALL vkGetDeviceCombinedImageSamplerIndexNVX(VkDevice device, uint64_t imageViewIndex, uint64_t samplerIndex) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceCombinedImageSamplerIndexNVX");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceCombinedImageSamplerIndexNVX>(device, imageViewIndex, samplerIndex);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndirectCountAMD(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndirectCountAMD");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndirectCountAMD>(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexedIndirectCountAMD(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawIndexedIndirectCountAMD");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawIndexedIndirectCountAMD>(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetShaderInfoAMD(VkDevice device, VkPipeline pipeline, VkShaderStageFlagBits shaderStage, VkShaderInfoTypeAMD infoType, size_t* pInfoSize, void* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetShaderInfoAMD");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetShaderInfoAMD>(device, pipeline, shaderStage, infoType, pInfoSize, pInfo);
}
#if defined(VK_USE_PLATFORM_WIN32_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryWin32HandleNV(VkDevice device, VkDeviceMemory memory, VkExternalMemoryHandleTypeFlagsNV handleType, HANDLE* pHandle) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryWin32HandleNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryWin32HandleNV>(device, memory, handleType, pHandle);
}
#endif  // VK_USE_PLATFORM_WIN32_KHR
VKAPI_ATTR void VKAPI_CALL vkCmdBeginConditionalRenderingEXT(VkCommandBuffer commandBuffer, const VkConditionalRenderingBeginInfoEXT* pConditionalRenderingBegin) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginConditionalRenderingEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginConditionalRenderingEXT>(commandBuffer, pConditionalRenderingBegin);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndConditionalRenderingEXT(VkCommandBuffer commandBuffer) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndConditionalRenderingEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndConditionalRenderingEXT>(commandBuffer);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetViewportWScalingNV(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewportWScalingNV* pViewportWScalings) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetViewportWScalingNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetViewportWScalingNV>(commandBuffer, firstViewport, viewportCount, pViewportWScalings);
}
VKAPI_ATTR VkResult VKAPI_CALL vkDisplayPowerControlEXT(VkDevice device, VkDisplayKHR display, const VkDisplayPowerInfoEXT* pDisplayPowerInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDisplayPowerControlEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DisplayPowerControlEXT>(device, display, pDisplayPowerInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkRegisterDeviceEventEXT(VkDevice device, const VkDeviceEventInfoEXT* pDeviceEventInfo, const VkAllocationCallbacks* pAllocator, VkFence* pFence) {
    Timer timer(CPUTimingCategory::VkDevice, "vkRegisterDeviceEventEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::RegisterDeviceEventEXT>(device, pDeviceEventInfo, pAllocator, pFence);
}
VKAPI_ATTR VkResult VKAPI_CALL vkRegisterDisplayEventEXT(VkDevice device, VkDisplayKHR display, const VkDisplayEventInfoEXT* pDisplayEventInfo, const VkAllocationCallbacks* pAllocator, VkFence* pFence) {
    Timer timer(CPUTimingCategory::VkDevice, "vkRegisterDisplayEventEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::RegisterDisplayEventEXT>(device, display, pDisplayEventInfo, pAllocator, pFence);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSwapchainCounterEXT(VkDevice device, VkSwapchainKHR swapchain, VkSurfaceCounterFlagBitsEXT counter, uint64_t* pCounterValue) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSwapchainCounterEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSwapchainCounterEXT>(device, swapchain, counter, pCounterValue);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetRefreshCycleDurationGOOGLE(VkDevice device, VkSwapchainKHR swapchain, VkRefreshCycleDurationGOOGLE* pDisplayTimingProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetRefreshCycleDurationGOOGLE");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetRefreshCycleDurationGOOGLE>(device, swapchain, pDisplayTimingProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPastPresentationTimingGOOGLE(VkDevice device, VkSwapchainKHR swapchain, uint32_t* pPresentationTimingCount, VkPastPresentationTimingGOOGLE* pPresentationTimings) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPastPresentationTimingGOOGLE");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPastPresentationTimingGOOGLE>(device, swapchain, pPresentationTimingCount, pPresentationTimings);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDiscardRectangleEXT(VkCommandBuffer commandBuffer, uint32_t firstDiscardRectangle, uint32_t discardRectangleCount, const VkRect2D* pDiscardRectangles) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDiscardRectangleEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDiscardRectangleEXT>(commandBuffer, firstDiscardRectangle, discardRectangleCount, pDiscardRectangles);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDiscardRectangleEnableEXT(VkCommandBuffer commandBuffer, VkBool32 discardRectangleEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDiscardRectangleEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDiscardRectangleEnableEXT>(commandBuffer, discardRectangleEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDiscardRectangleModeEXT(VkCommandBuffer commandBuffer, VkDiscardRectangleModeEXT discardRectangleMode) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDiscardRectangleModeEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDiscardRectangleModeEXT>(commandBuffer, discardRectangleMode);
}
VKAPI_ATTR void VKAPI_CALL vkSetHdrMetadataEXT(VkDevice device, uint32_t swapchainCount, const VkSwapchainKHR* pSwapchains, const VkHdrMetadataEXT* pMetadata) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetHdrMetadataEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetHdrMetadataEXT>(device, swapchainCount, pSwapchains, pMetadata);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSetDebugUtilsObjectNameEXT(VkDevice device, const VkDebugUtilsObjectNameInfoEXT* pNameInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetDebugUtilsObjectNameEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetDebugUtilsObjectNameEXT>(device, pNameInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSetDebugUtilsObjectTagEXT(VkDevice device, const VkDebugUtilsObjectTagInfoEXT* pTagInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetDebugUtilsObjectTagEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetDebugUtilsObjectTagEXT>(device, pTagInfo);
}
VKAPI_ATTR void VKAPI_CALL vkQueueBeginDebugUtilsLabelEXT(VkQueue queue, const VkDebugUtilsLabelEXT* pLabelInfo) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueBeginDebugUtilsLabelEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueBeginDebugUtilsLabelEXT>(queue, pLabelInfo);
}
VKAPI_ATTR void VKAPI_CALL vkQueueEndDebugUtilsLabelEXT(VkQueue queue) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueEndDebugUtilsLabelEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueEndDebugUtilsLabelEXT>(queue);
}
VKAPI_ATTR void VKAPI_CALL vkQueueInsertDebugUtilsLabelEXT(VkQueue queue, const VkDebugUtilsLabelEXT* pLabelInfo) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueInsertDebugUtilsLabelEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueInsertDebugUtilsLabelEXT>(queue, pLabelInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginDebugUtilsLabelEXT(VkCommandBuffer commandBuffer, const VkDebugUtilsLabelEXT* pLabelInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginDebugUtilsLabelEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginDebugUtilsLabelEXT>(commandBuffer, pLabelInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndDebugUtilsLabelEXT(VkCommandBuffer commandBuffer) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndDebugUtilsLabelEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndDebugUtilsLabelEXT>(commandBuffer);
}
VKAPI_ATTR void VKAPI_CALL vkCmdInsertDebugUtilsLabelEXT(VkCommandBuffer commandBuffer, const VkDebugUtilsLabelEXT* pLabelInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdInsertDebugUtilsLabelEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdInsertDebugUtilsLabelEXT>(commandBuffer, pLabelInfo);
}
#if defined(VK_USE_PLATFORM_ANDROID_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkGetAndroidHardwareBufferPropertiesANDROID(VkDevice device, const struct AHardwareBuffer* buffer, VkAndroidHardwareBufferPropertiesANDROID* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetAndroidHardwareBufferPropertiesANDROID");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetAndroidHardwareBufferPropertiesANDROID>(device, buffer, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryAndroidHardwareBufferANDROID(VkDevice device, const VkMemoryGetAndroidHardwareBufferInfoANDROID* pInfo, struct AHardwareBuffer** pBuffer) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryAndroidHardwareBufferANDROID");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryAndroidHardwareBufferANDROID>(device, pInfo, pBuffer);
}
#endif  // VK_USE_PLATFORM_ANDROID_KHR
#if defined(VK_ENABLE_BETA_EXTENSIONS)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateExecutionGraphPipelinesAMDX(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkExecutionGraphPipelineCreateInfoAMDX* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateExecutionGraphPipelinesAMDX");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateExecutionGraphPipelinesAMDX>(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetExecutionGraphPipelineScratchSizeAMDX(VkDevice device, VkPipeline executionGraph, VkExecutionGraphPipelineScratchSizeAMDX* pSizeInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetExecutionGraphPipelineScratchSizeAMDX");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetExecutionGraphPipelineScratchSizeAMDX>(device, executionGraph, pSizeInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetExecutionGraphPipelineNodeIndexAMDX(VkDevice device, VkPipeline executionGraph, const VkPipelineShaderStageNodeCreateInfoAMDX* pNodeInfo, uint32_t* pNodeIndex) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetExecutionGraphPipelineNodeIndexAMDX");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetExecutionGraphPipelineNodeIndexAMDX>(device, executionGraph, pNodeInfo, pNodeIndex);
}
VKAPI_ATTR void VKAPI_CALL vkCmdInitializeGraphScratchMemoryAMDX(VkCommandBuffer commandBuffer, VkPipeline executionGraph, VkDeviceAddress scratch, VkDeviceSize scratchSize) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdInitializeGraphScratchMemoryAMDX");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdInitializeGraphScratchMemoryAMDX>(commandBuffer, executionGraph, scratch, scratchSize);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDispatchGraphAMDX(VkCommandBuffer commandBuffer, VkDeviceAddress scratch, VkDeviceSize scratchSize, const VkDispatchGraphCountInfoAMDX* pCountInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDispatchGraphAMDX");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDispatchGraphAMDX>(commandBuffer, scratch, scratchSize, pCountInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDispatchGraphIndirectAMDX(VkCommandBuffer commandBuffer, VkDeviceAddress scratch, VkDeviceSize scratchSize, const VkDispatchGraphCountInfoAMDX* pCountInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDispatchGraphIndirectAMDX");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDispatchGraphIndirectAMDX>(commandBuffer, scratch, scratchSize, pCountInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDispatchGraphIndirectCountAMDX(VkCommandBuffer commandBuffer, VkDeviceAddress scratch, VkDeviceSize scratchSize, VkDeviceAddress countInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDispatchGraphIndirectCountAMDX");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDispatchGraphIndirectCountAMDX>(commandBuffer, scratch, scratchSize, countInfo);
}
#endif  // VK_ENABLE_BETA_EXTENSIONS
VKAPI_ATTR VkResult VKAPI_CALL vkWriteSamplerDescriptorsEXT(VkDevice device, uint32_t samplerCount, const VkSamplerCreateInfo* pSamplers, const VkHostAddressRangeEXT* pDescriptors) {
    Timer timer(CPUTimingCategory::VkDevice, "vkWriteSamplerDescriptorsEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::WriteSamplerDescriptorsEXT>(device, samplerCount, pSamplers, pDescriptors);
}
VKAPI_ATTR VkResult VKAPI_CALL vkWriteResourceDescriptorsEXT(VkDevice device, uint32_t resourceCount, const VkResourceDescriptorInfoEXT* pResources, const VkHostAddressRangeEXT* pDescriptors) {
    Timer timer(CPUTimingCategory::VkDevice, "vkWriteResourceDescriptorsEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::WriteResourceDescriptorsEXT>(device, resourceCount, pResources, pDescriptors);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindSamplerHeapEXT(VkCommandBuffer commandBuffer, const VkBindHeapInfoEXT* pBindInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindSamplerHeapEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindSamplerHeapEXT>(commandBuffer, pBindInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindResourceHeapEXT(VkCommandBuffer commandBuffer, const VkBindHeapInfoEXT* pBindInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindResourceHeapEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindResourceHeapEXT>(commandBuffer, pBindInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPushDataEXT(VkCommandBuffer commandBuffer, const VkPushDataInfoEXT* pPushDataInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPushDataEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPushDataEXT>(commandBuffer, pPushDataInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetImageOpaqueCaptureDataEXT(VkDevice device, uint32_t imageCount, const VkImage* pImages, VkHostAddressRangeEXT* pDatas) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageOpaqueCaptureDataEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageOpaqueCaptureDataEXT>(device, imageCount, pImages, pDatas);
}
VKAPI_ATTR VkResult VKAPI_CALL vkRegisterCustomBorderColorEXT(VkDevice device, const VkSamplerCustomBorderColorCreateInfoEXT* pBorderColor, VkBool32 requestIndex, uint32_t* pIndex) {
    Timer timer(CPUTimingCategory::VkDevice, "vkRegisterCustomBorderColorEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::RegisterCustomBorderColorEXT>(device, pBorderColor, requestIndex, pIndex);
}
VKAPI_ATTR void VKAPI_CALL vkUnregisterCustomBorderColorEXT(VkDevice device, uint32_t index) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUnregisterCustomBorderColorEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UnregisterCustomBorderColorEXT>(device, index);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetTensorOpaqueCaptureDataARM(VkDevice device, uint32_t tensorCount, const VkTensorARM* pTensors, VkHostAddressRangeEXT* pDatas) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetTensorOpaqueCaptureDataARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetTensorOpaqueCaptureDataARM>(device, tensorCount, pTensors, pDatas);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetSampleLocationsEXT(VkCommandBuffer commandBuffer, const VkSampleLocationsInfoEXT* pSampleLocationsInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetSampleLocationsEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetSampleLocationsEXT>(commandBuffer, pSampleLocationsInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetImageDrmFormatModifierPropertiesEXT(VkDevice device, VkImage image, VkImageDrmFormatModifierPropertiesEXT* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageDrmFormatModifierPropertiesEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageDrmFormatModifierPropertiesEXT>(device, image, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateValidationCacheEXT(VkDevice device, const VkValidationCacheCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkValidationCacheEXT* pValidationCache) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateValidationCacheEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateValidationCacheEXT>(device, pCreateInfo, pAllocator, pValidationCache);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyValidationCacheEXT(VkDevice device, VkValidationCacheEXT validationCache, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyValidationCacheEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyValidationCacheEXT>(device, validationCache, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkMergeValidationCachesEXT(VkDevice device, VkValidationCacheEXT dstCache, uint32_t srcCacheCount, const VkValidationCacheEXT* pSrcCaches) {
    Timer timer(CPUTimingCategory::VkDevice, "vkMergeValidationCachesEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::MergeValidationCachesEXT>(device, dstCache, srcCacheCount, pSrcCaches);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetValidationCacheDataEXT(VkDevice device, VkValidationCacheEXT validationCache, size_t* pDataSize, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetValidationCacheDataEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetValidationCacheDataEXT>(device, validationCache, pDataSize, pData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindShadingRateImageNV(VkCommandBuffer commandBuffer, VkImageView imageView, VkImageLayout imageLayout) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindShadingRateImageNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindShadingRateImageNV>(commandBuffer, imageView, imageLayout);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetViewportShadingRatePaletteNV(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkShadingRatePaletteNV* pShadingRatePalettes) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetViewportShadingRatePaletteNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetViewportShadingRatePaletteNV>(commandBuffer, firstViewport, viewportCount, pShadingRatePalettes);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetCoarseSampleOrderNV(VkCommandBuffer commandBuffer, VkCoarseSampleOrderTypeNV sampleOrderType, uint32_t customSampleOrderCount, const VkCoarseSampleOrderCustomNV* pCustomSampleOrders) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetCoarseSampleOrderNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetCoarseSampleOrderNV>(commandBuffer, sampleOrderType, customSampleOrderCount, pCustomSampleOrders);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateAccelerationStructureNV(VkDevice device, const VkAccelerationStructureCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkAccelerationStructureNV* pAccelerationStructure) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateAccelerationStructureNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateAccelerationStructureNV>(device, pCreateInfo, pAllocator, pAccelerationStructure);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyAccelerationStructureNV(VkDevice device, VkAccelerationStructureNV accelerationStructure, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyAccelerationStructureNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyAccelerationStructureNV>(device, accelerationStructure, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkGetAccelerationStructureMemoryRequirementsNV(VkDevice device, const VkAccelerationStructureMemoryRequirementsInfoNV* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetAccelerationStructureMemoryRequirementsNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetAccelerationStructureMemoryRequirementsNV>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindAccelerationStructureMemoryNV(VkDevice device, uint32_t bindInfoCount, const VkBindAccelerationStructureMemoryInfoNV* pBindInfos) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindAccelerationStructureMemoryNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindAccelerationStructureMemoryNV>(device, bindInfoCount, pBindInfos);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBuildAccelerationStructureNV(VkCommandBuffer commandBuffer, const VkAccelerationStructureInfoNV* pInfo, VkBuffer instanceData, VkDeviceSize instanceOffset, VkBool32 update, VkAccelerationStructureNV dst, VkAccelerationStructureNV src, VkBuffer scratch, VkDeviceSize scratchOffset) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBuildAccelerationStructureNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBuildAccelerationStructureNV>(commandBuffer, pInfo, instanceData, instanceOffset, update, dst, src, scratch, scratchOffset);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyAccelerationStructureNV(VkCommandBuffer commandBuffer, VkAccelerationStructureNV dst, VkAccelerationStructureNV src, VkCopyAccelerationStructureModeKHR mode) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyAccelerationStructureNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyAccelerationStructureNV>(commandBuffer, dst, src, mode);
}
VKAPI_ATTR void VKAPI_CALL vkCmdTraceRaysNV(VkCommandBuffer commandBuffer, VkBuffer raygenShaderBindingTableBuffer, VkDeviceSize raygenShaderBindingOffset, VkBuffer missShaderBindingTableBuffer, VkDeviceSize missShaderBindingOffset, VkDeviceSize missShaderBindingStride, VkBuffer hitShaderBindingTableBuffer, VkDeviceSize hitShaderBindingOffset, VkDeviceSize hitShaderBindingStride, VkBuffer callableShaderBindingTableBuffer, VkDeviceSize callableShaderBindingOffset, VkDeviceSize callableShaderBindingStride, uint32_t width, uint32_t height, uint32_t depth) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdTraceRaysNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdTraceRaysNV>(commandBuffer, raygenShaderBindingTableBuffer, raygenShaderBindingOffset, missShaderBindingTableBuffer, missShaderBindingOffset, missShaderBindingStride, hitShaderBindingTableBuffer, hitShaderBindingOffset, hitShaderBindingStride, callableShaderBindingTableBuffer, callableShaderBindingOffset, callableShaderBindingStride, width, height, depth);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateRayTracingPipelinesNV(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkRayTracingPipelineCreateInfoNV* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateRayTracingPipelinesNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateRayTracingPipelinesNV>(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetRayTracingShaderGroupHandlesKHR(VkDevice device, VkPipeline pipeline, uint32_t firstGroup, uint32_t groupCount, size_t dataSize, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetRayTracingShaderGroupHandlesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetRayTracingShaderGroupHandlesKHR>(device, pipeline, firstGroup, groupCount, dataSize, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetRayTracingShaderGroupHandlesNV(VkDevice device, VkPipeline pipeline, uint32_t firstGroup, uint32_t groupCount, size_t dataSize, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetRayTracingShaderGroupHandlesNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetRayTracingShaderGroupHandlesNV>(device, pipeline, firstGroup, groupCount, dataSize, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetAccelerationStructureHandleNV(VkDevice device, VkAccelerationStructureNV accelerationStructure, size_t dataSize, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetAccelerationStructureHandleNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetAccelerationStructureHandleNV>(device, accelerationStructure, dataSize, pData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWriteAccelerationStructuresPropertiesNV(VkCommandBuffer commandBuffer, uint32_t accelerationStructureCount, const VkAccelerationStructureNV* pAccelerationStructures, VkQueryType queryType, VkQueryPool queryPool, uint32_t firstQuery) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWriteAccelerationStructuresPropertiesNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWriteAccelerationStructuresPropertiesNV>(commandBuffer, accelerationStructureCount, pAccelerationStructures, queryType, queryPool, firstQuery);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCompileDeferredNV(VkDevice device, VkPipeline pipeline, uint32_t shader) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCompileDeferredNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CompileDeferredNV>(device, pipeline, shader);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryHostPointerPropertiesEXT(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, const void* pHostPointer, VkMemoryHostPointerPropertiesEXT* pMemoryHostPointerProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryHostPointerPropertiesEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryHostPointerPropertiesEXT>(device, handleType, pHostPointer, pMemoryHostPointerProperties);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWriteBufferMarkerAMD(VkCommandBuffer commandBuffer, VkPipelineStageFlagBits pipelineStage, VkBuffer dstBuffer, VkDeviceSize dstOffset, uint32_t marker) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWriteBufferMarkerAMD");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWriteBufferMarkerAMD>(commandBuffer, pipelineStage, dstBuffer, dstOffset, marker);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWriteBufferMarker2AMD(VkCommandBuffer commandBuffer, VkPipelineStageFlags2 stage, VkBuffer dstBuffer, VkDeviceSize dstOffset, uint32_t marker) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWriteBufferMarker2AMD");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWriteBufferMarker2AMD>(commandBuffer, stage, dstBuffer, dstOffset, marker);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetCalibratedTimestampsEXT(VkDevice device, uint32_t timestampCount, const VkCalibratedTimestampInfoKHR* pTimestampInfos, uint64_t* pTimestamps, uint64_t* pMaxDeviation) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetCalibratedTimestampsEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetCalibratedTimestampsEXT>(device, timestampCount, pTimestampInfos, pTimestamps, pMaxDeviation);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawMeshTasksNV(VkCommandBuffer commandBuffer, uint32_t taskCount, uint32_t firstTask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawMeshTasksNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawMeshTasksNV>(commandBuffer, taskCount, firstTask);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawMeshTasksIndirectNV(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawMeshTasksIndirectNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawMeshTasksIndirectNV>(commandBuffer, buffer, offset, drawCount, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawMeshTasksIndirectCountNV(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawMeshTasksIndirectCountNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawMeshTasksIndirectCountNV>(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetExclusiveScissorEnableNV(VkCommandBuffer commandBuffer, uint32_t firstExclusiveScissor, uint32_t exclusiveScissorCount, const VkBool32* pExclusiveScissorEnables) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetExclusiveScissorEnableNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetExclusiveScissorEnableNV>(commandBuffer, firstExclusiveScissor, exclusiveScissorCount, pExclusiveScissorEnables);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetExclusiveScissorNV(VkCommandBuffer commandBuffer, uint32_t firstExclusiveScissor, uint32_t exclusiveScissorCount, const VkRect2D* pExclusiveScissors) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetExclusiveScissorNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetExclusiveScissorNV>(commandBuffer, firstExclusiveScissor, exclusiveScissorCount, pExclusiveScissors);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetCheckpointNV(VkCommandBuffer commandBuffer, const void* pCheckpointMarker) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetCheckpointNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetCheckpointNV>(commandBuffer, pCheckpointMarker);
}
VKAPI_ATTR void VKAPI_CALL vkGetQueueCheckpointDataNV(VkQueue queue, uint32_t* pCheckpointDataCount, VkCheckpointDataNV* pCheckpointData) {
    Timer timer(CPUTimingCategory::VkQueue, "vkGetQueueCheckpointDataNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetQueueCheckpointDataNV>(queue, pCheckpointDataCount, pCheckpointData);
}
VKAPI_ATTR void VKAPI_CALL vkGetQueueCheckpointData2NV(VkQueue queue, uint32_t* pCheckpointDataCount, VkCheckpointData2NV* pCheckpointData) {
    Timer timer(CPUTimingCategory::VkQueue, "vkGetQueueCheckpointData2NV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetQueueCheckpointData2NV>(queue, pCheckpointDataCount, pCheckpointData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSetSwapchainPresentTimingQueueSizeEXT(VkDevice device, VkSwapchainKHR swapchain, uint32_t size) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetSwapchainPresentTimingQueueSizeEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetSwapchainPresentTimingQueueSizeEXT>(device, swapchain, size);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSwapchainTimingPropertiesEXT(VkDevice device, VkSwapchainKHR swapchain, VkSwapchainTimingPropertiesEXT* pSwapchainTimingProperties, uint64_t* pSwapchainTimingPropertiesCounter) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSwapchainTimingPropertiesEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSwapchainTimingPropertiesEXT>(device, swapchain, pSwapchainTimingProperties, pSwapchainTimingPropertiesCounter);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSwapchainTimeDomainPropertiesEXT(VkDevice device, VkSwapchainKHR swapchain, VkSwapchainTimeDomainPropertiesEXT* pSwapchainTimeDomainProperties, uint64_t* pTimeDomainsCounter) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSwapchainTimeDomainPropertiesEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSwapchainTimeDomainPropertiesEXT>(device, swapchain, pSwapchainTimeDomainProperties, pTimeDomainsCounter);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPastPresentationTimingEXT(VkDevice device, const VkPastPresentationTimingInfoEXT* pPastPresentationTimingInfo, VkPastPresentationTimingPropertiesEXT* pPastPresentationTimingProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPastPresentationTimingEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPastPresentationTimingEXT>(device, pPastPresentationTimingInfo, pPastPresentationTimingProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkInitializePerformanceApiINTEL(VkDevice device, const VkInitializePerformanceApiInfoINTEL* pInitializeInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkInitializePerformanceApiINTEL");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::InitializePerformanceApiINTEL>(device, pInitializeInfo);
}
VKAPI_ATTR void VKAPI_CALL vkUninitializePerformanceApiINTEL(VkDevice device) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUninitializePerformanceApiINTEL");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UninitializePerformanceApiINTEL>(device);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCmdSetPerformanceMarkerINTEL(VkCommandBuffer commandBuffer, const VkPerformanceMarkerInfoINTEL* pMarkerInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetPerformanceMarkerINTEL");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetPerformanceMarkerINTEL>(commandBuffer, pMarkerInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCmdSetPerformanceStreamMarkerINTEL(VkCommandBuffer commandBuffer, const VkPerformanceStreamMarkerInfoINTEL* pMarkerInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetPerformanceStreamMarkerINTEL");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetPerformanceStreamMarkerINTEL>(commandBuffer, pMarkerInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCmdSetPerformanceOverrideINTEL(VkCommandBuffer commandBuffer, const VkPerformanceOverrideInfoINTEL* pOverrideInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetPerformanceOverrideINTEL");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetPerformanceOverrideINTEL>(commandBuffer, pOverrideInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkAcquirePerformanceConfigurationINTEL(VkDevice device, const VkPerformanceConfigurationAcquireInfoINTEL* pAcquireInfo, VkPerformanceConfigurationINTEL* pConfiguration) {
    Timer timer(CPUTimingCategory::VkDevice, "vkAcquirePerformanceConfigurationINTEL");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::AcquirePerformanceConfigurationINTEL>(device, pAcquireInfo, pConfiguration);
}
VKAPI_ATTR VkResult VKAPI_CALL vkReleasePerformanceConfigurationINTEL(VkDevice device, VkPerformanceConfigurationINTEL configuration) {
    Timer timer(CPUTimingCategory::VkDevice, "vkReleasePerformanceConfigurationINTEL");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ReleasePerformanceConfigurationINTEL>(device, configuration);
}
VKAPI_ATTR VkResult VKAPI_CALL vkQueueSetPerformanceConfigurationINTEL(VkQueue queue, VkPerformanceConfigurationINTEL configuration) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueSetPerformanceConfigurationINTEL");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueSetPerformanceConfigurationINTEL>(queue, configuration);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPerformanceParameterINTEL(VkDevice device, VkPerformanceParameterTypeINTEL parameter, VkPerformanceValueINTEL* pValue) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPerformanceParameterINTEL");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPerformanceParameterINTEL>(device, parameter, pValue);
}
VKAPI_ATTR void VKAPI_CALL vkSetLocalDimmingAMD(VkDevice device, VkSwapchainKHR swapChain, VkBool32 localDimmingEnable) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetLocalDimmingAMD");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetLocalDimmingAMD>(device, swapChain, localDimmingEnable);
}
VKAPI_ATTR VkDeviceAddress VKAPI_CALL vkGetBufferDeviceAddressEXT(VkDevice device, const VkBufferDeviceAddressInfo* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetBufferDeviceAddressEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetBufferDeviceAddressEXT>(device, pInfo);
}
#if defined(VK_USE_PLATFORM_WIN32_KHR)
VKAPI_ATTR VkResult VKAPI_CALL vkAcquireFullScreenExclusiveModeEXT(VkDevice device, VkSwapchainKHR swapchain) {
    Timer timer(CPUTimingCategory::VkDevice, "vkAcquireFullScreenExclusiveModeEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::AcquireFullScreenExclusiveModeEXT>(device, swapchain);
}
VKAPI_ATTR VkResult VKAPI_CALL vkReleaseFullScreenExclusiveModeEXT(VkDevice device, VkSwapchainKHR swapchain) {
    Timer timer(CPUTimingCategory::VkDevice, "vkReleaseFullScreenExclusiveModeEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ReleaseFullScreenExclusiveModeEXT>(device, swapchain);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDeviceGroupSurfacePresentModes2EXT(VkDevice device, const VkPhysicalDeviceSurfaceInfo2KHR* pSurfaceInfo, VkDeviceGroupPresentModeFlagsKHR* pModes) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceGroupSurfacePresentModes2EXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceGroupSurfacePresentModes2EXT>(device, pSurfaceInfo, pModes);
}
#endif  // VK_USE_PLATFORM_WIN32_KHR
VKAPI_ATTR void VKAPI_CALL vkCmdSetLineStippleEXT(VkCommandBuffer commandBuffer, uint32_t lineStippleFactor, uint16_t lineStipplePattern) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetLineStippleEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetLineStippleEXT>(commandBuffer, lineStippleFactor, lineStipplePattern);
}
VKAPI_ATTR void VKAPI_CALL vkResetQueryPoolEXT(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount) {
    Timer timer(CPUTimingCategory::VkDevice, "vkResetQueryPoolEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ResetQueryPoolEXT>(device, queryPool, firstQuery, queryCount);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetCullModeEXT(VkCommandBuffer commandBuffer, VkCullModeFlags cullMode) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetCullModeEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetCullModeEXT>(commandBuffer, cullMode);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetFrontFaceEXT(VkCommandBuffer commandBuffer, VkFrontFace frontFace) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetFrontFaceEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetFrontFaceEXT>(commandBuffer, frontFace);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetPrimitiveTopologyEXT(VkCommandBuffer commandBuffer, VkPrimitiveTopology primitiveTopology) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetPrimitiveTopologyEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetPrimitiveTopologyEXT>(commandBuffer, primitiveTopology);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetViewportWithCountEXT(VkCommandBuffer commandBuffer, uint32_t viewportCount, const VkViewport* pViewports) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetViewportWithCountEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetViewportWithCountEXT>(commandBuffer, viewportCount, pViewports);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetScissorWithCountEXT(VkCommandBuffer commandBuffer, uint32_t scissorCount, const VkRect2D* pScissors) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetScissorWithCountEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetScissorWithCountEXT>(commandBuffer, scissorCount, pScissors);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindVertexBuffers2EXT(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets, const VkDeviceSize* pSizes, const VkDeviceSize* pStrides) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindVertexBuffers2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindVertexBuffers2EXT>(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets, pSizes, pStrides);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthTestEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthTestEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthTestEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthTestEnableEXT>(commandBuffer, depthTestEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthWriteEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthWriteEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthWriteEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthWriteEnableEXT>(commandBuffer, depthWriteEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthCompareOpEXT(VkCommandBuffer commandBuffer, VkCompareOp depthCompareOp) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthCompareOpEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthCompareOpEXT>(commandBuffer, depthCompareOp);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthBoundsTestEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthBoundsTestEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthBoundsTestEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthBoundsTestEnableEXT>(commandBuffer, depthBoundsTestEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilTestEnableEXT(VkCommandBuffer commandBuffer, VkBool32 stencilTestEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetStencilTestEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetStencilTestEnableEXT>(commandBuffer, stencilTestEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetStencilOpEXT(VkCommandBuffer commandBuffer, VkStencilFaceFlags faceMask, VkStencilOp failOp, VkStencilOp passOp, VkStencilOp depthFailOp, VkCompareOp compareOp) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetStencilOpEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetStencilOpEXT>(commandBuffer, faceMask, failOp, passOp, depthFailOp, compareOp);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyMemoryToImageEXT(VkDevice device, const VkCopyMemoryToImageInfo* pCopyMemoryToImageInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyMemoryToImageEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyMemoryToImageEXT>(device, pCopyMemoryToImageInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyImageToMemoryEXT(VkDevice device, const VkCopyImageToMemoryInfo* pCopyImageToMemoryInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyImageToMemoryEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyImageToMemoryEXT>(device, pCopyImageToMemoryInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyImageToImageEXT(VkDevice device, const VkCopyImageToImageInfo* pCopyImageToImageInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyImageToImageEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyImageToImageEXT>(device, pCopyImageToImageInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkTransitionImageLayoutEXT(VkDevice device, uint32_t transitionCount, const VkHostImageLayoutTransitionInfo* pTransitions) {
    Timer timer(CPUTimingCategory::VkDevice, "vkTransitionImageLayoutEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::TransitionImageLayoutEXT>(device, transitionCount, pTransitions);
}
VKAPI_ATTR void VKAPI_CALL vkGetImageSubresourceLayout2EXT(VkDevice device, VkImage image, const VkImageSubresource2* pSubresource, VkSubresourceLayout2* pLayout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageSubresourceLayout2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageSubresourceLayout2EXT>(device, image, pSubresource, pLayout);
}
VKAPI_ATTR VkResult VKAPI_CALL vkReleaseSwapchainImagesEXT(VkDevice device, const VkReleaseSwapchainImagesInfoKHR* pReleaseInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkReleaseSwapchainImagesEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ReleaseSwapchainImagesEXT>(device, pReleaseInfo);
}
VKAPI_ATTR void VKAPI_CALL vkGetGeneratedCommandsMemoryRequirementsNV(VkDevice device, const VkGeneratedCommandsMemoryRequirementsInfoNV* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetGeneratedCommandsMemoryRequirementsNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetGeneratedCommandsMemoryRequirementsNV>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPreprocessGeneratedCommandsNV(VkCommandBuffer commandBuffer, const VkGeneratedCommandsInfoNV* pGeneratedCommandsInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPreprocessGeneratedCommandsNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPreprocessGeneratedCommandsNV>(commandBuffer, pGeneratedCommandsInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdExecuteGeneratedCommandsNV(VkCommandBuffer commandBuffer, VkBool32 isPreprocessed, const VkGeneratedCommandsInfoNV* pGeneratedCommandsInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdExecuteGeneratedCommandsNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdExecuteGeneratedCommandsNV>(commandBuffer, isPreprocessed, pGeneratedCommandsInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindPipelineShaderGroupNV(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline, uint32_t groupIndex) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindPipelineShaderGroupNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindPipelineShaderGroupNV>(commandBuffer, pipelineBindPoint, pipeline, groupIndex);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateIndirectCommandsLayoutNV(VkDevice device, const VkIndirectCommandsLayoutCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkIndirectCommandsLayoutNV* pIndirectCommandsLayout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateIndirectCommandsLayoutNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateIndirectCommandsLayoutNV>(device, pCreateInfo, pAllocator, pIndirectCommandsLayout);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyIndirectCommandsLayoutNV(VkDevice device, VkIndirectCommandsLayoutNV indirectCommandsLayout, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyIndirectCommandsLayoutNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyIndirectCommandsLayoutNV>(device, indirectCommandsLayout, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthBias2EXT(VkCommandBuffer commandBuffer, const VkDepthBiasInfoEXT* pDepthBiasInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthBias2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthBias2EXT>(commandBuffer, pDepthBiasInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreatePrivateDataSlotEXT(VkDevice device, const VkPrivateDataSlotCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPrivateDataSlot* pPrivateDataSlot) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreatePrivateDataSlotEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreatePrivateDataSlotEXT>(device, pCreateInfo, pAllocator, pPrivateDataSlot);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyPrivateDataSlotEXT(VkDevice device, VkPrivateDataSlot privateDataSlot, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyPrivateDataSlotEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyPrivateDataSlotEXT>(device, privateDataSlot, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSetPrivateDataEXT(VkDevice device, VkObjectType objectType, uint64_t objectHandle, VkPrivateDataSlot privateDataSlot, uint64_t data) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetPrivateDataEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetPrivateDataEXT>(device, objectType, objectHandle, privateDataSlot, data);
}
VKAPI_ATTR void VKAPI_CALL vkGetPrivateDataEXT(VkDevice device, VkObjectType objectType, uint64_t objectHandle, VkPrivateDataSlot privateDataSlot, uint64_t* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPrivateDataEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPrivateDataEXT>(device, objectType, objectHandle, privateDataSlot, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkQueueSetPerfHintQCOM(VkQueue queue, const VkPerfHintInfoQCOM* pPerfHintInfo) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueSetPerfHintQCOM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueSetPerfHintQCOM>(queue, pPerfHintInfo);
}
#if defined(VK_ENABLE_BETA_EXTENSIONS)
VKAPI_ATTR VkResult VKAPI_CALL vkCreateCudaModuleNV(VkDevice device, const VkCudaModuleCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCudaModuleNV* pModule) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateCudaModuleNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateCudaModuleNV>(device, pCreateInfo, pAllocator, pModule);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetCudaModuleCacheNV(VkDevice device, VkCudaModuleNV module, size_t* pCacheSize, void* pCacheData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetCudaModuleCacheNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetCudaModuleCacheNV>(device, module, pCacheSize, pCacheData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateCudaFunctionNV(VkDevice device, const VkCudaFunctionCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCudaFunctionNV* pFunction) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateCudaFunctionNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateCudaFunctionNV>(device, pCreateInfo, pAllocator, pFunction);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyCudaModuleNV(VkDevice device, VkCudaModuleNV module, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyCudaModuleNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyCudaModuleNV>(device, module, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyCudaFunctionNV(VkDevice device, VkCudaFunctionNV function, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyCudaFunctionNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyCudaFunctionNV>(device, function, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCudaLaunchKernelNV(VkCommandBuffer commandBuffer, const VkCudaLaunchInfoNV* pLaunchInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCudaLaunchKernelNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCudaLaunchKernelNV>(commandBuffer, pLaunchInfo);
}
#endif  // VK_ENABLE_BETA_EXTENSIONS
VKAPI_ATTR void VKAPI_CALL vkCmdDispatchTileQCOM(VkCommandBuffer commandBuffer, const VkDispatchTileInfoQCOM* pDispatchTileInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDispatchTileQCOM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDispatchTileQCOM>(commandBuffer, pDispatchTileInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginPerTileExecutionQCOM(VkCommandBuffer commandBuffer, const VkPerTileBeginInfoQCOM* pPerTileBeginInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginPerTileExecutionQCOM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginPerTileExecutionQCOM>(commandBuffer, pPerTileBeginInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndPerTileExecutionQCOM(VkCommandBuffer commandBuffer, const VkPerTileEndInfoQCOM* pPerTileEndInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndPerTileExecutionQCOM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndPerTileExecutionQCOM>(commandBuffer, pPerTileEndInfo);
}
#if defined(VK_USE_PLATFORM_METAL_EXT)
VKAPI_ATTR void VKAPI_CALL vkExportMetalObjectsEXT(VkDevice device, VkExportMetalObjectsInfoEXT* pMetalObjectsInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkExportMetalObjectsEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ExportMetalObjectsEXT>(device, pMetalObjectsInfo);
}
#endif  // VK_USE_PLATFORM_METAL_EXT
VKAPI_ATTR void VKAPI_CALL vkGetDescriptorSetLayoutSizeEXT(VkDevice device, VkDescriptorSetLayout layout, VkDeviceSize* pLayoutSizeInBytes) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDescriptorSetLayoutSizeEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDescriptorSetLayoutSizeEXT>(device, layout, pLayoutSizeInBytes);
}
VKAPI_ATTR void VKAPI_CALL vkGetDescriptorSetLayoutBindingOffsetEXT(VkDevice device, VkDescriptorSetLayout layout, uint32_t binding, VkDeviceSize* pOffset) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDescriptorSetLayoutBindingOffsetEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDescriptorSetLayoutBindingOffsetEXT>(device, layout, binding, pOffset);
}
VKAPI_ATTR void VKAPI_CALL vkGetDescriptorEXT(VkDevice device, const VkDescriptorGetInfoEXT* pDescriptorInfo, size_t dataSize, void* pDescriptor) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDescriptorEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDescriptorEXT>(device, pDescriptorInfo, dataSize, pDescriptor);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindDescriptorBuffersEXT(VkCommandBuffer commandBuffer, uint32_t bufferCount, const VkDescriptorBufferBindingInfoEXT* pBindingInfos) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindDescriptorBuffersEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindDescriptorBuffersEXT>(commandBuffer, bufferCount, pBindingInfos);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDescriptorBufferOffsetsEXT(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t setCount, const uint32_t* pBufferIndices, const VkDeviceSize* pOffsets) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDescriptorBufferOffsetsEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDescriptorBufferOffsetsEXT>(commandBuffer, pipelineBindPoint, layout, firstSet, setCount, pBufferIndices, pOffsets);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindDescriptorBufferEmbeddedSamplersEXT(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t set) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindDescriptorBufferEmbeddedSamplersEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindDescriptorBufferEmbeddedSamplersEXT>(commandBuffer, pipelineBindPoint, layout, set);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetBufferOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkBufferCaptureDescriptorDataInfoEXT* pInfo, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetBufferOpaqueCaptureDescriptorDataEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetBufferOpaqueCaptureDescriptorDataEXT>(device, pInfo, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetImageOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkImageCaptureDescriptorDataInfoEXT* pInfo, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageOpaqueCaptureDescriptorDataEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageOpaqueCaptureDescriptorDataEXT>(device, pInfo, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetImageViewOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkImageViewCaptureDescriptorDataInfoEXT* pInfo, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetImageViewOpaqueCaptureDescriptorDataEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetImageViewOpaqueCaptureDescriptorDataEXT>(device, pInfo, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSamplerOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkSamplerCaptureDescriptorDataInfoEXT* pInfo, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSamplerOpaqueCaptureDescriptorDataEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSamplerOpaqueCaptureDescriptorDataEXT>(device, pInfo, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT(VkDevice device, const VkAccelerationStructureCaptureDescriptorDataInfoEXT* pInfo, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetAccelerationStructureOpaqueCaptureDescriptorDataEXT>(device, pInfo, pData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetFragmentShadingRateEnumNV(VkCommandBuffer commandBuffer, VkFragmentShadingRateNV shadingRate, const VkFragmentShadingRateCombinerOpKHR combinerOps[2]) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetFragmentShadingRateEnumNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetFragmentShadingRateEnumNV>(commandBuffer, shadingRate, combinerOps);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDeviceFaultInfoEXT(VkDevice device, VkDeviceFaultCountsEXT* pFaultCounts, VkDeviceFaultInfoEXT* pFaultInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceFaultInfoEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceFaultInfoEXT>(device, pFaultCounts, pFaultInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetVertexInputEXT(VkCommandBuffer commandBuffer, uint32_t vertexBindingDescriptionCount, const VkVertexInputBindingDescription2EXT* pVertexBindingDescriptions, uint32_t vertexAttributeDescriptionCount, const VkVertexInputAttributeDescription2EXT* pVertexAttributeDescriptions) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetVertexInputEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetVertexInputEXT>(commandBuffer, vertexBindingDescriptionCount, pVertexBindingDescriptions, vertexAttributeDescriptionCount, pVertexAttributeDescriptions);
}
#if defined(VK_USE_PLATFORM_FUCHSIA)
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryZirconHandleFUCHSIA(VkDevice device, const VkMemoryGetZirconHandleInfoFUCHSIA* pGetZirconHandleInfo, zx_handle_t* pZirconHandle) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryZirconHandleFUCHSIA");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryZirconHandleFUCHSIA>(device, pGetZirconHandleInfo, pZirconHandle);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryZirconHandlePropertiesFUCHSIA(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, zx_handle_t zirconHandle, VkMemoryZirconHandlePropertiesFUCHSIA* pMemoryZirconHandleProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryZirconHandlePropertiesFUCHSIA");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryZirconHandlePropertiesFUCHSIA>(device, handleType, zirconHandle, pMemoryZirconHandleProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkImportSemaphoreZirconHandleFUCHSIA(VkDevice device, const VkImportSemaphoreZirconHandleInfoFUCHSIA* pImportSemaphoreZirconHandleInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkImportSemaphoreZirconHandleFUCHSIA");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ImportSemaphoreZirconHandleFUCHSIA>(device, pImportSemaphoreZirconHandleInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetSemaphoreZirconHandleFUCHSIA(VkDevice device, const VkSemaphoreGetZirconHandleInfoFUCHSIA* pGetZirconHandleInfo, zx_handle_t* pZirconHandle) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetSemaphoreZirconHandleFUCHSIA");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetSemaphoreZirconHandleFUCHSIA>(device, pGetZirconHandleInfo, pZirconHandle);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateBufferCollectionFUCHSIA(VkDevice device, const VkBufferCollectionCreateInfoFUCHSIA* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBufferCollectionFUCHSIA* pCollection) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateBufferCollectionFUCHSIA");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateBufferCollectionFUCHSIA>(device, pCreateInfo, pAllocator, pCollection);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSetBufferCollectionImageConstraintsFUCHSIA(VkDevice device, VkBufferCollectionFUCHSIA collection, const VkImageConstraintsInfoFUCHSIA* pImageConstraintsInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetBufferCollectionImageConstraintsFUCHSIA");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetBufferCollectionImageConstraintsFUCHSIA>(device, collection, pImageConstraintsInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSetBufferCollectionBufferConstraintsFUCHSIA(VkDevice device, VkBufferCollectionFUCHSIA collection, const VkBufferConstraintsInfoFUCHSIA* pBufferConstraintsInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetBufferCollectionBufferConstraintsFUCHSIA");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetBufferCollectionBufferConstraintsFUCHSIA>(device, collection, pBufferConstraintsInfo);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyBufferCollectionFUCHSIA(VkDevice device, VkBufferCollectionFUCHSIA collection, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyBufferCollectionFUCHSIA");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyBufferCollectionFUCHSIA>(device, collection, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetBufferCollectionPropertiesFUCHSIA(VkDevice device, VkBufferCollectionFUCHSIA collection, VkBufferCollectionPropertiesFUCHSIA* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetBufferCollectionPropertiesFUCHSIA");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetBufferCollectionPropertiesFUCHSIA>(device, collection, pProperties);
}
#endif  // VK_USE_PLATFORM_FUCHSIA
VKAPI_ATTR VkResult VKAPI_CALL vkGetDeviceSubpassShadingMaxWorkgroupSizeHUAWEI(VkDevice device, VkRenderPass renderpass, VkExtent2D* pMaxWorkgroupSize) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceSubpassShadingMaxWorkgroupSizeHUAWEI");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceSubpassShadingMaxWorkgroupSizeHUAWEI>(device, renderpass, pMaxWorkgroupSize);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSubpassShadingHUAWEI(VkCommandBuffer commandBuffer) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSubpassShadingHUAWEI");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSubpassShadingHUAWEI>(commandBuffer);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindInvocationMaskHUAWEI(VkCommandBuffer commandBuffer, VkImageView imageView, VkImageLayout imageLayout) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindInvocationMaskHUAWEI");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindInvocationMaskHUAWEI>(commandBuffer, imageView, imageLayout);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryRemoteAddressNV(VkDevice device, const VkMemoryGetRemoteAddressInfoNV* pMemoryGetRemoteAddressInfo, VkRemoteAddressNV* pAddress) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryRemoteAddressNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryRemoteAddressNV>(device, pMemoryGetRemoteAddressInfo, pAddress);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetPipelinePropertiesEXT(VkDevice device, const VkPipelineInfoKHR* pPipelineInfo, VkBaseOutStructure* pPipelineProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPipelinePropertiesEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPipelinePropertiesEXT>(device, pPipelineInfo, pPipelineProperties);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetPatchControlPointsEXT(VkCommandBuffer commandBuffer, uint32_t patchControlPoints) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetPatchControlPointsEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetPatchControlPointsEXT>(commandBuffer, patchControlPoints);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetRasterizerDiscardEnableEXT(VkCommandBuffer commandBuffer, VkBool32 rasterizerDiscardEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetRasterizerDiscardEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetRasterizerDiscardEnableEXT>(commandBuffer, rasterizerDiscardEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthBiasEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthBiasEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthBiasEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthBiasEnableEXT>(commandBuffer, depthBiasEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetLogicOpEXT(VkCommandBuffer commandBuffer, VkLogicOp logicOp) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetLogicOpEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetLogicOpEXT>(commandBuffer, logicOp);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetPrimitiveRestartEnableEXT(VkCommandBuffer commandBuffer, VkBool32 primitiveRestartEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetPrimitiveRestartEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetPrimitiveRestartEnableEXT>(commandBuffer, primitiveRestartEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetColorWriteEnableEXT(VkCommandBuffer commandBuffer, uint32_t attachmentCount, const VkBool32* pColorWriteEnables) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetColorWriteEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetColorWriteEnableEXT>(commandBuffer, attachmentCount, pColorWriteEnables);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawMultiEXT(VkCommandBuffer commandBuffer, uint32_t drawCount, const VkMultiDrawInfoEXT* pVertexInfo, uint32_t instanceCount, uint32_t firstInstance, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawMultiEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawMultiEXT>(commandBuffer, drawCount, pVertexInfo, instanceCount, firstInstance, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawMultiIndexedEXT(VkCommandBuffer commandBuffer, uint32_t drawCount, const VkMultiDrawIndexedInfoEXT* pIndexInfo, uint32_t instanceCount, uint32_t firstInstance, uint32_t stride, const int32_t* pVertexOffset) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawMultiIndexedEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawMultiIndexedEXT>(commandBuffer, drawCount, pIndexInfo, instanceCount, firstInstance, stride, pVertexOffset);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateMicromapEXT(VkDevice device, const VkMicromapCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkMicromapEXT* pMicromap) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateMicromapEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateMicromapEXT>(device, pCreateInfo, pAllocator, pMicromap);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyMicromapEXT(VkDevice device, VkMicromapEXT micromap, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyMicromapEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyMicromapEXT>(device, micromap, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBuildMicromapsEXT(VkCommandBuffer commandBuffer, uint32_t infoCount, const VkMicromapBuildInfoEXT* pInfos) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBuildMicromapsEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBuildMicromapsEXT>(commandBuffer, infoCount, pInfos);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBuildMicromapsEXT(VkDevice device, VkDeferredOperationKHR deferredOperation, uint32_t infoCount, const VkMicromapBuildInfoEXT* pInfos) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBuildMicromapsEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BuildMicromapsEXT>(device, deferredOperation, infoCount, pInfos);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyMicromapEXT(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyMicromapInfoEXT* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyMicromapEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyMicromapEXT>(device, deferredOperation, pInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyMicromapToMemoryEXT(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyMicromapToMemoryInfoEXT* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyMicromapToMemoryEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyMicromapToMemoryEXT>(device, deferredOperation, pInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyMemoryToMicromapEXT(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyMemoryToMicromapInfoEXT* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyMemoryToMicromapEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyMemoryToMicromapEXT>(device, deferredOperation, pInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkWriteMicromapsPropertiesEXT(VkDevice device, uint32_t micromapCount, const VkMicromapEXT* pMicromaps, VkQueryType queryType, size_t dataSize, void* pData, size_t stride) {
    Timer timer(CPUTimingCategory::VkDevice, "vkWriteMicromapsPropertiesEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::WriteMicromapsPropertiesEXT>(device, micromapCount, pMicromaps, queryType, dataSize, pData, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyMicromapEXT(VkCommandBuffer commandBuffer, const VkCopyMicromapInfoEXT* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyMicromapEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyMicromapEXT>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyMicromapToMemoryEXT(VkCommandBuffer commandBuffer, const VkCopyMicromapToMemoryInfoEXT* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyMicromapToMemoryEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyMicromapToMemoryEXT>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyMemoryToMicromapEXT(VkCommandBuffer commandBuffer, const VkCopyMemoryToMicromapInfoEXT* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyMemoryToMicromapEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyMemoryToMicromapEXT>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWriteMicromapsPropertiesEXT(VkCommandBuffer commandBuffer, uint32_t micromapCount, const VkMicromapEXT* pMicromaps, VkQueryType queryType, VkQueryPool queryPool, uint32_t firstQuery) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWriteMicromapsPropertiesEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWriteMicromapsPropertiesEXT>(commandBuffer, micromapCount, pMicromaps, queryType, queryPool, firstQuery);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceMicromapCompatibilityEXT(VkDevice device, const VkMicromapVersionInfoEXT* pVersionInfo, VkAccelerationStructureCompatibilityKHR* pCompatibility) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceMicromapCompatibilityEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceMicromapCompatibilityEXT>(device, pVersionInfo, pCompatibility);
}
VKAPI_ATTR void VKAPI_CALL vkGetMicromapBuildSizesEXT(VkDevice device, VkAccelerationStructureBuildTypeKHR buildType, const VkMicromapBuildInfoEXT* pBuildInfo, VkMicromapBuildSizesInfoEXT* pSizeInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMicromapBuildSizesEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMicromapBuildSizesEXT>(device, buildType, pBuildInfo, pSizeInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawClusterHUAWEI(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawClusterHUAWEI");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawClusterHUAWEI>(commandBuffer, groupCountX, groupCountY, groupCountZ);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawClusterIndirectHUAWEI(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawClusterIndirectHUAWEI");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawClusterIndirectHUAWEI>(commandBuffer, buffer, offset);
}
VKAPI_ATTR void VKAPI_CALL vkSetDeviceMemoryPriorityEXT(VkDevice device, VkDeviceMemory memory, float priority) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetDeviceMemoryPriorityEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetDeviceMemoryPriorityEXT>(device, memory, priority);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDispatchParametersARM(VkCommandBuffer commandBuffer, const VkDispatchParametersARM* pDispatchParameters) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDispatchParametersARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDispatchParametersARM>(commandBuffer, pDispatchParameters);
}
VKAPI_ATTR void VKAPI_CALL vkGetDescriptorSetLayoutHostMappingInfoVALVE(VkDevice device, const VkDescriptorSetBindingReferenceVALVE* pBindingReference, VkDescriptorSetLayoutHostMappingInfoVALVE* pHostMapping) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDescriptorSetLayoutHostMappingInfoVALVE");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDescriptorSetLayoutHostMappingInfoVALVE>(device, pBindingReference, pHostMapping);
}
VKAPI_ATTR void VKAPI_CALL vkGetDescriptorSetHostMappingVALVE(VkDevice device, VkDescriptorSet descriptorSet, void** ppData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDescriptorSetHostMappingVALVE");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDescriptorSetHostMappingVALVE>(device, descriptorSet, ppData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyMemoryIndirectNV(VkCommandBuffer commandBuffer, VkDeviceAddress copyBufferAddress, uint32_t copyCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyMemoryIndirectNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyMemoryIndirectNV>(commandBuffer, copyBufferAddress, copyCount, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyMemoryToImageIndirectNV(VkCommandBuffer commandBuffer, VkDeviceAddress copyBufferAddress, uint32_t copyCount, uint32_t stride, VkImage dstImage, VkImageLayout dstImageLayout, const VkImageSubresourceLayers* pImageSubresources) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyMemoryToImageIndirectNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyMemoryToImageIndirectNV>(commandBuffer, copyBufferAddress, copyCount, stride, dstImage, dstImageLayout, pImageSubresources);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDecompressMemoryNV(VkCommandBuffer commandBuffer, uint32_t decompressRegionCount, const VkDecompressMemoryRegionNV* pDecompressMemoryRegions) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDecompressMemoryNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDecompressMemoryNV>(commandBuffer, decompressRegionCount, pDecompressMemoryRegions);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDecompressMemoryIndirectCountNV(VkCommandBuffer commandBuffer, VkDeviceAddress indirectCommandsAddress, VkDeviceAddress indirectCommandsCountAddress, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDecompressMemoryIndirectCountNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDecompressMemoryIndirectCountNV>(commandBuffer, indirectCommandsAddress, indirectCommandsCountAddress, stride);
}
VKAPI_ATTR void VKAPI_CALL vkGetPipelineIndirectMemoryRequirementsNV(VkDevice device, const VkComputePipelineCreateInfo* pCreateInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPipelineIndirectMemoryRequirementsNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPipelineIndirectMemoryRequirementsNV>(device, pCreateInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkCmdUpdatePipelineIndirectBufferNV(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdUpdatePipelineIndirectBufferNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdUpdatePipelineIndirectBufferNV>(commandBuffer, pipelineBindPoint, pipeline);
}
VKAPI_ATTR VkDeviceAddress VKAPI_CALL vkGetPipelineIndirectDeviceAddressNV(VkDevice device, const VkPipelineIndirectDeviceAddressInfoNV* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPipelineIndirectDeviceAddressNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPipelineIndirectDeviceAddressNV>(device, pInfo);
}
#if defined(VK_USE_PLATFORM_OHOS)
VKAPI_ATTR VkResult VKAPI_CALL vkGetNativeBufferPropertiesOHOS(VkDevice device, const struct OH_NativeBuffer* buffer, VkNativeBufferPropertiesOHOS* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetNativeBufferPropertiesOHOS");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetNativeBufferPropertiesOHOS>(device, buffer, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryNativeBufferOHOS(VkDevice device, const VkMemoryGetNativeBufferInfoOHOS* pInfo, struct OH_NativeBuffer** pBuffer) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryNativeBufferOHOS");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryNativeBufferOHOS>(device, pInfo, pBuffer);
}
#endif  // VK_USE_PLATFORM_OHOS
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthClampEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthClampEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthClampEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthClampEnableEXT>(commandBuffer, depthClampEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetPolygonModeEXT(VkCommandBuffer commandBuffer, VkPolygonMode polygonMode) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetPolygonModeEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetPolygonModeEXT>(commandBuffer, polygonMode);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetRasterizationSamplesEXT(VkCommandBuffer commandBuffer, VkSampleCountFlagBits rasterizationSamples) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetRasterizationSamplesEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetRasterizationSamplesEXT>(commandBuffer, rasterizationSamples);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetSampleMaskEXT(VkCommandBuffer commandBuffer, VkSampleCountFlagBits samples, const VkSampleMask* pSampleMask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetSampleMaskEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetSampleMaskEXT>(commandBuffer, samples, pSampleMask);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetAlphaToCoverageEnableEXT(VkCommandBuffer commandBuffer, VkBool32 alphaToCoverageEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetAlphaToCoverageEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetAlphaToCoverageEnableEXT>(commandBuffer, alphaToCoverageEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetAlphaToOneEnableEXT(VkCommandBuffer commandBuffer, VkBool32 alphaToOneEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetAlphaToOneEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetAlphaToOneEnableEXT>(commandBuffer, alphaToOneEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetLogicOpEnableEXT(VkCommandBuffer commandBuffer, VkBool32 logicOpEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetLogicOpEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetLogicOpEnableEXT>(commandBuffer, logicOpEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetColorBlendEnableEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkBool32* pColorBlendEnables) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetColorBlendEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetColorBlendEnableEXT>(commandBuffer, firstAttachment, attachmentCount, pColorBlendEnables);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetColorBlendEquationEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorBlendEquationEXT* pColorBlendEquations) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetColorBlendEquationEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetColorBlendEquationEXT>(commandBuffer, firstAttachment, attachmentCount, pColorBlendEquations);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetColorWriteMaskEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorComponentFlags* pColorWriteMasks) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetColorWriteMaskEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetColorWriteMaskEXT>(commandBuffer, firstAttachment, attachmentCount, pColorWriteMasks);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetTessellationDomainOriginEXT(VkCommandBuffer commandBuffer, VkTessellationDomainOrigin domainOrigin) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetTessellationDomainOriginEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetTessellationDomainOriginEXT>(commandBuffer, domainOrigin);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetRasterizationStreamEXT(VkCommandBuffer commandBuffer, uint32_t rasterizationStream) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetRasterizationStreamEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetRasterizationStreamEXT>(commandBuffer, rasterizationStream);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetConservativeRasterizationModeEXT(VkCommandBuffer commandBuffer, VkConservativeRasterizationModeEXT conservativeRasterizationMode) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetConservativeRasterizationModeEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetConservativeRasterizationModeEXT>(commandBuffer, conservativeRasterizationMode);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetExtraPrimitiveOverestimationSizeEXT(VkCommandBuffer commandBuffer, float extraPrimitiveOverestimationSize) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetExtraPrimitiveOverestimationSizeEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetExtraPrimitiveOverestimationSizeEXT>(commandBuffer, extraPrimitiveOverestimationSize);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthClipEnableEXT(VkCommandBuffer commandBuffer, VkBool32 depthClipEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthClipEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthClipEnableEXT>(commandBuffer, depthClipEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetSampleLocationsEnableEXT(VkCommandBuffer commandBuffer, VkBool32 sampleLocationsEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetSampleLocationsEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetSampleLocationsEnableEXT>(commandBuffer, sampleLocationsEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetColorBlendAdvancedEXT(VkCommandBuffer commandBuffer, uint32_t firstAttachment, uint32_t attachmentCount, const VkColorBlendAdvancedEXT* pColorBlendAdvanced) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetColorBlendAdvancedEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetColorBlendAdvancedEXT>(commandBuffer, firstAttachment, attachmentCount, pColorBlendAdvanced);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetProvokingVertexModeEXT(VkCommandBuffer commandBuffer, VkProvokingVertexModeEXT provokingVertexMode) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetProvokingVertexModeEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetProvokingVertexModeEXT>(commandBuffer, provokingVertexMode);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetLineRasterizationModeEXT(VkCommandBuffer commandBuffer, VkLineRasterizationModeEXT lineRasterizationMode) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetLineRasterizationModeEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetLineRasterizationModeEXT>(commandBuffer, lineRasterizationMode);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetLineStippleEnableEXT(VkCommandBuffer commandBuffer, VkBool32 stippledLineEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetLineStippleEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetLineStippleEnableEXT>(commandBuffer, stippledLineEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthClipNegativeOneToOneEXT(VkCommandBuffer commandBuffer, VkBool32 negativeOneToOne) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthClipNegativeOneToOneEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthClipNegativeOneToOneEXT>(commandBuffer, negativeOneToOne);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetViewportWScalingEnableNV(VkCommandBuffer commandBuffer, VkBool32 viewportWScalingEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetViewportWScalingEnableNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetViewportWScalingEnableNV>(commandBuffer, viewportWScalingEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetViewportSwizzleNV(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewportSwizzleNV* pViewportSwizzles) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetViewportSwizzleNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetViewportSwizzleNV>(commandBuffer, firstViewport, viewportCount, pViewportSwizzles);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetCoverageToColorEnableNV(VkCommandBuffer commandBuffer, VkBool32 coverageToColorEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetCoverageToColorEnableNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetCoverageToColorEnableNV>(commandBuffer, coverageToColorEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetCoverageToColorLocationNV(VkCommandBuffer commandBuffer, uint32_t coverageToColorLocation) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetCoverageToColorLocationNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetCoverageToColorLocationNV>(commandBuffer, coverageToColorLocation);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetCoverageModulationModeNV(VkCommandBuffer commandBuffer, VkCoverageModulationModeNV coverageModulationMode) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetCoverageModulationModeNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetCoverageModulationModeNV>(commandBuffer, coverageModulationMode);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetCoverageModulationTableEnableNV(VkCommandBuffer commandBuffer, VkBool32 coverageModulationTableEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetCoverageModulationTableEnableNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetCoverageModulationTableEnableNV>(commandBuffer, coverageModulationTableEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetCoverageModulationTableNV(VkCommandBuffer commandBuffer, uint32_t coverageModulationTableCount, const float* pCoverageModulationTable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetCoverageModulationTableNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetCoverageModulationTableNV>(commandBuffer, coverageModulationTableCount, pCoverageModulationTable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetShadingRateImageEnableNV(VkCommandBuffer commandBuffer, VkBool32 shadingRateImageEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetShadingRateImageEnableNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetShadingRateImageEnableNV>(commandBuffer, shadingRateImageEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetRepresentativeFragmentTestEnableNV(VkCommandBuffer commandBuffer, VkBool32 representativeFragmentTestEnable) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetRepresentativeFragmentTestEnableNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetRepresentativeFragmentTestEnableNV>(commandBuffer, representativeFragmentTestEnable);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetCoverageReductionModeNV(VkCommandBuffer commandBuffer, VkCoverageReductionModeNV coverageReductionMode) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetCoverageReductionModeNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetCoverageReductionModeNV>(commandBuffer, coverageReductionMode);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateTensorARM(VkDevice device, const VkTensorCreateInfoARM* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkTensorARM* pTensor) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateTensorARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateTensorARM>(device, pCreateInfo, pAllocator, pTensor);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyTensorARM(VkDevice device, VkTensorARM tensor, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyTensorARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyTensorARM>(device, tensor, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateTensorViewARM(VkDevice device, const VkTensorViewCreateInfoARM* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkTensorViewARM* pView) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateTensorViewARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateTensorViewARM>(device, pCreateInfo, pAllocator, pView);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyTensorViewARM(VkDevice device, VkTensorViewARM tensorView, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyTensorViewARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyTensorViewARM>(device, tensorView, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkGetTensorMemoryRequirementsARM(VkDevice device, const VkTensorMemoryRequirementsInfoARM* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetTensorMemoryRequirementsARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetTensorMemoryRequirementsARM>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindTensorMemoryARM(VkDevice device, uint32_t bindInfoCount, const VkBindTensorMemoryInfoARM* pBindInfos) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindTensorMemoryARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindTensorMemoryARM>(device, bindInfoCount, pBindInfos);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceTensorMemoryRequirementsARM(VkDevice device, const VkDeviceTensorMemoryRequirementsARM* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceTensorMemoryRequirementsARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceTensorMemoryRequirementsARM>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyTensorARM(VkCommandBuffer commandBuffer, const VkCopyTensorInfoARM* pCopyTensorInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyTensorARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyTensorARM>(commandBuffer, pCopyTensorInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetTensorOpaqueCaptureDescriptorDataARM(VkDevice device, const VkTensorCaptureDescriptorDataInfoARM* pInfo, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetTensorOpaqueCaptureDescriptorDataARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetTensorOpaqueCaptureDescriptorDataARM>(device, pInfo, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetTensorViewOpaqueCaptureDescriptorDataARM(VkDevice device, const VkTensorViewCaptureDescriptorDataInfoARM* pInfo, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetTensorViewOpaqueCaptureDescriptorDataARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetTensorViewOpaqueCaptureDescriptorDataARM>(device, pInfo, pData);
}
VKAPI_ATTR void VKAPI_CALL vkGetShaderModuleIdentifierEXT(VkDevice device, VkShaderModule shaderModule, VkShaderModuleIdentifierEXT* pIdentifier) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetShaderModuleIdentifierEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetShaderModuleIdentifierEXT>(device, shaderModule, pIdentifier);
}
VKAPI_ATTR void VKAPI_CALL vkGetShaderModuleCreateInfoIdentifierEXT(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, VkShaderModuleIdentifierEXT* pIdentifier) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetShaderModuleCreateInfoIdentifierEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetShaderModuleCreateInfoIdentifierEXT>(device, pCreateInfo, pIdentifier);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateOpticalFlowSessionNV(VkDevice device, const VkOpticalFlowSessionCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkOpticalFlowSessionNV* pSession) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateOpticalFlowSessionNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateOpticalFlowSessionNV>(device, pCreateInfo, pAllocator, pSession);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyOpticalFlowSessionNV(VkDevice device, VkOpticalFlowSessionNV session, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyOpticalFlowSessionNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyOpticalFlowSessionNV>(device, session, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindOpticalFlowSessionImageNV(VkDevice device, VkOpticalFlowSessionNV session, VkOpticalFlowSessionBindingPointNV bindingPoint, VkImageView view, VkImageLayout layout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindOpticalFlowSessionImageNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindOpticalFlowSessionImageNV>(device, session, bindingPoint, view, layout);
}
VKAPI_ATTR void VKAPI_CALL vkCmdOpticalFlowExecuteNV(VkCommandBuffer commandBuffer, VkOpticalFlowSessionNV session, const VkOpticalFlowExecuteInfoNV* pExecuteInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdOpticalFlowExecuteNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdOpticalFlowExecuteNV>(commandBuffer, session, pExecuteInfo);
}
VKAPI_ATTR void VKAPI_CALL vkAntiLagUpdateAMD(VkDevice device, const VkAntiLagDataAMD* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkAntiLagUpdateAMD");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::AntiLagUpdateAMD>(device, pData);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateShadersEXT(VkDevice device, uint32_t createInfoCount, const VkShaderCreateInfoEXT* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkShaderEXT* pShaders) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateShadersEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateShadersEXT>(device, createInfoCount, pCreateInfos, pAllocator, pShaders);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyShaderEXT(VkDevice device, VkShaderEXT shader, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyShaderEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyShaderEXT>(device, shader, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetShaderBinaryDataEXT(VkDevice device, VkShaderEXT shader, size_t* pDataSize, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetShaderBinaryDataEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetShaderBinaryDataEXT>(device, shader, pDataSize, pData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBindShadersEXT(VkCommandBuffer commandBuffer, uint32_t stageCount, const VkShaderStageFlagBits* pStages, const VkShaderEXT* pShaders) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindShadersEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindShadersEXT>(commandBuffer, stageCount, pStages, pShaders);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetDepthClampRangeEXT(VkCommandBuffer commandBuffer, VkDepthClampModeEXT depthClampMode, const VkDepthClampRangeEXT* pDepthClampRange) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetDepthClampRangeEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetDepthClampRangeEXT>(commandBuffer, depthClampMode, pDepthClampRange);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetFramebufferTilePropertiesQCOM(VkDevice device, VkFramebuffer framebuffer, uint32_t* pPropertiesCount, VkTilePropertiesQCOM* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetFramebufferTilePropertiesQCOM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetFramebufferTilePropertiesQCOM>(device, framebuffer, pPropertiesCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDynamicRenderingTilePropertiesQCOM(VkDevice device, const VkRenderingInfo* pRenderingInfo, VkTilePropertiesQCOM* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDynamicRenderingTilePropertiesQCOM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDynamicRenderingTilePropertiesQCOM>(device, pRenderingInfo, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkConvertCooperativeVectorMatrixNV(VkDevice device, const VkConvertCooperativeVectorMatrixInfoNV* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkConvertCooperativeVectorMatrixNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ConvertCooperativeVectorMatrixNV>(device, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdConvertCooperativeVectorMatrixNV(VkCommandBuffer commandBuffer, uint32_t infoCount, const VkConvertCooperativeVectorMatrixInfoNV* pInfos) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdConvertCooperativeVectorMatrixNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdConvertCooperativeVectorMatrixNV>(commandBuffer, infoCount, pInfos);
}
VKAPI_ATTR VkResult VKAPI_CALL vkSetLatencySleepModeNV(VkDevice device, VkSwapchainKHR swapchain, const VkLatencySleepModeInfoNV* pSleepModeInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetLatencySleepModeNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetLatencySleepModeNV>(device, swapchain, pSleepModeInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkLatencySleepNV(VkDevice device, VkSwapchainKHR swapchain, const VkLatencySleepInfoNV* pSleepInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkLatencySleepNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::LatencySleepNV>(device, swapchain, pSleepInfo);
}
VKAPI_ATTR void VKAPI_CALL vkSetLatencyMarkerNV(VkDevice device, VkSwapchainKHR swapchain, const VkSetLatencyMarkerInfoNV* pLatencyMarkerInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkSetLatencyMarkerNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::SetLatencyMarkerNV>(device, swapchain, pLatencyMarkerInfo);
}
VKAPI_ATTR void VKAPI_CALL vkGetLatencyTimingsNV(VkDevice device, VkSwapchainKHR swapchain, VkGetLatencyMarkerInfoNV* pLatencyMarkerInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetLatencyTimingsNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetLatencyTimingsNV>(device, swapchain, pLatencyMarkerInfo);
}
VKAPI_ATTR void VKAPI_CALL vkQueueNotifyOutOfBandNV(VkQueue queue, const VkOutOfBandQueueTypeInfoNV* pQueueTypeInfo) {
    Timer timer(CPUTimingCategory::VkQueue, "vkQueueNotifyOutOfBandNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::QueueNotifyOutOfBandNV>(queue, pQueueTypeInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDataGraphPipelinesARM(VkDevice device, VkDeferredOperationKHR deferredOperation, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkDataGraphPipelineCreateInfoARM* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateDataGraphPipelinesARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateDataGraphPipelinesARM>(device, deferredOperation, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDataGraphPipelineSessionARM(VkDevice device, const VkDataGraphPipelineSessionCreateInfoARM* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDataGraphPipelineSessionARM* pSession) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateDataGraphPipelineSessionARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateDataGraphPipelineSessionARM>(device, pCreateInfo, pAllocator, pSession);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDataGraphPipelineSessionBindPointRequirementsARM(VkDevice device, const VkDataGraphPipelineSessionBindPointRequirementsInfoARM* pInfo, uint32_t* pBindPointRequirementCount, VkDataGraphPipelineSessionBindPointRequirementARM* pBindPointRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDataGraphPipelineSessionBindPointRequirementsARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDataGraphPipelineSessionBindPointRequirementsARM>(device, pInfo, pBindPointRequirementCount, pBindPointRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkGetDataGraphPipelineSessionMemoryRequirementsARM(VkDevice device, const VkDataGraphPipelineSessionMemoryRequirementsInfoARM* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDataGraphPipelineSessionMemoryRequirementsARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDataGraphPipelineSessionMemoryRequirementsARM>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBindDataGraphPipelineSessionMemoryARM(VkDevice device, uint32_t bindInfoCount, const VkBindDataGraphPipelineSessionMemoryInfoARM* pBindInfos) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBindDataGraphPipelineSessionMemoryARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BindDataGraphPipelineSessionMemoryARM>(device, bindInfoCount, pBindInfos);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyDataGraphPipelineSessionARM(VkDevice device, VkDataGraphPipelineSessionARM session, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyDataGraphPipelineSessionARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyDataGraphPipelineSessionARM>(device, session, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDispatchDataGraphARM(VkCommandBuffer commandBuffer, VkDataGraphPipelineSessionARM session, const VkDataGraphPipelineDispatchInfoARM* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDispatchDataGraphARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDispatchDataGraphARM>(commandBuffer, session, pInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDataGraphPipelineAvailablePropertiesARM(VkDevice device, const VkDataGraphPipelineInfoARM* pPipelineInfo, uint32_t* pPropertiesCount, VkDataGraphPipelinePropertyARM* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDataGraphPipelineAvailablePropertiesARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDataGraphPipelineAvailablePropertiesARM>(device, pPipelineInfo, pPropertiesCount, pProperties);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetDataGraphPipelinePropertiesARM(VkDevice device, const VkDataGraphPipelineInfoARM* pPipelineInfo, uint32_t propertiesCount, VkDataGraphPipelinePropertyQueryResultARM* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDataGraphPipelinePropertiesARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDataGraphPipelinePropertiesARM>(device, pPipelineInfo, propertiesCount, pProperties);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetAttachmentFeedbackLoopEnableEXT(VkCommandBuffer commandBuffer, VkImageAspectFlags aspectMask) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetAttachmentFeedbackLoopEnableEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetAttachmentFeedbackLoopEnableEXT>(commandBuffer, aspectMask);
}
#if defined(VK_USE_PLATFORM_SCREEN_QNX)
VKAPI_ATTR VkResult VKAPI_CALL vkGetScreenBufferPropertiesQNX(VkDevice device, const struct _screen_buffer* buffer, VkScreenBufferPropertiesQNX* pProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetScreenBufferPropertiesQNX");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetScreenBufferPropertiesQNX>(device, buffer, pProperties);
}
#endif  // VK_USE_PLATFORM_SCREEN_QNX
VKAPI_ATTR void VKAPI_CALL vkCmdBindTileMemoryQCOM(VkCommandBuffer commandBuffer, const VkTileMemoryBindInfoQCOM* pTileMemoryBindInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBindTileMemoryQCOM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBindTileMemoryQCOM>(commandBuffer, pTileMemoryBindInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDecompressMemoryEXT(VkCommandBuffer commandBuffer, const VkDecompressMemoryInfoEXT* pDecompressMemoryInfoEXT) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDecompressMemoryEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDecompressMemoryEXT>(commandBuffer, pDecompressMemoryInfoEXT);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDecompressMemoryIndirectCountEXT(VkCommandBuffer commandBuffer, VkMemoryDecompressionMethodFlagsEXT decompressionMethod, VkDeviceAddress indirectCommandsAddress, VkDeviceAddress indirectCommandsCountAddress, uint32_t maxDecompressionCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDecompressMemoryIndirectCountEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDecompressMemoryIndirectCountEXT>(commandBuffer, decompressionMethod, indirectCommandsAddress, indirectCommandsCountAddress, maxDecompressionCount, stride);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateExternalComputeQueueNV(VkDevice device, const VkExternalComputeQueueCreateInfoNV* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkExternalComputeQueueNV* pExternalQueue) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateExternalComputeQueueNV");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateExternalComputeQueueNV>(device, pCreateInfo, pAllocator, pExternalQueue);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyExternalComputeQueueNV(VkDevice device, VkExternalComputeQueueNV externalQueue, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyExternalComputeQueueNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyExternalComputeQueueNV>(device, externalQueue, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkGetExternalComputeQueueDataNV(VkExternalComputeQueueNV externalQueue, VkExternalComputeQueueDataParamsNV* params, void* pData) {
    Timer timer(CPUTimingCategory::Other, "vkGetExternalComputeQueueDataNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetExternalComputeQueueDataNV>(externalQueue, params, pData);
}
VKAPI_ATTR void VKAPI_CALL vkGetClusterAccelerationStructureBuildSizesNV(VkDevice device, const VkClusterAccelerationStructureInputInfoNV* pInfo, VkAccelerationStructureBuildSizesInfoKHR* pSizeInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetClusterAccelerationStructureBuildSizesNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetClusterAccelerationStructureBuildSizesNV>(device, pInfo, pSizeInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBuildClusterAccelerationStructureIndirectNV(VkCommandBuffer commandBuffer, const VkClusterAccelerationStructureCommandsInfoNV* pCommandInfos) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBuildClusterAccelerationStructureIndirectNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBuildClusterAccelerationStructureIndirectNV>(commandBuffer, pCommandInfos);
}
VKAPI_ATTR void VKAPI_CALL vkGetPartitionedAccelerationStructuresBuildSizesNV(VkDevice device, const VkPartitionedAccelerationStructureInstancesInputNV* pInfo, VkAccelerationStructureBuildSizesInfoKHR* pSizeInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetPartitionedAccelerationStructuresBuildSizesNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetPartitionedAccelerationStructuresBuildSizesNV>(device, pInfo, pSizeInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBuildPartitionedAccelerationStructuresNV(VkCommandBuffer commandBuffer, const VkBuildPartitionedAccelerationStructureInfoNV* pBuildInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBuildPartitionedAccelerationStructuresNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBuildPartitionedAccelerationStructuresNV>(commandBuffer, pBuildInfo);
}
VKAPI_ATTR void VKAPI_CALL vkGetGeneratedCommandsMemoryRequirementsEXT(VkDevice device, const VkGeneratedCommandsMemoryRequirementsInfoEXT* pInfo, VkMemoryRequirements2* pMemoryRequirements) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetGeneratedCommandsMemoryRequirementsEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetGeneratedCommandsMemoryRequirementsEXT>(device, pInfo, pMemoryRequirements);
}
VKAPI_ATTR void VKAPI_CALL vkCmdPreprocessGeneratedCommandsEXT(VkCommandBuffer commandBuffer, const VkGeneratedCommandsInfoEXT* pGeneratedCommandsInfo, VkCommandBuffer stateCommandBuffer) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdPreprocessGeneratedCommandsEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdPreprocessGeneratedCommandsEXT>(commandBuffer, pGeneratedCommandsInfo, stateCommandBuffer);
}
VKAPI_ATTR void VKAPI_CALL vkCmdExecuteGeneratedCommandsEXT(VkCommandBuffer commandBuffer, VkBool32 isPreprocessed, const VkGeneratedCommandsInfoEXT* pGeneratedCommandsInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdExecuteGeneratedCommandsEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdExecuteGeneratedCommandsEXT>(commandBuffer, isPreprocessed, pGeneratedCommandsInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateIndirectCommandsLayoutEXT(VkDevice device, const VkIndirectCommandsLayoutCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkIndirectCommandsLayoutEXT* pIndirectCommandsLayout) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateIndirectCommandsLayoutEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateIndirectCommandsLayoutEXT>(device, pCreateInfo, pAllocator, pIndirectCommandsLayout);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyIndirectCommandsLayoutEXT(VkDevice device, VkIndirectCommandsLayoutEXT indirectCommandsLayout, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyIndirectCommandsLayoutEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyIndirectCommandsLayoutEXT>(device, indirectCommandsLayout, pAllocator);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateIndirectExecutionSetEXT(VkDevice device, const VkIndirectExecutionSetCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkIndirectExecutionSetEXT* pIndirectExecutionSet) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateIndirectExecutionSetEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateIndirectExecutionSetEXT>(device, pCreateInfo, pAllocator, pIndirectExecutionSet);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyIndirectExecutionSetEXT(VkDevice device, VkIndirectExecutionSetEXT indirectExecutionSet, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyIndirectExecutionSetEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyIndirectExecutionSetEXT>(device, indirectExecutionSet, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkUpdateIndirectExecutionSetPipelineEXT(VkDevice device, VkIndirectExecutionSetEXT indirectExecutionSet, uint32_t executionSetWriteCount, const VkWriteIndirectExecutionSetPipelineEXT* pExecutionSetWrites) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUpdateIndirectExecutionSetPipelineEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UpdateIndirectExecutionSetPipelineEXT>(device, indirectExecutionSet, executionSetWriteCount, pExecutionSetWrites);
}
VKAPI_ATTR void VKAPI_CALL vkUpdateIndirectExecutionSetShaderEXT(VkDevice device, VkIndirectExecutionSetEXT indirectExecutionSet, uint32_t executionSetWriteCount, const VkWriteIndirectExecutionSetShaderEXT* pExecutionSetWrites) {
    Timer timer(CPUTimingCategory::VkDevice, "vkUpdateIndirectExecutionSetShaderEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::UpdateIndirectExecutionSetShaderEXT>(device, indirectExecutionSet, executionSetWriteCount, pExecutionSetWrites);
}
#if defined(VK_USE_PLATFORM_METAL_EXT)
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryMetalHandleEXT(VkDevice device, const VkMemoryGetMetalHandleInfoEXT* pGetMetalHandleInfo, void** pHandle) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryMetalHandleEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryMetalHandleEXT>(device, pGetMetalHandleInfo, pHandle);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetMemoryMetalHandlePropertiesEXT(VkDevice device, VkExternalMemoryHandleTypeFlagBits handleType, const void* pHandle, VkMemoryMetalHandlePropertiesEXT* pMemoryMetalHandleProperties) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetMemoryMetalHandlePropertiesEXT");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetMemoryMetalHandlePropertiesEXT>(device, handleType, pHandle, pMemoryMetalHandleProperties);
}
#endif  // VK_USE_PLATFORM_METAL_EXT
VKAPI_ATTR VkResult VKAPI_CALL vkCreateShaderInstrumentationARM(VkDevice device, const VkShaderInstrumentationCreateInfoARM* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderInstrumentationARM* pInstrumentation) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateShaderInstrumentationARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateShaderInstrumentationARM>(device, pCreateInfo, pAllocator, pInstrumentation);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyShaderInstrumentationARM(VkDevice device, VkShaderInstrumentationARM instrumentation, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyShaderInstrumentationARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyShaderInstrumentationARM>(device, instrumentation, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginShaderInstrumentationARM(VkCommandBuffer commandBuffer, VkShaderInstrumentationARM instrumentation) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginShaderInstrumentationARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginShaderInstrumentationARM>(commandBuffer, instrumentation);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndShaderInstrumentationARM(VkCommandBuffer commandBuffer) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndShaderInstrumentationARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndShaderInstrumentationARM>(commandBuffer);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetShaderInstrumentationValuesARM(VkDevice device, VkShaderInstrumentationARM instrumentation, uint32_t* pMetricBlockCount, void* pMetricValues, VkShaderInstrumentationValuesFlagsARM flags) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetShaderInstrumentationValuesARM");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetShaderInstrumentationValuesARM>(device, instrumentation, pMetricBlockCount, pMetricValues, flags);
}
VKAPI_ATTR void VKAPI_CALL vkClearShaderInstrumentationMetricsARM(VkDevice device, VkShaderInstrumentationARM instrumentation) {
    Timer timer(CPUTimingCategory::VkDevice, "vkClearShaderInstrumentationMetricsARM");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::ClearShaderInstrumentationMetricsARM>(device, instrumentation);
}
VKAPI_ATTR void VKAPI_CALL vkCmdEndRendering2EXT(VkCommandBuffer commandBuffer, const VkRenderingEndInfoKHR* pRenderingEndInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdEndRendering2EXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdEndRendering2EXT>(commandBuffer, pRenderingEndInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBeginCustomResolveEXT(VkCommandBuffer commandBuffer, const VkBeginCustomResolveInfoEXT* pBeginCustomResolveInfo) {
    Timer timer(CPUTimingCategory::VkCommandBuffer, "vkCmdBeginCustomResolveEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBeginCustomResolveEXT>(commandBuffer, pBeginCustomResolveInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetComputeOccupancyPriorityNV(VkCommandBuffer commandBuffer, const VkComputeOccupancyPriorityParametersNV* pParameters) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetComputeOccupancyPriorityNV");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetComputeOccupancyPriorityNV>(commandBuffer, pParameters);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetPrimitiveRestartIndexEXT(VkCommandBuffer commandBuffer, uint32_t primitiveRestartIndex) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetPrimitiveRestartIndexEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetPrimitiveRestartIndexEXT>(commandBuffer, primitiveRestartIndex);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateAccelerationStructureKHR(VkDevice device, const VkAccelerationStructureCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkAccelerationStructureKHR* pAccelerationStructure) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateAccelerationStructureKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateAccelerationStructureKHR>(device, pCreateInfo, pAllocator, pAccelerationStructure);
}
VKAPI_ATTR void VKAPI_CALL vkDestroyAccelerationStructureKHR(VkDevice device, VkAccelerationStructureKHR accelerationStructure, const VkAllocationCallbacks* pAllocator) {
    Timer timer(CPUTimingCategory::VkDevice, "vkDestroyAccelerationStructureKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::DestroyAccelerationStructureKHR>(device, accelerationStructure, pAllocator);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBuildAccelerationStructuresKHR(VkCommandBuffer commandBuffer, uint32_t infoCount, const VkAccelerationStructureBuildGeometryInfoKHR* pInfos, const VkAccelerationStructureBuildRangeInfoKHR* const* ppBuildRangeInfos) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBuildAccelerationStructuresKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBuildAccelerationStructuresKHR>(commandBuffer, infoCount, pInfos, ppBuildRangeInfos);
}
VKAPI_ATTR void VKAPI_CALL vkCmdBuildAccelerationStructuresIndirectKHR(VkCommandBuffer commandBuffer, uint32_t infoCount, const VkAccelerationStructureBuildGeometryInfoKHR* pInfos, const VkDeviceAddress* pIndirectDeviceAddresses, const uint32_t* pIndirectStrides, const uint32_t* const* ppMaxPrimitiveCounts) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdBuildAccelerationStructuresIndirectKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdBuildAccelerationStructuresIndirectKHR>(commandBuffer, infoCount, pInfos, pIndirectDeviceAddresses, pIndirectStrides, ppMaxPrimitiveCounts);
}
VKAPI_ATTR VkResult VKAPI_CALL vkBuildAccelerationStructuresKHR(VkDevice device, VkDeferredOperationKHR deferredOperation, uint32_t infoCount, const VkAccelerationStructureBuildGeometryInfoKHR* pInfos, const VkAccelerationStructureBuildRangeInfoKHR* const* ppBuildRangeInfos) {
    Timer timer(CPUTimingCategory::VkDevice, "vkBuildAccelerationStructuresKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::BuildAccelerationStructuresKHR>(device, deferredOperation, infoCount, pInfos, ppBuildRangeInfos);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyAccelerationStructureKHR(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyAccelerationStructureInfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyAccelerationStructureKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyAccelerationStructureKHR>(device, deferredOperation, pInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyAccelerationStructureToMemoryKHR(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyAccelerationStructureToMemoryInfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyAccelerationStructureToMemoryKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyAccelerationStructureToMemoryKHR>(device, deferredOperation, pInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCopyMemoryToAccelerationStructureKHR(VkDevice device, VkDeferredOperationKHR deferredOperation, const VkCopyMemoryToAccelerationStructureInfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCopyMemoryToAccelerationStructureKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CopyMemoryToAccelerationStructureKHR>(device, deferredOperation, pInfo);
}
VKAPI_ATTR VkResult VKAPI_CALL vkWriteAccelerationStructuresPropertiesKHR(VkDevice device, uint32_t accelerationStructureCount, const VkAccelerationStructureKHR* pAccelerationStructures, VkQueryType queryType, size_t dataSize, void* pData, size_t stride) {
    Timer timer(CPUTimingCategory::VkDevice, "vkWriteAccelerationStructuresPropertiesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::WriteAccelerationStructuresPropertiesKHR>(device, accelerationStructureCount, pAccelerationStructures, queryType, dataSize, pData, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyAccelerationStructureKHR(VkCommandBuffer commandBuffer, const VkCopyAccelerationStructureInfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyAccelerationStructureKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyAccelerationStructureKHR>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyAccelerationStructureToMemoryKHR(VkCommandBuffer commandBuffer, const VkCopyAccelerationStructureToMemoryInfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyAccelerationStructureToMemoryKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyAccelerationStructureToMemoryKHR>(commandBuffer, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdCopyMemoryToAccelerationStructureKHR(VkCommandBuffer commandBuffer, const VkCopyMemoryToAccelerationStructureInfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdCopyMemoryToAccelerationStructureKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdCopyMemoryToAccelerationStructureKHR>(commandBuffer, pInfo);
}
VKAPI_ATTR VkDeviceAddress VKAPI_CALL vkGetAccelerationStructureDeviceAddressKHR(VkDevice device, const VkAccelerationStructureDeviceAddressInfoKHR* pInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetAccelerationStructureDeviceAddressKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetAccelerationStructureDeviceAddressKHR>(device, pInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdWriteAccelerationStructuresPropertiesKHR(VkCommandBuffer commandBuffer, uint32_t accelerationStructureCount, const VkAccelerationStructureKHR* pAccelerationStructures, VkQueryType queryType, VkQueryPool queryPool, uint32_t firstQuery) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdWriteAccelerationStructuresPropertiesKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdWriteAccelerationStructuresPropertiesKHR>(commandBuffer, accelerationStructureCount, pAccelerationStructures, queryType, queryPool, firstQuery);
}
VKAPI_ATTR void VKAPI_CALL vkGetDeviceAccelerationStructureCompatibilityKHR(VkDevice device, const VkAccelerationStructureVersionInfoKHR* pVersionInfo, VkAccelerationStructureCompatibilityKHR* pCompatibility) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetDeviceAccelerationStructureCompatibilityKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetDeviceAccelerationStructureCompatibilityKHR>(device, pVersionInfo, pCompatibility);
}
VKAPI_ATTR void VKAPI_CALL vkGetAccelerationStructureBuildSizesKHR(VkDevice device, VkAccelerationStructureBuildTypeKHR buildType, const VkAccelerationStructureBuildGeometryInfoKHR* pBuildInfo, const uint32_t* pMaxPrimitiveCounts, VkAccelerationStructureBuildSizesInfoKHR* pSizeInfo) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetAccelerationStructureBuildSizesKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetAccelerationStructureBuildSizesKHR>(device, buildType, pBuildInfo, pMaxPrimitiveCounts, pSizeInfo);
}
VKAPI_ATTR void VKAPI_CALL vkCmdTraceRaysKHR(VkCommandBuffer commandBuffer, const VkStridedDeviceAddressRegionKHR* pRaygenShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pMissShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pHitShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pCallableShaderBindingTable, uint32_t width, uint32_t height, uint32_t depth) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdTraceRaysKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdTraceRaysKHR>(commandBuffer, pRaygenShaderBindingTable, pMissShaderBindingTable, pHitShaderBindingTable, pCallableShaderBindingTable, width, height, depth);
}
VKAPI_ATTR VkResult VKAPI_CALL vkCreateRayTracingPipelinesKHR(VkDevice device, VkDeferredOperationKHR deferredOperation, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkRayTracingPipelineCreateInfoKHR* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    Timer timer(CPUTimingCategory::VkDevice, "vkCreateRayTracingPipelinesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CreateRayTracingPipelinesKHR>(device, deferredOperation, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}
VKAPI_ATTR VkResult VKAPI_CALL vkGetRayTracingCaptureReplayShaderGroupHandlesKHR(VkDevice device, VkPipeline pipeline, uint32_t firstGroup, uint32_t groupCount, size_t dataSize, void* pData) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetRayTracingCaptureReplayShaderGroupHandlesKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetRayTracingCaptureReplayShaderGroupHandlesKHR>(device, pipeline, firstGroup, groupCount, dataSize, pData);
}
VKAPI_ATTR void VKAPI_CALL vkCmdTraceRaysIndirectKHR(VkCommandBuffer commandBuffer, const VkStridedDeviceAddressRegionKHR* pRaygenShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pMissShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pHitShaderBindingTable, const VkStridedDeviceAddressRegionKHR* pCallableShaderBindingTable, VkDeviceAddress indirectDeviceAddress) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdTraceRaysIndirectKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdTraceRaysIndirectKHR>(commandBuffer, pRaygenShaderBindingTable, pMissShaderBindingTable, pHitShaderBindingTable, pCallableShaderBindingTable, indirectDeviceAddress);
}
VKAPI_ATTR VkDeviceSize VKAPI_CALL vkGetRayTracingShaderGroupStackSizeKHR(VkDevice device, VkPipeline pipeline, uint32_t group, VkShaderGroupShaderKHR groupShader) {
    Timer timer(CPUTimingCategory::VkDevice, "vkGetRayTracingShaderGroupStackSizeKHR");
    return layersvt::DispatchDownstream<&VkuDeviceDispatchTable::GetRayTracingShaderGroupStackSizeKHR>(device, pipeline, group, groupShader);
}
VKAPI_ATTR void VKAPI_CALL vkCmdSetRayTracingPipelineStackSizeKHR(VkCommandBuffer commandBuffer, uint32_t pipelineStackSize) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdSetRayTracingPipelineStackSizeKHR");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdSetRayTracingPipelineStackSizeKHR>(commandBuffer, pipelineStackSize);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawMeshTasksEXT(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawMeshTasksEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawMeshTasksEXT>(commandBuffer, groupCountX, groupCountY, groupCountZ);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawMeshTasksIndirectEXT(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawMeshTasksIndirectEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawMeshTasksIndirectEXT>(commandBuffer, buffer, offset, drawCount, stride);
}
VKAPI_ATTR void VKAPI_CALL vkCmdDrawMeshTasksIndirectCountEXT(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer, VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
    Timer timer(CPUTimingCategory::VkCmd, "vkCmdDrawMeshTasksIndirectCountEXT");
    layersvt::DispatchDownstream<&VkuDeviceDispatchTable::CmdDrawMeshTasksIndirectCountEXT>(commandBuffer, buffer, offset, countBuffer, countBufferOffset, maxDrawCount, stride);
}

}  // namespace

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL cputiming_known_instance_functions(const char* pName) {
    if (strcmp(pName, "vkEnumeratePhysicalDevices") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkEnumeratePhysicalDevices);
    if (strcmp(pName, "vkGetPhysicalDeviceFeatures") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceFeatures);
    if (strcmp(pName, "vkGetPhysicalDeviceFormatProperties") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceFormatProperties);
    if (strcmp(pName, "vkGetPhysicalDeviceImageFormatProperties") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceImageFormatProperties);
    if (strcmp(pName, "vkGetPhysicalDeviceProperties") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceProperties);
    if (strcmp(pName, "vkGetPhysicalDeviceQueueFamilyProperties") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceQueueFamilyProperties);
    if (strcmp(pName, "vkGetPhysicalDeviceMemoryProperties") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceMemoryProperties);
    if (strcmp(pName, "vkGetPhysicalDeviceSparseImageFormatProperties") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSparseImageFormatProperties);
    if (strcmp(pName, "vkEnumeratePhysicalDeviceGroups") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkEnumeratePhysicalDeviceGroups);
    if (strcmp(pName, "vkGetPhysicalDeviceFeatures2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceFeatures2);
    if (strcmp(pName, "vkGetPhysicalDeviceProperties2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceProperties2);
    if (strcmp(pName, "vkGetPhysicalDeviceFormatProperties2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceFormatProperties2);
    if (strcmp(pName, "vkGetPhysicalDeviceImageFormatProperties2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceImageFormatProperties2);
    if (strcmp(pName, "vkGetPhysicalDeviceQueueFamilyProperties2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceQueueFamilyProperties2);
    if (strcmp(pName, "vkGetPhysicalDeviceMemoryProperties2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceMemoryProperties2);
    if (strcmp(pName, "vkGetPhysicalDeviceSparseImageFormatProperties2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSparseImageFormatProperties2);
    if (strcmp(pName, "vkGetPhysicalDeviceExternalBufferProperties") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceExternalBufferProperties);
    if (strcmp(pName, "vkGetPhysicalDeviceExternalFenceProperties") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceExternalFenceProperties);
    if (strcmp(pName, "vkGetPhysicalDeviceExternalSemaphoreProperties") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceExternalSemaphoreProperties);
    if (strcmp(pName, "vkDestroySurfaceKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroySurfaceKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceSurfaceSupportKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSurfaceSupportKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSurfaceCapabilitiesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceSurfaceFormatsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSurfaceFormatsKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceSurfacePresentModesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSurfacePresentModesKHR);
    if (strcmp(pName, "vkGetPhysicalDevicePresentRectanglesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDevicePresentRectanglesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceDisplayPropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceDisplayPropertiesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceDisplayPlanePropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceDisplayPlanePropertiesKHR);
    if (strcmp(pName, "vkGetDisplayPlaneSupportedDisplaysKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDisplayPlaneSupportedDisplaysKHR);
    if (strcmp(pName, "vkGetDisplayModePropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDisplayModePropertiesKHR);
    if (strcmp(pName, "vkCreateDisplayModeKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDisplayModeKHR);
    if (strcmp(pName, "vkGetDisplayPlaneCapabilitiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDisplayPlaneCapabilitiesKHR);
    if (strcmp(pName, "vkCreateDisplayPlaneSurfaceKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDisplayPlaneSurfaceKHR);
#if defined(VK_USE_PLATFORM_XLIB_KHR)
    if (strcmp(pName, "vkCreateXlibSurfaceKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateXlibSurfaceKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceXlibPresentationSupportKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceXlibPresentationSupportKHR);
#endif  // VK_USE_PLATFORM_XLIB_KHR
#if defined(VK_USE_PLATFORM_XCB_KHR)
    if (strcmp(pName, "vkCreateXcbSurfaceKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateXcbSurfaceKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceXcbPresentationSupportKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceXcbPresentationSupportKHR);
#endif  // VK_USE_PLATFORM_XCB_KHR
#if defined(VK_USE_PLATFORM_WAYLAND_KHR)
    if (strcmp(pName, "vkCreateWaylandSurfaceKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateWaylandSurfaceKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceWaylandPresentationSupportKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceWaylandPresentationSupportKHR);
#endif  // VK_USE_PLATFORM_WAYLAND_KHR
#if defined(VK_USE_PLATFORM_ANDROID_KHR)
    if (strcmp(pName, "vkCreateAndroidSurfaceKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateAndroidSurfaceKHR);
#endif  // VK_USE_PLATFORM_ANDROID_KHR
#if defined(VK_USE_PLATFORM_WIN32_KHR)
    if (strcmp(pName, "vkCreateWin32SurfaceKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateWin32SurfaceKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceWin32PresentationSupportKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceWin32PresentationSupportKHR);
#endif  // VK_USE_PLATFORM_WIN32_KHR
    if (strcmp(pName, "vkGetPhysicalDeviceVideoCapabilitiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceVideoCapabilitiesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceVideoFormatPropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceVideoFormatPropertiesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceFeatures2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceFeatures2KHR);
    if (strcmp(pName, "vkGetPhysicalDeviceProperties2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceProperties2KHR);
    if (strcmp(pName, "vkGetPhysicalDeviceFormatProperties2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceFormatProperties2KHR);
    if (strcmp(pName, "vkGetPhysicalDeviceImageFormatProperties2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceImageFormatProperties2KHR);
    if (strcmp(pName, "vkGetPhysicalDeviceQueueFamilyProperties2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceQueueFamilyProperties2KHR);
    if (strcmp(pName, "vkGetPhysicalDeviceMemoryProperties2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceMemoryProperties2KHR);
    if (strcmp(pName, "vkGetPhysicalDeviceSparseImageFormatProperties2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSparseImageFormatProperties2KHR);
    if (strcmp(pName, "vkEnumeratePhysicalDeviceGroupsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkEnumeratePhysicalDeviceGroupsKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceExternalBufferPropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceExternalBufferPropertiesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceExternalSemaphorePropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceExternalSemaphorePropertiesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceExternalFencePropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceExternalFencePropertiesKHR);
    if (strcmp(pName, "vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkEnumeratePhysicalDeviceQueueFamilyPerformanceQueryCountersKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceQueueFamilyPerformanceQueryPassesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceSurfaceCapabilities2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSurfaceCapabilities2KHR);
    if (strcmp(pName, "vkGetPhysicalDeviceSurfaceFormats2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSurfaceFormats2KHR);
    if (strcmp(pName, "vkGetPhysicalDeviceDisplayProperties2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceDisplayProperties2KHR);
    if (strcmp(pName, "vkGetPhysicalDeviceDisplayPlaneProperties2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceDisplayPlaneProperties2KHR);
    if (strcmp(pName, "vkGetDisplayModeProperties2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDisplayModeProperties2KHR);
    if (strcmp(pName, "vkGetDisplayPlaneCapabilities2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDisplayPlaneCapabilities2KHR);
    if (strcmp(pName, "vkGetPhysicalDeviceFragmentShadingRatesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceFragmentShadingRatesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceVideoEncodeQualityLevelPropertiesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceCooperativeMatrixPropertiesKHR);
    if (strcmp(pName, "vkGetPhysicalDeviceCalibrateableTimeDomainsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceCalibrateableTimeDomainsKHR);
    if (strcmp(pName, "vkCreateDebugReportCallbackEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDebugReportCallbackEXT);
    if (strcmp(pName, "vkDestroyDebugReportCallbackEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyDebugReportCallbackEXT);
    if (strcmp(pName, "vkDebugReportMessageEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDebugReportMessageEXT);
#if defined(VK_USE_PLATFORM_GGP)
    if (strcmp(pName, "vkCreateStreamDescriptorSurfaceGGP") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateStreamDescriptorSurfaceGGP);
#endif  // VK_USE_PLATFORM_GGP
    if (strcmp(pName, "vkGetPhysicalDeviceExternalImageFormatPropertiesNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceExternalImageFormatPropertiesNV);
#if defined(VK_USE_PLATFORM_VI_NN)
    if (strcmp(pName, "vkCreateViSurfaceNN") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateViSurfaceNN);
#endif  // VK_USE_PLATFORM_VI_NN
    if (strcmp(pName, "vkReleaseDisplayEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkReleaseDisplayEXT);
#if defined(VK_USE_PLATFORM_XLIB_XRANDR_EXT)
    if (strcmp(pName, "vkAcquireXlibDisplayEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAcquireXlibDisplayEXT);
    if (strcmp(pName, "vkGetRandROutputDisplayEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetRandROutputDisplayEXT);
#endif  // VK_USE_PLATFORM_XLIB_XRANDR_EXT
    if (strcmp(pName, "vkGetPhysicalDeviceSurfaceCapabilities2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSurfaceCapabilities2EXT);
#if defined(VK_USE_PLATFORM_IOS_MVK)
    if (strcmp(pName, "vkCreateIOSSurfaceMVK") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateIOSSurfaceMVK);
#endif  // VK_USE_PLATFORM_IOS_MVK
#if defined(VK_USE_PLATFORM_MACOS_MVK)
    if (strcmp(pName, "vkCreateMacOSSurfaceMVK") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateMacOSSurfaceMVK);
#endif  // VK_USE_PLATFORM_MACOS_MVK
    if (strcmp(pName, "vkCreateDebugUtilsMessengerEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDebugUtilsMessengerEXT);
    if (strcmp(pName, "vkDestroyDebugUtilsMessengerEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyDebugUtilsMessengerEXT);
    if (strcmp(pName, "vkSubmitDebugUtilsMessageEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSubmitDebugUtilsMessageEXT);
    if (strcmp(pName, "vkGetPhysicalDeviceDescriptorSizeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceDescriptorSizeEXT);
    if (strcmp(pName, "vkGetPhysicalDeviceMultisamplePropertiesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceMultisamplePropertiesEXT);
    if (strcmp(pName, "vkGetPhysicalDeviceCalibrateableTimeDomainsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceCalibrateableTimeDomainsEXT);
#if defined(VK_USE_PLATFORM_FUCHSIA)
    if (strcmp(pName, "vkCreateImagePipeSurfaceFUCHSIA") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateImagePipeSurfaceFUCHSIA);
#endif  // VK_USE_PLATFORM_FUCHSIA
#if defined(VK_USE_PLATFORM_METAL_EXT)
    if (strcmp(pName, "vkCreateMetalSurfaceEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateMetalSurfaceEXT);
#endif  // VK_USE_PLATFORM_METAL_EXT
    if (strcmp(pName, "vkGetPhysicalDeviceCooperativeMatrixPropertiesNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceCooperativeMatrixPropertiesNV);
    if (strcmp(pName, "vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSupportedFramebufferMixedSamplesCombinationsNV);
#if defined(VK_USE_PLATFORM_WIN32_KHR)
    if (strcmp(pName, "vkGetPhysicalDeviceSurfacePresentModes2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceSurfacePresentModes2EXT);
#endif  // VK_USE_PLATFORM_WIN32_KHR
    if (strcmp(pName, "vkCreateHeadlessSurfaceEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateHeadlessSurfaceEXT);
    if (strcmp(pName, "vkAcquireDrmDisplayEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAcquireDrmDisplayEXT);
    if (strcmp(pName, "vkGetDrmDisplayEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDrmDisplayEXT);
#if defined(VK_USE_PLATFORM_WIN32_KHR)
    if (strcmp(pName, "vkAcquireWinrtDisplayNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAcquireWinrtDisplayNV);
    if (strcmp(pName, "vkGetWinrtDisplayNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetWinrtDisplayNV);
#endif  // VK_USE_PLATFORM_WIN32_KHR
#if defined(VK_USE_PLATFORM_DIRECTFB_EXT)
    if (strcmp(pName, "vkCreateDirectFBSurfaceEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDirectFBSurfaceEXT);
    if (strcmp(pName, "vkGetPhysicalDeviceDirectFBPresentationSupportEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceDirectFBPresentationSupportEXT);
#endif  // VK_USE_PLATFORM_DIRECTFB_EXT
#if defined(VK_USE_PLATFORM_SCREEN_QNX)
    if (strcmp(pName, "vkCreateScreenSurfaceQNX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateScreenSurfaceQNX);
    if (strcmp(pName, "vkGetPhysicalDeviceScreenPresentationSupportQNX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceScreenPresentationSupportQNX);
#endif  // VK_USE_PLATFORM_SCREEN_QNX
    if (strcmp(pName, "vkGetPhysicalDeviceExternalTensorPropertiesARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceExternalTensorPropertiesARM);
    if (strcmp(pName, "vkGetPhysicalDeviceOpticalFlowImageFormatsNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceOpticalFlowImageFormatsNV);
    if (strcmp(pName, "vkGetPhysicalDeviceCooperativeVectorPropertiesNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceCooperativeVectorPropertiesNV);
    if (strcmp(pName, "vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceQueueFamilyDataGraphPropertiesARM);
    if (strcmp(pName, "vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceQueueFamilyDataGraphProcessingEnginePropertiesARM);
    if (strcmp(pName, "vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceQueueFamilyDataGraphEngineOperationPropertiesARM);
#if defined(VK_USE_PLATFORM_OHOS)
    if (strcmp(pName, "vkCreateSurfaceOHOS") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateSurfaceOHOS);
#endif  // VK_USE_PLATFORM_OHOS
    if (strcmp(pName, "vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceCooperativeMatrixFlexibleDimensionsPropertiesNV);
    if (strcmp(pName, "vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkEnumeratePhysicalDeviceQueueFamilyPerformanceCountersByRegionARM);
    if (strcmp(pName, "vkEnumeratePhysicalDeviceShaderInstrumentationMetricsARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkEnumeratePhysicalDeviceShaderInstrumentationMetricsARM);
    if (strcmp(pName, "vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceQueueFamilyDataGraphOpticalFlowImageFormatsARM);
#if defined(VK_USE_PLATFORM_UBM_SEC)
    if (strcmp(pName, "vkCreateUbmSurfaceSEC") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateUbmSurfaceSEC);
    if (strcmp(pName, "vkGetPhysicalDeviceUbmPresentationSupportSEC") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPhysicalDeviceUbmPresentationSupportSEC);
#endif  // VK_USE_PLATFORM_UBM_SEC

    return nullptr;
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL cputiming_known_device_functions(const char* pName) {
    if (strcmp(pName, "vkGetDeviceQueue") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceQueue);
    if (strcmp(pName, "vkQueueSubmit") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueSubmit);
    if (strcmp(pName, "vkQueueWaitIdle") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueWaitIdle);
    if (strcmp(pName, "vkDeviceWaitIdle") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDeviceWaitIdle);
    if (strcmp(pName, "vkAllocateMemory") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAllocateMemory);
    if (strcmp(pName, "vkFreeMemory") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkFreeMemory);
    if (strcmp(pName, "vkMapMemory") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkMapMemory);
    if (strcmp(pName, "vkUnmapMemory") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUnmapMemory);
    if (strcmp(pName, "vkFlushMappedMemoryRanges") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkFlushMappedMemoryRanges);
    if (strcmp(pName, "vkInvalidateMappedMemoryRanges") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkInvalidateMappedMemoryRanges);
    if (strcmp(pName, "vkGetDeviceMemoryCommitment") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceMemoryCommitment);
    if (strcmp(pName, "vkBindBufferMemory") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindBufferMemory);
    if (strcmp(pName, "vkBindImageMemory") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindImageMemory);
    if (strcmp(pName, "vkGetBufferMemoryRequirements") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetBufferMemoryRequirements);
    if (strcmp(pName, "vkGetImageMemoryRequirements") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageMemoryRequirements);
    if (strcmp(pName, "vkGetImageSparseMemoryRequirements") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageSparseMemoryRequirements);
    if (strcmp(pName, "vkQueueBindSparse") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueBindSparse);
    if (strcmp(pName, "vkCreateFence") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateFence);
    if (strcmp(pName, "vkDestroyFence") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyFence);
    if (strcmp(pName, "vkResetFences") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkResetFences);
    if (strcmp(pName, "vkGetFenceStatus") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetFenceStatus);
    if (strcmp(pName, "vkWaitForFences") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkWaitForFences);
    if (strcmp(pName, "vkCreateSemaphore") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateSemaphore);
    if (strcmp(pName, "vkDestroySemaphore") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroySemaphore);
    if (strcmp(pName, "vkCreateQueryPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateQueryPool);
    if (strcmp(pName, "vkDestroyQueryPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyQueryPool);
    if (strcmp(pName, "vkGetQueryPoolResults") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetQueryPoolResults);
    if (strcmp(pName, "vkCreateBuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateBuffer);
    if (strcmp(pName, "vkDestroyBuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyBuffer);
    if (strcmp(pName, "vkCreateImage") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateImage);
    if (strcmp(pName, "vkDestroyImage") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyImage);
    if (strcmp(pName, "vkGetImageSubresourceLayout") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageSubresourceLayout);
    if (strcmp(pName, "vkCreateImageView") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateImageView);
    if (strcmp(pName, "vkDestroyImageView") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyImageView);
    if (strcmp(pName, "vkCreateCommandPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateCommandPool);
    if (strcmp(pName, "vkDestroyCommandPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyCommandPool);
    if (strcmp(pName, "vkResetCommandPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkResetCommandPool);
    if (strcmp(pName, "vkAllocateCommandBuffers") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAllocateCommandBuffers);
    if (strcmp(pName, "vkFreeCommandBuffers") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkFreeCommandBuffers);
    if (strcmp(pName, "vkBeginCommandBuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBeginCommandBuffer);
    if (strcmp(pName, "vkEndCommandBuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkEndCommandBuffer);
    if (strcmp(pName, "vkResetCommandBuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkResetCommandBuffer);
    if (strcmp(pName, "vkCmdCopyBuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyBuffer);
    if (strcmp(pName, "vkCmdCopyImage") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyImage);
    if (strcmp(pName, "vkCmdCopyBufferToImage") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyBufferToImage);
    if (strcmp(pName, "vkCmdCopyImageToBuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyImageToBuffer);
    if (strcmp(pName, "vkCmdUpdateBuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdUpdateBuffer);
    if (strcmp(pName, "vkCmdFillBuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdFillBuffer);
    if (strcmp(pName, "vkCmdPipelineBarrier") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPipelineBarrier);
    if (strcmp(pName, "vkCmdBeginQuery") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginQuery);
    if (strcmp(pName, "vkCmdEndQuery") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndQuery);
    if (strcmp(pName, "vkCmdResetQueryPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdResetQueryPool);
    if (strcmp(pName, "vkCmdWriteTimestamp") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWriteTimestamp);
    if (strcmp(pName, "vkCmdCopyQueryPoolResults") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyQueryPoolResults);
    if (strcmp(pName, "vkCmdExecuteCommands") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdExecuteCommands);
    if (strcmp(pName, "vkCreateEvent") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateEvent);
    if (strcmp(pName, "vkDestroyEvent") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyEvent);
    if (strcmp(pName, "vkGetEventStatus") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetEventStatus);
    if (strcmp(pName, "vkSetEvent") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetEvent);
    if (strcmp(pName, "vkResetEvent") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkResetEvent);
    if (strcmp(pName, "vkCreateBufferView") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateBufferView);
    if (strcmp(pName, "vkDestroyBufferView") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyBufferView);
    if (strcmp(pName, "vkCreateShaderModule") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateShaderModule);
    if (strcmp(pName, "vkDestroyShaderModule") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyShaderModule);
    if (strcmp(pName, "vkCreatePipelineCache") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreatePipelineCache);
    if (strcmp(pName, "vkDestroyPipelineCache") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyPipelineCache);
    if (strcmp(pName, "vkGetPipelineCacheData") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPipelineCacheData);
    if (strcmp(pName, "vkMergePipelineCaches") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkMergePipelineCaches);
    if (strcmp(pName, "vkCreateComputePipelines") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateComputePipelines);
    if (strcmp(pName, "vkDestroyPipeline") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyPipeline);
    if (strcmp(pName, "vkCreatePipelineLayout") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreatePipelineLayout);
    if (strcmp(pName, "vkDestroyPipelineLayout") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyPipelineLayout);
    if (strcmp(pName, "vkCreateSampler") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateSampler);
    if (strcmp(pName, "vkDestroySampler") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroySampler);
    if (strcmp(pName, "vkCreateDescriptorSetLayout") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDescriptorSetLayout);
    if (strcmp(pName, "vkDestroyDescriptorSetLayout") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyDescriptorSetLayout);
    if (strcmp(pName, "vkCreateDescriptorPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDescriptorPool);
    if (strcmp(pName, "vkDestroyDescriptorPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyDescriptorPool);
    if (strcmp(pName, "vkResetDescriptorPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkResetDescriptorPool);
    if (strcmp(pName, "vkAllocateDescriptorSets") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAllocateDescriptorSets);
    if (strcmp(pName, "vkFreeDescriptorSets") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkFreeDescriptorSets);
    if (strcmp(pName, "vkUpdateDescriptorSets") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUpdateDescriptorSets);
    if (strcmp(pName, "vkCmdBindPipeline") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindPipeline);
    if (strcmp(pName, "vkCmdBindDescriptorSets") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindDescriptorSets);
    if (strcmp(pName, "vkCmdClearColorImage") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdClearColorImage);
    if (strcmp(pName, "vkCmdDispatch") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDispatch);
    if (strcmp(pName, "vkCmdDispatchIndirect") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDispatchIndirect);
    if (strcmp(pName, "vkCmdSetEvent") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetEvent);
    if (strcmp(pName, "vkCmdResetEvent") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdResetEvent);
    if (strcmp(pName, "vkCmdWaitEvents") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWaitEvents);
    if (strcmp(pName, "vkCmdPushConstants") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushConstants);
    if (strcmp(pName, "vkCreateGraphicsPipelines") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateGraphicsPipelines);
    if (strcmp(pName, "vkCreateFramebuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateFramebuffer);
    if (strcmp(pName, "vkDestroyFramebuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyFramebuffer);
    if (strcmp(pName, "vkCreateRenderPass") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateRenderPass);
    if (strcmp(pName, "vkDestroyRenderPass") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyRenderPass);
    if (strcmp(pName, "vkGetRenderAreaGranularity") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetRenderAreaGranularity);
    if (strcmp(pName, "vkCmdSetViewport") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetViewport);
    if (strcmp(pName, "vkCmdSetScissor") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetScissor);
    if (strcmp(pName, "vkCmdSetLineWidth") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetLineWidth);
    if (strcmp(pName, "vkCmdSetDepthBias") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthBias);
    if (strcmp(pName, "vkCmdSetBlendConstants") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetBlendConstants);
    if (strcmp(pName, "vkCmdSetDepthBounds") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthBounds);
    if (strcmp(pName, "vkCmdSetStencilCompareMask") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetStencilCompareMask);
    if (strcmp(pName, "vkCmdSetStencilWriteMask") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetStencilWriteMask);
    if (strcmp(pName, "vkCmdSetStencilReference") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetStencilReference);
    if (strcmp(pName, "vkCmdBindIndexBuffer") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindIndexBuffer);
    if (strcmp(pName, "vkCmdBindVertexBuffers") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindVertexBuffers);
    if (strcmp(pName, "vkCmdDraw") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDraw);
    if (strcmp(pName, "vkCmdDrawIndexed") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndexed);
    if (strcmp(pName, "vkCmdDrawIndirect") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndirect);
    if (strcmp(pName, "vkCmdDrawIndexedIndirect") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndexedIndirect);
    if (strcmp(pName, "vkCmdBlitImage") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBlitImage);
    if (strcmp(pName, "vkCmdClearDepthStencilImage") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdClearDepthStencilImage);
    if (strcmp(pName, "vkCmdClearAttachments") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdClearAttachments);
    if (strcmp(pName, "vkCmdResolveImage") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdResolveImage);
    if (strcmp(pName, "vkCmdBeginRenderPass") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginRenderPass);
    if (strcmp(pName, "vkCmdNextSubpass") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdNextSubpass);
    if (strcmp(pName, "vkCmdEndRenderPass") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndRenderPass);
    if (strcmp(pName, "vkBindBufferMemory2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindBufferMemory2);
    if (strcmp(pName, "vkBindImageMemory2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindImageMemory2);
    if (strcmp(pName, "vkGetDeviceGroupPeerMemoryFeatures") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceGroupPeerMemoryFeatures);
    if (strcmp(pName, "vkCmdSetDeviceMask") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDeviceMask);
    if (strcmp(pName, "vkGetImageMemoryRequirements2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageMemoryRequirements2);
    if (strcmp(pName, "vkGetBufferMemoryRequirements2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetBufferMemoryRequirements2);
    if (strcmp(pName, "vkGetImageSparseMemoryRequirements2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageSparseMemoryRequirements2);
    if (strcmp(pName, "vkTrimCommandPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkTrimCommandPool);
    if (strcmp(pName, "vkGetDeviceQueue2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceQueue2);
    if (strcmp(pName, "vkCmdDispatchBase") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDispatchBase);
    if (strcmp(pName, "vkCreateDescriptorUpdateTemplate") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDescriptorUpdateTemplate);
    if (strcmp(pName, "vkDestroyDescriptorUpdateTemplate") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyDescriptorUpdateTemplate);
    if (strcmp(pName, "vkUpdateDescriptorSetWithTemplate") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUpdateDescriptorSetWithTemplate);
    if (strcmp(pName, "vkGetDescriptorSetLayoutSupport") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDescriptorSetLayoutSupport);
    if (strcmp(pName, "vkCreateSamplerYcbcrConversion") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateSamplerYcbcrConversion);
    if (strcmp(pName, "vkDestroySamplerYcbcrConversion") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroySamplerYcbcrConversion);
    if (strcmp(pName, "vkResetQueryPool") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkResetQueryPool);
    if (strcmp(pName, "vkGetSemaphoreCounterValue") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSemaphoreCounterValue);
    if (strcmp(pName, "vkWaitSemaphores") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkWaitSemaphores);
    if (strcmp(pName, "vkSignalSemaphore") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSignalSemaphore);
    if (strcmp(pName, "vkGetBufferDeviceAddress") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetBufferDeviceAddress);
    if (strcmp(pName, "vkGetBufferOpaqueCaptureAddress") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetBufferOpaqueCaptureAddress);
    if (strcmp(pName, "vkGetDeviceMemoryOpaqueCaptureAddress") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceMemoryOpaqueCaptureAddress);
    if (strcmp(pName, "vkCmdDrawIndirectCount") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndirectCount);
    if (strcmp(pName, "vkCmdDrawIndexedIndirectCount") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndexedIndirectCount);
    if (strcmp(pName, "vkCreateRenderPass2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateRenderPass2);
    if (strcmp(pName, "vkCmdBeginRenderPass2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginRenderPass2);
    if (strcmp(pName, "vkCmdNextSubpass2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdNextSubpass2);
    if (strcmp(pName, "vkCmdEndRenderPass2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndRenderPass2);
    if (strcmp(pName, "vkCreatePrivateDataSlot") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreatePrivateDataSlot);
    if (strcmp(pName, "vkDestroyPrivateDataSlot") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyPrivateDataSlot);
    if (strcmp(pName, "vkSetPrivateData") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetPrivateData);
    if (strcmp(pName, "vkGetPrivateData") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPrivateData);
    if (strcmp(pName, "vkCmdPipelineBarrier2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPipelineBarrier2);
    if (strcmp(pName, "vkCmdWriteTimestamp2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWriteTimestamp2);
    if (strcmp(pName, "vkQueueSubmit2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueSubmit2);
    if (strcmp(pName, "vkCmdCopyBuffer2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyBuffer2);
    if (strcmp(pName, "vkCmdCopyImage2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyImage2);
    if (strcmp(pName, "vkCmdCopyBufferToImage2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyBufferToImage2);
    if (strcmp(pName, "vkCmdCopyImageToBuffer2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyImageToBuffer2);
    if (strcmp(pName, "vkGetDeviceBufferMemoryRequirements") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceBufferMemoryRequirements);
    if (strcmp(pName, "vkGetDeviceImageMemoryRequirements") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceImageMemoryRequirements);
    if (strcmp(pName, "vkGetDeviceImageSparseMemoryRequirements") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceImageSparseMemoryRequirements);
    if (strcmp(pName, "vkCmdSetEvent2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetEvent2);
    if (strcmp(pName, "vkCmdResetEvent2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdResetEvent2);
    if (strcmp(pName, "vkCmdWaitEvents2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWaitEvents2);
    if (strcmp(pName, "vkCmdBlitImage2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBlitImage2);
    if (strcmp(pName, "vkCmdResolveImage2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdResolveImage2);
    if (strcmp(pName, "vkCmdBeginRendering") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginRendering);
    if (strcmp(pName, "vkCmdEndRendering") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndRendering);
    if (strcmp(pName, "vkCmdSetCullMode") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetCullMode);
    if (strcmp(pName, "vkCmdSetFrontFace") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetFrontFace);
    if (strcmp(pName, "vkCmdSetPrimitiveTopology") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetPrimitiveTopology);
    if (strcmp(pName, "vkCmdSetViewportWithCount") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetViewportWithCount);
    if (strcmp(pName, "vkCmdSetScissorWithCount") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetScissorWithCount);
    if (strcmp(pName, "vkCmdBindVertexBuffers2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindVertexBuffers2);
    if (strcmp(pName, "vkCmdSetDepthTestEnable") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthTestEnable);
    if (strcmp(pName, "vkCmdSetDepthWriteEnable") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthWriteEnable);
    if (strcmp(pName, "vkCmdSetDepthCompareOp") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthCompareOp);
    if (strcmp(pName, "vkCmdSetDepthBoundsTestEnable") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthBoundsTestEnable);
    if (strcmp(pName, "vkCmdSetStencilTestEnable") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetStencilTestEnable);
    if (strcmp(pName, "vkCmdSetStencilOp") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetStencilOp);
    if (strcmp(pName, "vkCmdSetRasterizerDiscardEnable") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetRasterizerDiscardEnable);
    if (strcmp(pName, "vkCmdSetDepthBiasEnable") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthBiasEnable);
    if (strcmp(pName, "vkCmdSetPrimitiveRestartEnable") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetPrimitiveRestartEnable);
    if (strcmp(pName, "vkMapMemory2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkMapMemory2);
    if (strcmp(pName, "vkUnmapMemory2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUnmapMemory2);
    if (strcmp(pName, "vkGetDeviceImageSubresourceLayout") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceImageSubresourceLayout);
    if (strcmp(pName, "vkGetImageSubresourceLayout2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageSubresourceLayout2);
    if (strcmp(pName, "vkCopyMemoryToImage") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyMemoryToImage);
    if (strcmp(pName, "vkCopyImageToMemory") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyImageToMemory);
    if (strcmp(pName, "vkCopyImageToImage") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyImageToImage);
    if (strcmp(pName, "vkTransitionImageLayout") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkTransitionImageLayout);
    if (strcmp(pName, "vkCmdPushDescriptorSet") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushDescriptorSet);
    if (strcmp(pName, "vkCmdPushDescriptorSetWithTemplate") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushDescriptorSetWithTemplate);
    if (strcmp(pName, "vkCmdBindDescriptorSets2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindDescriptorSets2);
    if (strcmp(pName, "vkCmdPushConstants2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushConstants2);
    if (strcmp(pName, "vkCmdPushDescriptorSet2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushDescriptorSet2);
    if (strcmp(pName, "vkCmdPushDescriptorSetWithTemplate2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushDescriptorSetWithTemplate2);
    if (strcmp(pName, "vkCmdSetLineStipple") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetLineStipple);
    if (strcmp(pName, "vkCmdBindIndexBuffer2") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindIndexBuffer2);
    if (strcmp(pName, "vkGetRenderingAreaGranularity") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetRenderingAreaGranularity);
    if (strcmp(pName, "vkCmdSetRenderingAttachmentLocations") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetRenderingAttachmentLocations);
    if (strcmp(pName, "vkCmdSetRenderingInputAttachmentIndices") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetRenderingInputAttachmentIndices);
    if (strcmp(pName, "vkCreateSwapchainKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateSwapchainKHR);
    if (strcmp(pName, "vkDestroySwapchainKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroySwapchainKHR);
    if (strcmp(pName, "vkGetSwapchainImagesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSwapchainImagesKHR);
    if (strcmp(pName, "vkAcquireNextImageKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAcquireNextImageKHR);
    if (strcmp(pName, "vkQueuePresentKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueuePresentKHR);
    if (strcmp(pName, "vkGetDeviceGroupPresentCapabilitiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceGroupPresentCapabilitiesKHR);
    if (strcmp(pName, "vkGetDeviceGroupSurfacePresentModesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceGroupSurfacePresentModesKHR);
    if (strcmp(pName, "vkAcquireNextImage2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAcquireNextImage2KHR);
    if (strcmp(pName, "vkCreateSharedSwapchainsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateSharedSwapchainsKHR);
    if (strcmp(pName, "vkCreateVideoSessionKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateVideoSessionKHR);
    if (strcmp(pName, "vkDestroyVideoSessionKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyVideoSessionKHR);
    if (strcmp(pName, "vkGetVideoSessionMemoryRequirementsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetVideoSessionMemoryRequirementsKHR);
    if (strcmp(pName, "vkBindVideoSessionMemoryKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindVideoSessionMemoryKHR);
    if (strcmp(pName, "vkCreateVideoSessionParametersKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateVideoSessionParametersKHR);
    if (strcmp(pName, "vkUpdateVideoSessionParametersKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUpdateVideoSessionParametersKHR);
    if (strcmp(pName, "vkDestroyVideoSessionParametersKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyVideoSessionParametersKHR);
    if (strcmp(pName, "vkCmdBeginVideoCodingKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginVideoCodingKHR);
    if (strcmp(pName, "vkCmdEndVideoCodingKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndVideoCodingKHR);
    if (strcmp(pName, "vkCmdControlVideoCodingKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdControlVideoCodingKHR);
    if (strcmp(pName, "vkCmdDecodeVideoKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDecodeVideoKHR);
    if (strcmp(pName, "vkCmdBeginRenderingKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginRenderingKHR);
    if (strcmp(pName, "vkCmdEndRenderingKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndRenderingKHR);
    if (strcmp(pName, "vkGetDeviceGroupPeerMemoryFeaturesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceGroupPeerMemoryFeaturesKHR);
    if (strcmp(pName, "vkCmdSetDeviceMaskKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDeviceMaskKHR);
    if (strcmp(pName, "vkCmdDispatchBaseKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDispatchBaseKHR);
    if (strcmp(pName, "vkTrimCommandPoolKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkTrimCommandPoolKHR);
#if defined(VK_USE_PLATFORM_WIN32_KHR)
    if (strcmp(pName, "vkGetMemoryWin32HandleKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryWin32HandleKHR);
    if (strcmp(pName, "vkGetMemoryWin32HandlePropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryWin32HandlePropertiesKHR);
#endif  // VK_USE_PLATFORM_WIN32_KHR
    if (strcmp(pName, "vkGetMemoryFdKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryFdKHR);
    if (strcmp(pName, "vkGetMemoryFdPropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryFdPropertiesKHR);
#if defined(VK_USE_PLATFORM_WIN32_KHR)
    if (strcmp(pName, "vkImportSemaphoreWin32HandleKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkImportSemaphoreWin32HandleKHR);
    if (strcmp(pName, "vkGetSemaphoreWin32HandleKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSemaphoreWin32HandleKHR);
#endif  // VK_USE_PLATFORM_WIN32_KHR
    if (strcmp(pName, "vkImportSemaphoreFdKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkImportSemaphoreFdKHR);
    if (strcmp(pName, "vkGetSemaphoreFdKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSemaphoreFdKHR);
    if (strcmp(pName, "vkCmdPushDescriptorSetKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushDescriptorSetKHR);
    if (strcmp(pName, "vkCmdPushDescriptorSetWithTemplateKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushDescriptorSetWithTemplateKHR);
    if (strcmp(pName, "vkCreateDescriptorUpdateTemplateKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDescriptorUpdateTemplateKHR);
    if (strcmp(pName, "vkDestroyDescriptorUpdateTemplateKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyDescriptorUpdateTemplateKHR);
    if (strcmp(pName, "vkUpdateDescriptorSetWithTemplateKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUpdateDescriptorSetWithTemplateKHR);
    if (strcmp(pName, "vkCreateRenderPass2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateRenderPass2KHR);
    if (strcmp(pName, "vkCmdBeginRenderPass2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginRenderPass2KHR);
    if (strcmp(pName, "vkCmdNextSubpass2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdNextSubpass2KHR);
    if (strcmp(pName, "vkCmdEndRenderPass2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndRenderPass2KHR);
    if (strcmp(pName, "vkGetSwapchainStatusKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSwapchainStatusKHR);
#if defined(VK_USE_PLATFORM_WIN32_KHR)
    if (strcmp(pName, "vkImportFenceWin32HandleKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkImportFenceWin32HandleKHR);
    if (strcmp(pName, "vkGetFenceWin32HandleKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetFenceWin32HandleKHR);
#endif  // VK_USE_PLATFORM_WIN32_KHR
    if (strcmp(pName, "vkImportFenceFdKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkImportFenceFdKHR);
    if (strcmp(pName, "vkGetFenceFdKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetFenceFdKHR);
    if (strcmp(pName, "vkAcquireProfilingLockKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAcquireProfilingLockKHR);
    if (strcmp(pName, "vkReleaseProfilingLockKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkReleaseProfilingLockKHR);
    if (strcmp(pName, "vkGetImageMemoryRequirements2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageMemoryRequirements2KHR);
    if (strcmp(pName, "vkGetBufferMemoryRequirements2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetBufferMemoryRequirements2KHR);
    if (strcmp(pName, "vkGetImageSparseMemoryRequirements2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageSparseMemoryRequirements2KHR);
    if (strcmp(pName, "vkCreateSamplerYcbcrConversionKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateSamplerYcbcrConversionKHR);
    if (strcmp(pName, "vkDestroySamplerYcbcrConversionKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroySamplerYcbcrConversionKHR);
    if (strcmp(pName, "vkBindBufferMemory2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindBufferMemory2KHR);
    if (strcmp(pName, "vkBindImageMemory2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindImageMemory2KHR);
    if (strcmp(pName, "vkGetDescriptorSetLayoutSupportKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDescriptorSetLayoutSupportKHR);
    if (strcmp(pName, "vkCmdDrawIndirectCountKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndirectCountKHR);
    if (strcmp(pName, "vkCmdDrawIndexedIndirectCountKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndexedIndirectCountKHR);
    if (strcmp(pName, "vkGetSemaphoreCounterValueKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSemaphoreCounterValueKHR);
    if (strcmp(pName, "vkWaitSemaphoresKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkWaitSemaphoresKHR);
    if (strcmp(pName, "vkSignalSemaphoreKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSignalSemaphoreKHR);
    if (strcmp(pName, "vkCmdSetFragmentShadingRateKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetFragmentShadingRateKHR);
    if (strcmp(pName, "vkCmdSetRenderingAttachmentLocationsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetRenderingAttachmentLocationsKHR);
    if (strcmp(pName, "vkCmdSetRenderingInputAttachmentIndicesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetRenderingInputAttachmentIndicesKHR);
    if (strcmp(pName, "vkWaitForPresentKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkWaitForPresentKHR);
    if (strcmp(pName, "vkGetBufferDeviceAddressKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetBufferDeviceAddressKHR);
    if (strcmp(pName, "vkGetBufferOpaqueCaptureAddressKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetBufferOpaqueCaptureAddressKHR);
    if (strcmp(pName, "vkGetDeviceMemoryOpaqueCaptureAddressKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceMemoryOpaqueCaptureAddressKHR);
    if (strcmp(pName, "vkCreateDeferredOperationKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDeferredOperationKHR);
    if (strcmp(pName, "vkDestroyDeferredOperationKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyDeferredOperationKHR);
    if (strcmp(pName, "vkGetDeferredOperationMaxConcurrencyKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeferredOperationMaxConcurrencyKHR);
    if (strcmp(pName, "vkGetDeferredOperationResultKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeferredOperationResultKHR);
    if (strcmp(pName, "vkDeferredOperationJoinKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDeferredOperationJoinKHR);
    if (strcmp(pName, "vkGetPipelineExecutablePropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPipelineExecutablePropertiesKHR);
    if (strcmp(pName, "vkGetPipelineExecutableStatisticsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPipelineExecutableStatisticsKHR);
    if (strcmp(pName, "vkGetPipelineExecutableInternalRepresentationsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPipelineExecutableInternalRepresentationsKHR);
    if (strcmp(pName, "vkMapMemory2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkMapMemory2KHR);
    if (strcmp(pName, "vkUnmapMemory2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUnmapMemory2KHR);
    if (strcmp(pName, "vkGetEncodedVideoSessionParametersKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetEncodedVideoSessionParametersKHR);
    if (strcmp(pName, "vkCmdEncodeVideoKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEncodeVideoKHR);
    if (strcmp(pName, "vkCmdSetEvent2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetEvent2KHR);
    if (strcmp(pName, "vkCmdResetEvent2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdResetEvent2KHR);
    if (strcmp(pName, "vkCmdWaitEvents2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWaitEvents2KHR);
    if (strcmp(pName, "vkCmdPipelineBarrier2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPipelineBarrier2KHR);
    if (strcmp(pName, "vkCmdWriteTimestamp2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWriteTimestamp2KHR);
    if (strcmp(pName, "vkQueueSubmit2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueSubmit2KHR);
    if (strcmp(pName, "vkCmdBindIndexBuffer3KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindIndexBuffer3KHR);
    if (strcmp(pName, "vkCmdBindVertexBuffers3KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindVertexBuffers3KHR);
    if (strcmp(pName, "vkCmdDrawIndirect2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndirect2KHR);
    if (strcmp(pName, "vkCmdDrawIndexedIndirect2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndexedIndirect2KHR);
    if (strcmp(pName, "vkCmdDispatchIndirect2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDispatchIndirect2KHR);
    if (strcmp(pName, "vkCmdCopyMemoryKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyMemoryKHR);
    if (strcmp(pName, "vkCmdCopyMemoryToImageKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyMemoryToImageKHR);
    if (strcmp(pName, "vkCmdCopyImageToMemoryKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyImageToMemoryKHR);
    if (strcmp(pName, "vkCmdUpdateMemoryKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdUpdateMemoryKHR);
    if (strcmp(pName, "vkCmdFillMemoryKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdFillMemoryKHR);
    if (strcmp(pName, "vkCmdCopyQueryPoolResultsToMemoryKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyQueryPoolResultsToMemoryKHR);
    if (strcmp(pName, "vkCmdDrawIndirectCount2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndirectCount2KHR);
    if (strcmp(pName, "vkCmdDrawIndexedIndirectCount2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndexedIndirectCount2KHR);
    if (strcmp(pName, "vkCmdBeginConditionalRendering2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginConditionalRendering2EXT);
    if (strcmp(pName, "vkCmdBindTransformFeedbackBuffers2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindTransformFeedbackBuffers2EXT);
    if (strcmp(pName, "vkCmdBeginTransformFeedback2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginTransformFeedback2EXT);
    if (strcmp(pName, "vkCmdEndTransformFeedback2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndTransformFeedback2EXT);
    if (strcmp(pName, "vkCmdDrawIndirectByteCount2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndirectByteCount2EXT);
    if (strcmp(pName, "vkCmdDrawMeshTasksIndirect2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawMeshTasksIndirect2EXT);
    if (strcmp(pName, "vkCmdDrawMeshTasksIndirectCount2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawMeshTasksIndirectCount2EXT);
    if (strcmp(pName, "vkCmdWriteMarkerToMemoryAMD") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWriteMarkerToMemoryAMD);
    if (strcmp(pName, "vkCreateAccelerationStructure2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateAccelerationStructure2KHR);
    if (strcmp(pName, "vkCmdCopyBuffer2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyBuffer2KHR);
    if (strcmp(pName, "vkCmdCopyImage2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyImage2KHR);
    if (strcmp(pName, "vkCmdCopyBufferToImage2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyBufferToImage2KHR);
    if (strcmp(pName, "vkCmdCopyImageToBuffer2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyImageToBuffer2KHR);
    if (strcmp(pName, "vkCmdBlitImage2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBlitImage2KHR);
    if (strcmp(pName, "vkCmdResolveImage2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdResolveImage2KHR);
    if (strcmp(pName, "vkCmdTraceRaysIndirect2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdTraceRaysIndirect2KHR);
    if (strcmp(pName, "vkGetDeviceBufferMemoryRequirementsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceBufferMemoryRequirementsKHR);
    if (strcmp(pName, "vkGetDeviceImageMemoryRequirementsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceImageMemoryRequirementsKHR);
    if (strcmp(pName, "vkGetDeviceImageSparseMemoryRequirementsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceImageSparseMemoryRequirementsKHR);
    if (strcmp(pName, "vkCmdBindIndexBuffer2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindIndexBuffer2KHR);
    if (strcmp(pName, "vkGetRenderingAreaGranularityKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetRenderingAreaGranularityKHR);
    if (strcmp(pName, "vkGetDeviceImageSubresourceLayoutKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceImageSubresourceLayoutKHR);
    if (strcmp(pName, "vkGetImageSubresourceLayout2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageSubresourceLayout2KHR);
    if (strcmp(pName, "vkWaitForPresent2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkWaitForPresent2KHR);
    if (strcmp(pName, "vkCreatePipelineBinariesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreatePipelineBinariesKHR);
    if (strcmp(pName, "vkDestroyPipelineBinaryKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyPipelineBinaryKHR);
    if (strcmp(pName, "vkGetPipelineKeyKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPipelineKeyKHR);
    if (strcmp(pName, "vkGetPipelineBinaryDataKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPipelineBinaryDataKHR);
    if (strcmp(pName, "vkReleaseCapturedPipelineDataKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkReleaseCapturedPipelineDataKHR);
    if (strcmp(pName, "vkReleaseSwapchainImagesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkReleaseSwapchainImagesKHR);
    if (strcmp(pName, "vkCmdSetLineStippleKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetLineStippleKHR);
    if (strcmp(pName, "vkGetCalibratedTimestampsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetCalibratedTimestampsKHR);
    if (strcmp(pName, "vkCmdBindDescriptorSets2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindDescriptorSets2KHR);
    if (strcmp(pName, "vkCmdPushConstants2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushConstants2KHR);
    if (strcmp(pName, "vkCmdPushDescriptorSet2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushDescriptorSet2KHR);
    if (strcmp(pName, "vkCmdPushDescriptorSetWithTemplate2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushDescriptorSetWithTemplate2KHR);
    if (strcmp(pName, "vkCmdSetDescriptorBufferOffsets2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDescriptorBufferOffsets2EXT);
    if (strcmp(pName, "vkCmdBindDescriptorBufferEmbeddedSamplers2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindDescriptorBufferEmbeddedSamplers2EXT);
    if (strcmp(pName, "vkCmdCopyMemoryIndirectKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyMemoryIndirectKHR);
    if (strcmp(pName, "vkCmdCopyMemoryToImageIndirectKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyMemoryToImageIndirectKHR);
    if (strcmp(pName, "vkGetDeviceFaultReportsKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceFaultReportsKHR);
    if (strcmp(pName, "vkGetDeviceFaultDebugInfoKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceFaultDebugInfoKHR);
    if (strcmp(pName, "vkCmdEndRendering2KHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndRendering2KHR);
    if (strcmp(pName, "vkDebugMarkerSetObjectTagEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDebugMarkerSetObjectTagEXT);
    if (strcmp(pName, "vkDebugMarkerSetObjectNameEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDebugMarkerSetObjectNameEXT);
    if (strcmp(pName, "vkCmdDebugMarkerBeginEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDebugMarkerBeginEXT);
    if (strcmp(pName, "vkCmdDebugMarkerEndEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDebugMarkerEndEXT);
    if (strcmp(pName, "vkCmdDebugMarkerInsertEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDebugMarkerInsertEXT);
    if (strcmp(pName, "vkCmdBindTransformFeedbackBuffersEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindTransformFeedbackBuffersEXT);
    if (strcmp(pName, "vkCmdBeginTransformFeedbackEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginTransformFeedbackEXT);
    if (strcmp(pName, "vkCmdEndTransformFeedbackEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndTransformFeedbackEXT);
    if (strcmp(pName, "vkCmdBeginQueryIndexedEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginQueryIndexedEXT);
    if (strcmp(pName, "vkCmdEndQueryIndexedEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndQueryIndexedEXT);
    if (strcmp(pName, "vkCmdDrawIndirectByteCountEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndirectByteCountEXT);
    if (strcmp(pName, "vkCreateCuModuleNVX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateCuModuleNVX);
    if (strcmp(pName, "vkCreateCuFunctionNVX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateCuFunctionNVX);
    if (strcmp(pName, "vkDestroyCuModuleNVX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyCuModuleNVX);
    if (strcmp(pName, "vkDestroyCuFunctionNVX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyCuFunctionNVX);
    if (strcmp(pName, "vkCmdCuLaunchKernelNVX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCuLaunchKernelNVX);
    if (strcmp(pName, "vkGetImageViewHandleNVX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageViewHandleNVX);
    if (strcmp(pName, "vkGetImageViewHandle64NVX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageViewHandle64NVX);
    if (strcmp(pName, "vkGetImageViewAddressNVX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageViewAddressNVX);
    if (strcmp(pName, "vkGetDeviceCombinedImageSamplerIndexNVX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceCombinedImageSamplerIndexNVX);
    if (strcmp(pName, "vkCmdDrawIndirectCountAMD") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndirectCountAMD);
    if (strcmp(pName, "vkCmdDrawIndexedIndirectCountAMD") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawIndexedIndirectCountAMD);
    if (strcmp(pName, "vkGetShaderInfoAMD") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetShaderInfoAMD);
#if defined(VK_USE_PLATFORM_WIN32_KHR)
    if (strcmp(pName, "vkGetMemoryWin32HandleNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryWin32HandleNV);
#endif  // VK_USE_PLATFORM_WIN32_KHR
    if (strcmp(pName, "vkCmdBeginConditionalRenderingEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginConditionalRenderingEXT);
    if (strcmp(pName, "vkCmdEndConditionalRenderingEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndConditionalRenderingEXT);
    if (strcmp(pName, "vkCmdSetViewportWScalingNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetViewportWScalingNV);
    if (strcmp(pName, "vkDisplayPowerControlEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDisplayPowerControlEXT);
    if (strcmp(pName, "vkRegisterDeviceEventEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkRegisterDeviceEventEXT);
    if (strcmp(pName, "vkRegisterDisplayEventEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkRegisterDisplayEventEXT);
    if (strcmp(pName, "vkGetSwapchainCounterEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSwapchainCounterEXT);
    if (strcmp(pName, "vkGetRefreshCycleDurationGOOGLE") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetRefreshCycleDurationGOOGLE);
    if (strcmp(pName, "vkGetPastPresentationTimingGOOGLE") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPastPresentationTimingGOOGLE);
    if (strcmp(pName, "vkCmdSetDiscardRectangleEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDiscardRectangleEXT);
    if (strcmp(pName, "vkCmdSetDiscardRectangleEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDiscardRectangleEnableEXT);
    if (strcmp(pName, "vkCmdSetDiscardRectangleModeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDiscardRectangleModeEXT);
    if (strcmp(pName, "vkSetHdrMetadataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetHdrMetadataEXT);
    if (strcmp(pName, "vkSetDebugUtilsObjectNameEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetDebugUtilsObjectNameEXT);
    if (strcmp(pName, "vkSetDebugUtilsObjectTagEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetDebugUtilsObjectTagEXT);
    if (strcmp(pName, "vkQueueBeginDebugUtilsLabelEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueBeginDebugUtilsLabelEXT);
    if (strcmp(pName, "vkQueueEndDebugUtilsLabelEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueEndDebugUtilsLabelEXT);
    if (strcmp(pName, "vkQueueInsertDebugUtilsLabelEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueInsertDebugUtilsLabelEXT);
    if (strcmp(pName, "vkCmdBeginDebugUtilsLabelEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginDebugUtilsLabelEXT);
    if (strcmp(pName, "vkCmdEndDebugUtilsLabelEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndDebugUtilsLabelEXT);
    if (strcmp(pName, "vkCmdInsertDebugUtilsLabelEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdInsertDebugUtilsLabelEXT);
#if defined(VK_USE_PLATFORM_ANDROID_KHR)
    if (strcmp(pName, "vkGetAndroidHardwareBufferPropertiesANDROID") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetAndroidHardwareBufferPropertiesANDROID);
    if (strcmp(pName, "vkGetMemoryAndroidHardwareBufferANDROID") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryAndroidHardwareBufferANDROID);
#endif  // VK_USE_PLATFORM_ANDROID_KHR
#if defined(VK_ENABLE_BETA_EXTENSIONS)
    if (strcmp(pName, "vkCreateExecutionGraphPipelinesAMDX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateExecutionGraphPipelinesAMDX);
    if (strcmp(pName, "vkGetExecutionGraphPipelineScratchSizeAMDX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetExecutionGraphPipelineScratchSizeAMDX);
    if (strcmp(pName, "vkGetExecutionGraphPipelineNodeIndexAMDX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetExecutionGraphPipelineNodeIndexAMDX);
    if (strcmp(pName, "vkCmdInitializeGraphScratchMemoryAMDX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdInitializeGraphScratchMemoryAMDX);
    if (strcmp(pName, "vkCmdDispatchGraphAMDX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDispatchGraphAMDX);
    if (strcmp(pName, "vkCmdDispatchGraphIndirectAMDX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDispatchGraphIndirectAMDX);
    if (strcmp(pName, "vkCmdDispatchGraphIndirectCountAMDX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDispatchGraphIndirectCountAMDX);
#endif  // VK_ENABLE_BETA_EXTENSIONS
    if (strcmp(pName, "vkWriteSamplerDescriptorsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkWriteSamplerDescriptorsEXT);
    if (strcmp(pName, "vkWriteResourceDescriptorsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkWriteResourceDescriptorsEXT);
    if (strcmp(pName, "vkCmdBindSamplerHeapEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindSamplerHeapEXT);
    if (strcmp(pName, "vkCmdBindResourceHeapEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindResourceHeapEXT);
    if (strcmp(pName, "vkCmdPushDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPushDataEXT);
    if (strcmp(pName, "vkGetImageOpaqueCaptureDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageOpaqueCaptureDataEXT);
    if (strcmp(pName, "vkRegisterCustomBorderColorEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkRegisterCustomBorderColorEXT);
    if (strcmp(pName, "vkUnregisterCustomBorderColorEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUnregisterCustomBorderColorEXT);
    if (strcmp(pName, "vkGetTensorOpaqueCaptureDataARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetTensorOpaqueCaptureDataARM);
    if (strcmp(pName, "vkCmdSetSampleLocationsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetSampleLocationsEXT);
    if (strcmp(pName, "vkGetImageDrmFormatModifierPropertiesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageDrmFormatModifierPropertiesEXT);
    if (strcmp(pName, "vkCreateValidationCacheEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateValidationCacheEXT);
    if (strcmp(pName, "vkDestroyValidationCacheEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyValidationCacheEXT);
    if (strcmp(pName, "vkMergeValidationCachesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkMergeValidationCachesEXT);
    if (strcmp(pName, "vkGetValidationCacheDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetValidationCacheDataEXT);
    if (strcmp(pName, "vkCmdBindShadingRateImageNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindShadingRateImageNV);
    if (strcmp(pName, "vkCmdSetViewportShadingRatePaletteNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetViewportShadingRatePaletteNV);
    if (strcmp(pName, "vkCmdSetCoarseSampleOrderNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetCoarseSampleOrderNV);
    if (strcmp(pName, "vkCreateAccelerationStructureNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateAccelerationStructureNV);
    if (strcmp(pName, "vkDestroyAccelerationStructureNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyAccelerationStructureNV);
    if (strcmp(pName, "vkGetAccelerationStructureMemoryRequirementsNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetAccelerationStructureMemoryRequirementsNV);
    if (strcmp(pName, "vkBindAccelerationStructureMemoryNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindAccelerationStructureMemoryNV);
    if (strcmp(pName, "vkCmdBuildAccelerationStructureNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBuildAccelerationStructureNV);
    if (strcmp(pName, "vkCmdCopyAccelerationStructureNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyAccelerationStructureNV);
    if (strcmp(pName, "vkCmdTraceRaysNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdTraceRaysNV);
    if (strcmp(pName, "vkCreateRayTracingPipelinesNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateRayTracingPipelinesNV);
    if (strcmp(pName, "vkGetRayTracingShaderGroupHandlesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetRayTracingShaderGroupHandlesKHR);
    if (strcmp(pName, "vkGetRayTracingShaderGroupHandlesNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetRayTracingShaderGroupHandlesNV);
    if (strcmp(pName, "vkGetAccelerationStructureHandleNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetAccelerationStructureHandleNV);
    if (strcmp(pName, "vkCmdWriteAccelerationStructuresPropertiesNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWriteAccelerationStructuresPropertiesNV);
    if (strcmp(pName, "vkCompileDeferredNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCompileDeferredNV);
    if (strcmp(pName, "vkGetMemoryHostPointerPropertiesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryHostPointerPropertiesEXT);
    if (strcmp(pName, "vkCmdWriteBufferMarkerAMD") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWriteBufferMarkerAMD);
    if (strcmp(pName, "vkCmdWriteBufferMarker2AMD") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWriteBufferMarker2AMD);
    if (strcmp(pName, "vkGetCalibratedTimestampsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetCalibratedTimestampsEXT);
    if (strcmp(pName, "vkCmdDrawMeshTasksNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawMeshTasksNV);
    if (strcmp(pName, "vkCmdDrawMeshTasksIndirectNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawMeshTasksIndirectNV);
    if (strcmp(pName, "vkCmdDrawMeshTasksIndirectCountNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawMeshTasksIndirectCountNV);
    if (strcmp(pName, "vkCmdSetExclusiveScissorEnableNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetExclusiveScissorEnableNV);
    if (strcmp(pName, "vkCmdSetExclusiveScissorNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetExclusiveScissorNV);
    if (strcmp(pName, "vkCmdSetCheckpointNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetCheckpointNV);
    if (strcmp(pName, "vkGetQueueCheckpointDataNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetQueueCheckpointDataNV);
    if (strcmp(pName, "vkGetQueueCheckpointData2NV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetQueueCheckpointData2NV);
    if (strcmp(pName, "vkSetSwapchainPresentTimingQueueSizeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetSwapchainPresentTimingQueueSizeEXT);
    if (strcmp(pName, "vkGetSwapchainTimingPropertiesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSwapchainTimingPropertiesEXT);
    if (strcmp(pName, "vkGetSwapchainTimeDomainPropertiesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSwapchainTimeDomainPropertiesEXT);
    if (strcmp(pName, "vkGetPastPresentationTimingEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPastPresentationTimingEXT);
    if (strcmp(pName, "vkInitializePerformanceApiINTEL") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkInitializePerformanceApiINTEL);
    if (strcmp(pName, "vkUninitializePerformanceApiINTEL") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUninitializePerformanceApiINTEL);
    if (strcmp(pName, "vkCmdSetPerformanceMarkerINTEL") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetPerformanceMarkerINTEL);
    if (strcmp(pName, "vkCmdSetPerformanceStreamMarkerINTEL") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetPerformanceStreamMarkerINTEL);
    if (strcmp(pName, "vkCmdSetPerformanceOverrideINTEL") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetPerformanceOverrideINTEL);
    if (strcmp(pName, "vkAcquirePerformanceConfigurationINTEL") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAcquirePerformanceConfigurationINTEL);
    if (strcmp(pName, "vkReleasePerformanceConfigurationINTEL") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkReleasePerformanceConfigurationINTEL);
    if (strcmp(pName, "vkQueueSetPerformanceConfigurationINTEL") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueSetPerformanceConfigurationINTEL);
    if (strcmp(pName, "vkGetPerformanceParameterINTEL") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPerformanceParameterINTEL);
    if (strcmp(pName, "vkSetLocalDimmingAMD") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetLocalDimmingAMD);
    if (strcmp(pName, "vkGetBufferDeviceAddressEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetBufferDeviceAddressEXT);
#if defined(VK_USE_PLATFORM_WIN32_KHR)
    if (strcmp(pName, "vkAcquireFullScreenExclusiveModeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAcquireFullScreenExclusiveModeEXT);
    if (strcmp(pName, "vkReleaseFullScreenExclusiveModeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkReleaseFullScreenExclusiveModeEXT);
    if (strcmp(pName, "vkGetDeviceGroupSurfacePresentModes2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceGroupSurfacePresentModes2EXT);
#endif  // VK_USE_PLATFORM_WIN32_KHR
    if (strcmp(pName, "vkCmdSetLineStippleEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetLineStippleEXT);
    if (strcmp(pName, "vkResetQueryPoolEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkResetQueryPoolEXT);
    if (strcmp(pName, "vkCmdSetCullModeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetCullModeEXT);
    if (strcmp(pName, "vkCmdSetFrontFaceEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetFrontFaceEXT);
    if (strcmp(pName, "vkCmdSetPrimitiveTopologyEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetPrimitiveTopologyEXT);
    if (strcmp(pName, "vkCmdSetViewportWithCountEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetViewportWithCountEXT);
    if (strcmp(pName, "vkCmdSetScissorWithCountEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetScissorWithCountEXT);
    if (strcmp(pName, "vkCmdBindVertexBuffers2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindVertexBuffers2EXT);
    if (strcmp(pName, "vkCmdSetDepthTestEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthTestEnableEXT);
    if (strcmp(pName, "vkCmdSetDepthWriteEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthWriteEnableEXT);
    if (strcmp(pName, "vkCmdSetDepthCompareOpEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthCompareOpEXT);
    if (strcmp(pName, "vkCmdSetDepthBoundsTestEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthBoundsTestEnableEXT);
    if (strcmp(pName, "vkCmdSetStencilTestEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetStencilTestEnableEXT);
    if (strcmp(pName, "vkCmdSetStencilOpEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetStencilOpEXT);
    if (strcmp(pName, "vkCopyMemoryToImageEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyMemoryToImageEXT);
    if (strcmp(pName, "vkCopyImageToMemoryEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyImageToMemoryEXT);
    if (strcmp(pName, "vkCopyImageToImageEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyImageToImageEXT);
    if (strcmp(pName, "vkTransitionImageLayoutEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkTransitionImageLayoutEXT);
    if (strcmp(pName, "vkGetImageSubresourceLayout2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageSubresourceLayout2EXT);
    if (strcmp(pName, "vkReleaseSwapchainImagesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkReleaseSwapchainImagesEXT);
    if (strcmp(pName, "vkGetGeneratedCommandsMemoryRequirementsNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetGeneratedCommandsMemoryRequirementsNV);
    if (strcmp(pName, "vkCmdPreprocessGeneratedCommandsNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPreprocessGeneratedCommandsNV);
    if (strcmp(pName, "vkCmdExecuteGeneratedCommandsNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdExecuteGeneratedCommandsNV);
    if (strcmp(pName, "vkCmdBindPipelineShaderGroupNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindPipelineShaderGroupNV);
    if (strcmp(pName, "vkCreateIndirectCommandsLayoutNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateIndirectCommandsLayoutNV);
    if (strcmp(pName, "vkDestroyIndirectCommandsLayoutNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyIndirectCommandsLayoutNV);
    if (strcmp(pName, "vkCmdSetDepthBias2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthBias2EXT);
    if (strcmp(pName, "vkCreatePrivateDataSlotEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreatePrivateDataSlotEXT);
    if (strcmp(pName, "vkDestroyPrivateDataSlotEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyPrivateDataSlotEXT);
    if (strcmp(pName, "vkSetPrivateDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetPrivateDataEXT);
    if (strcmp(pName, "vkGetPrivateDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPrivateDataEXT);
    if (strcmp(pName, "vkQueueSetPerfHintQCOM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueSetPerfHintQCOM);
#if defined(VK_ENABLE_BETA_EXTENSIONS)
    if (strcmp(pName, "vkCreateCudaModuleNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateCudaModuleNV);
    if (strcmp(pName, "vkGetCudaModuleCacheNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetCudaModuleCacheNV);
    if (strcmp(pName, "vkCreateCudaFunctionNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateCudaFunctionNV);
    if (strcmp(pName, "vkDestroyCudaModuleNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyCudaModuleNV);
    if (strcmp(pName, "vkDestroyCudaFunctionNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyCudaFunctionNV);
    if (strcmp(pName, "vkCmdCudaLaunchKernelNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCudaLaunchKernelNV);
#endif  // VK_ENABLE_BETA_EXTENSIONS
    if (strcmp(pName, "vkCmdDispatchTileQCOM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDispatchTileQCOM);
    if (strcmp(pName, "vkCmdBeginPerTileExecutionQCOM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginPerTileExecutionQCOM);
    if (strcmp(pName, "vkCmdEndPerTileExecutionQCOM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndPerTileExecutionQCOM);
#if defined(VK_USE_PLATFORM_METAL_EXT)
    if (strcmp(pName, "vkExportMetalObjectsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkExportMetalObjectsEXT);
#endif  // VK_USE_PLATFORM_METAL_EXT
    if (strcmp(pName, "vkGetDescriptorSetLayoutSizeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDescriptorSetLayoutSizeEXT);
    if (strcmp(pName, "vkGetDescriptorSetLayoutBindingOffsetEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDescriptorSetLayoutBindingOffsetEXT);
    if (strcmp(pName, "vkGetDescriptorEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDescriptorEXT);
    if (strcmp(pName, "vkCmdBindDescriptorBuffersEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindDescriptorBuffersEXT);
    if (strcmp(pName, "vkCmdSetDescriptorBufferOffsetsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDescriptorBufferOffsetsEXT);
    if (strcmp(pName, "vkCmdBindDescriptorBufferEmbeddedSamplersEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindDescriptorBufferEmbeddedSamplersEXT);
    if (strcmp(pName, "vkGetBufferOpaqueCaptureDescriptorDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetBufferOpaqueCaptureDescriptorDataEXT);
    if (strcmp(pName, "vkGetImageOpaqueCaptureDescriptorDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageOpaqueCaptureDescriptorDataEXT);
    if (strcmp(pName, "vkGetImageViewOpaqueCaptureDescriptorDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetImageViewOpaqueCaptureDescriptorDataEXT);
    if (strcmp(pName, "vkGetSamplerOpaqueCaptureDescriptorDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSamplerOpaqueCaptureDescriptorDataEXT);
    if (strcmp(pName, "vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetAccelerationStructureOpaqueCaptureDescriptorDataEXT);
    if (strcmp(pName, "vkCmdSetFragmentShadingRateEnumNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetFragmentShadingRateEnumNV);
    if (strcmp(pName, "vkGetDeviceFaultInfoEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceFaultInfoEXT);
    if (strcmp(pName, "vkCmdSetVertexInputEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetVertexInputEXT);
#if defined(VK_USE_PLATFORM_FUCHSIA)
    if (strcmp(pName, "vkGetMemoryZirconHandleFUCHSIA") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryZirconHandleFUCHSIA);
    if (strcmp(pName, "vkGetMemoryZirconHandlePropertiesFUCHSIA") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryZirconHandlePropertiesFUCHSIA);
    if (strcmp(pName, "vkImportSemaphoreZirconHandleFUCHSIA") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkImportSemaphoreZirconHandleFUCHSIA);
    if (strcmp(pName, "vkGetSemaphoreZirconHandleFUCHSIA") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetSemaphoreZirconHandleFUCHSIA);
    if (strcmp(pName, "vkCreateBufferCollectionFUCHSIA") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateBufferCollectionFUCHSIA);
    if (strcmp(pName, "vkSetBufferCollectionImageConstraintsFUCHSIA") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetBufferCollectionImageConstraintsFUCHSIA);
    if (strcmp(pName, "vkSetBufferCollectionBufferConstraintsFUCHSIA") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetBufferCollectionBufferConstraintsFUCHSIA);
    if (strcmp(pName, "vkDestroyBufferCollectionFUCHSIA") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyBufferCollectionFUCHSIA);
    if (strcmp(pName, "vkGetBufferCollectionPropertiesFUCHSIA") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetBufferCollectionPropertiesFUCHSIA);
#endif  // VK_USE_PLATFORM_FUCHSIA
    if (strcmp(pName, "vkGetDeviceSubpassShadingMaxWorkgroupSizeHUAWEI") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceSubpassShadingMaxWorkgroupSizeHUAWEI);
    if (strcmp(pName, "vkCmdSubpassShadingHUAWEI") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSubpassShadingHUAWEI);
    if (strcmp(pName, "vkCmdBindInvocationMaskHUAWEI") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindInvocationMaskHUAWEI);
    if (strcmp(pName, "vkGetMemoryRemoteAddressNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryRemoteAddressNV);
    if (strcmp(pName, "vkGetPipelinePropertiesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPipelinePropertiesEXT);
    if (strcmp(pName, "vkCmdSetPatchControlPointsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetPatchControlPointsEXT);
    if (strcmp(pName, "vkCmdSetRasterizerDiscardEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetRasterizerDiscardEnableEXT);
    if (strcmp(pName, "vkCmdSetDepthBiasEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthBiasEnableEXT);
    if (strcmp(pName, "vkCmdSetLogicOpEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetLogicOpEXT);
    if (strcmp(pName, "vkCmdSetPrimitiveRestartEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetPrimitiveRestartEnableEXT);
    if (strcmp(pName, "vkCmdSetColorWriteEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetColorWriteEnableEXT);
    if (strcmp(pName, "vkCmdDrawMultiEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawMultiEXT);
    if (strcmp(pName, "vkCmdDrawMultiIndexedEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawMultiIndexedEXT);
    if (strcmp(pName, "vkCreateMicromapEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateMicromapEXT);
    if (strcmp(pName, "vkDestroyMicromapEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyMicromapEXT);
    if (strcmp(pName, "vkCmdBuildMicromapsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBuildMicromapsEXT);
    if (strcmp(pName, "vkBuildMicromapsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBuildMicromapsEXT);
    if (strcmp(pName, "vkCopyMicromapEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyMicromapEXT);
    if (strcmp(pName, "vkCopyMicromapToMemoryEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyMicromapToMemoryEXT);
    if (strcmp(pName, "vkCopyMemoryToMicromapEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyMemoryToMicromapEXT);
    if (strcmp(pName, "vkWriteMicromapsPropertiesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkWriteMicromapsPropertiesEXT);
    if (strcmp(pName, "vkCmdCopyMicromapEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyMicromapEXT);
    if (strcmp(pName, "vkCmdCopyMicromapToMemoryEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyMicromapToMemoryEXT);
    if (strcmp(pName, "vkCmdCopyMemoryToMicromapEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyMemoryToMicromapEXT);
    if (strcmp(pName, "vkCmdWriteMicromapsPropertiesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWriteMicromapsPropertiesEXT);
    if (strcmp(pName, "vkGetDeviceMicromapCompatibilityEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceMicromapCompatibilityEXT);
    if (strcmp(pName, "vkGetMicromapBuildSizesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMicromapBuildSizesEXT);
    if (strcmp(pName, "vkCmdDrawClusterHUAWEI") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawClusterHUAWEI);
    if (strcmp(pName, "vkCmdDrawClusterIndirectHUAWEI") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawClusterIndirectHUAWEI);
    if (strcmp(pName, "vkSetDeviceMemoryPriorityEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetDeviceMemoryPriorityEXT);
    if (strcmp(pName, "vkCmdSetDispatchParametersARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDispatchParametersARM);
    if (strcmp(pName, "vkGetDescriptorSetLayoutHostMappingInfoVALVE") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDescriptorSetLayoutHostMappingInfoVALVE);
    if (strcmp(pName, "vkGetDescriptorSetHostMappingVALVE") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDescriptorSetHostMappingVALVE);
    if (strcmp(pName, "vkCmdCopyMemoryIndirectNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyMemoryIndirectNV);
    if (strcmp(pName, "vkCmdCopyMemoryToImageIndirectNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyMemoryToImageIndirectNV);
    if (strcmp(pName, "vkCmdDecompressMemoryNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDecompressMemoryNV);
    if (strcmp(pName, "vkCmdDecompressMemoryIndirectCountNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDecompressMemoryIndirectCountNV);
    if (strcmp(pName, "vkGetPipelineIndirectMemoryRequirementsNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPipelineIndirectMemoryRequirementsNV);
    if (strcmp(pName, "vkCmdUpdatePipelineIndirectBufferNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdUpdatePipelineIndirectBufferNV);
    if (strcmp(pName, "vkGetPipelineIndirectDeviceAddressNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPipelineIndirectDeviceAddressNV);
#if defined(VK_USE_PLATFORM_OHOS)
    if (strcmp(pName, "vkGetNativeBufferPropertiesOHOS") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetNativeBufferPropertiesOHOS);
    if (strcmp(pName, "vkGetMemoryNativeBufferOHOS") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryNativeBufferOHOS);
#endif  // VK_USE_PLATFORM_OHOS
    if (strcmp(pName, "vkCmdSetDepthClampEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthClampEnableEXT);
    if (strcmp(pName, "vkCmdSetPolygonModeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetPolygonModeEXT);
    if (strcmp(pName, "vkCmdSetRasterizationSamplesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetRasterizationSamplesEXT);
    if (strcmp(pName, "vkCmdSetSampleMaskEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetSampleMaskEXT);
    if (strcmp(pName, "vkCmdSetAlphaToCoverageEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetAlphaToCoverageEnableEXT);
    if (strcmp(pName, "vkCmdSetAlphaToOneEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetAlphaToOneEnableEXT);
    if (strcmp(pName, "vkCmdSetLogicOpEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetLogicOpEnableEXT);
    if (strcmp(pName, "vkCmdSetColorBlendEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetColorBlendEnableEXT);
    if (strcmp(pName, "vkCmdSetColorBlendEquationEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetColorBlendEquationEXT);
    if (strcmp(pName, "vkCmdSetColorWriteMaskEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetColorWriteMaskEXT);
    if (strcmp(pName, "vkCmdSetTessellationDomainOriginEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetTessellationDomainOriginEXT);
    if (strcmp(pName, "vkCmdSetRasterizationStreamEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetRasterizationStreamEXT);
    if (strcmp(pName, "vkCmdSetConservativeRasterizationModeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetConservativeRasterizationModeEXT);
    if (strcmp(pName, "vkCmdSetExtraPrimitiveOverestimationSizeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetExtraPrimitiveOverestimationSizeEXT);
    if (strcmp(pName, "vkCmdSetDepthClipEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthClipEnableEXT);
    if (strcmp(pName, "vkCmdSetSampleLocationsEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetSampleLocationsEnableEXT);
    if (strcmp(pName, "vkCmdSetColorBlendAdvancedEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetColorBlendAdvancedEXT);
    if (strcmp(pName, "vkCmdSetProvokingVertexModeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetProvokingVertexModeEXT);
    if (strcmp(pName, "vkCmdSetLineRasterizationModeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetLineRasterizationModeEXT);
    if (strcmp(pName, "vkCmdSetLineStippleEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetLineStippleEnableEXT);
    if (strcmp(pName, "vkCmdSetDepthClipNegativeOneToOneEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthClipNegativeOneToOneEXT);
    if (strcmp(pName, "vkCmdSetViewportWScalingEnableNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetViewportWScalingEnableNV);
    if (strcmp(pName, "vkCmdSetViewportSwizzleNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetViewportSwizzleNV);
    if (strcmp(pName, "vkCmdSetCoverageToColorEnableNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetCoverageToColorEnableNV);
    if (strcmp(pName, "vkCmdSetCoverageToColorLocationNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetCoverageToColorLocationNV);
    if (strcmp(pName, "vkCmdSetCoverageModulationModeNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetCoverageModulationModeNV);
    if (strcmp(pName, "vkCmdSetCoverageModulationTableEnableNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetCoverageModulationTableEnableNV);
    if (strcmp(pName, "vkCmdSetCoverageModulationTableNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetCoverageModulationTableNV);
    if (strcmp(pName, "vkCmdSetShadingRateImageEnableNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetShadingRateImageEnableNV);
    if (strcmp(pName, "vkCmdSetRepresentativeFragmentTestEnableNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetRepresentativeFragmentTestEnableNV);
    if (strcmp(pName, "vkCmdSetCoverageReductionModeNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetCoverageReductionModeNV);
    if (strcmp(pName, "vkCreateTensorARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateTensorARM);
    if (strcmp(pName, "vkDestroyTensorARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyTensorARM);
    if (strcmp(pName, "vkCreateTensorViewARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateTensorViewARM);
    if (strcmp(pName, "vkDestroyTensorViewARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyTensorViewARM);
    if (strcmp(pName, "vkGetTensorMemoryRequirementsARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetTensorMemoryRequirementsARM);
    if (strcmp(pName, "vkBindTensorMemoryARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindTensorMemoryARM);
    if (strcmp(pName, "vkGetDeviceTensorMemoryRequirementsARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceTensorMemoryRequirementsARM);
    if (strcmp(pName, "vkCmdCopyTensorARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyTensorARM);
    if (strcmp(pName, "vkGetTensorOpaqueCaptureDescriptorDataARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetTensorOpaqueCaptureDescriptorDataARM);
    if (strcmp(pName, "vkGetTensorViewOpaqueCaptureDescriptorDataARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetTensorViewOpaqueCaptureDescriptorDataARM);
    if (strcmp(pName, "vkGetShaderModuleIdentifierEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetShaderModuleIdentifierEXT);
    if (strcmp(pName, "vkGetShaderModuleCreateInfoIdentifierEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetShaderModuleCreateInfoIdentifierEXT);
    if (strcmp(pName, "vkCreateOpticalFlowSessionNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateOpticalFlowSessionNV);
    if (strcmp(pName, "vkDestroyOpticalFlowSessionNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyOpticalFlowSessionNV);
    if (strcmp(pName, "vkBindOpticalFlowSessionImageNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindOpticalFlowSessionImageNV);
    if (strcmp(pName, "vkCmdOpticalFlowExecuteNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdOpticalFlowExecuteNV);
    if (strcmp(pName, "vkAntiLagUpdateAMD") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkAntiLagUpdateAMD);
    if (strcmp(pName, "vkCreateShadersEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateShadersEXT);
    if (strcmp(pName, "vkDestroyShaderEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyShaderEXT);
    if (strcmp(pName, "vkGetShaderBinaryDataEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetShaderBinaryDataEXT);
    if (strcmp(pName, "vkCmdBindShadersEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindShadersEXT);
    if (strcmp(pName, "vkCmdSetDepthClampRangeEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetDepthClampRangeEXT);
    if (strcmp(pName, "vkGetFramebufferTilePropertiesQCOM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetFramebufferTilePropertiesQCOM);
    if (strcmp(pName, "vkGetDynamicRenderingTilePropertiesQCOM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDynamicRenderingTilePropertiesQCOM);
    if (strcmp(pName, "vkConvertCooperativeVectorMatrixNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkConvertCooperativeVectorMatrixNV);
    if (strcmp(pName, "vkCmdConvertCooperativeVectorMatrixNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdConvertCooperativeVectorMatrixNV);
    if (strcmp(pName, "vkSetLatencySleepModeNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetLatencySleepModeNV);
    if (strcmp(pName, "vkLatencySleepNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkLatencySleepNV);
    if (strcmp(pName, "vkSetLatencyMarkerNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkSetLatencyMarkerNV);
    if (strcmp(pName, "vkGetLatencyTimingsNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetLatencyTimingsNV);
    if (strcmp(pName, "vkQueueNotifyOutOfBandNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkQueueNotifyOutOfBandNV);
    if (strcmp(pName, "vkCreateDataGraphPipelinesARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDataGraphPipelinesARM);
    if (strcmp(pName, "vkCreateDataGraphPipelineSessionARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateDataGraphPipelineSessionARM);
    if (strcmp(pName, "vkGetDataGraphPipelineSessionBindPointRequirementsARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDataGraphPipelineSessionBindPointRequirementsARM);
    if (strcmp(pName, "vkGetDataGraphPipelineSessionMemoryRequirementsARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDataGraphPipelineSessionMemoryRequirementsARM);
    if (strcmp(pName, "vkBindDataGraphPipelineSessionMemoryARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBindDataGraphPipelineSessionMemoryARM);
    if (strcmp(pName, "vkDestroyDataGraphPipelineSessionARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyDataGraphPipelineSessionARM);
    if (strcmp(pName, "vkCmdDispatchDataGraphARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDispatchDataGraphARM);
    if (strcmp(pName, "vkGetDataGraphPipelineAvailablePropertiesARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDataGraphPipelineAvailablePropertiesARM);
    if (strcmp(pName, "vkGetDataGraphPipelinePropertiesARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDataGraphPipelinePropertiesARM);
    if (strcmp(pName, "vkCmdSetAttachmentFeedbackLoopEnableEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetAttachmentFeedbackLoopEnableEXT);
#if defined(VK_USE_PLATFORM_SCREEN_QNX)
    if (strcmp(pName, "vkGetScreenBufferPropertiesQNX") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetScreenBufferPropertiesQNX);
#endif  // VK_USE_PLATFORM_SCREEN_QNX
    if (strcmp(pName, "vkCmdBindTileMemoryQCOM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBindTileMemoryQCOM);
    if (strcmp(pName, "vkCmdDecompressMemoryEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDecompressMemoryEXT);
    if (strcmp(pName, "vkCmdDecompressMemoryIndirectCountEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDecompressMemoryIndirectCountEXT);
    if (strcmp(pName, "vkCreateExternalComputeQueueNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateExternalComputeQueueNV);
    if (strcmp(pName, "vkDestroyExternalComputeQueueNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyExternalComputeQueueNV);
    if (strcmp(pName, "vkGetExternalComputeQueueDataNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetExternalComputeQueueDataNV);
    if (strcmp(pName, "vkGetClusterAccelerationStructureBuildSizesNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetClusterAccelerationStructureBuildSizesNV);
    if (strcmp(pName, "vkCmdBuildClusterAccelerationStructureIndirectNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBuildClusterAccelerationStructureIndirectNV);
    if (strcmp(pName, "vkGetPartitionedAccelerationStructuresBuildSizesNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetPartitionedAccelerationStructuresBuildSizesNV);
    if (strcmp(pName, "vkCmdBuildPartitionedAccelerationStructuresNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBuildPartitionedAccelerationStructuresNV);
    if (strcmp(pName, "vkGetGeneratedCommandsMemoryRequirementsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetGeneratedCommandsMemoryRequirementsEXT);
    if (strcmp(pName, "vkCmdPreprocessGeneratedCommandsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdPreprocessGeneratedCommandsEXT);
    if (strcmp(pName, "vkCmdExecuteGeneratedCommandsEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdExecuteGeneratedCommandsEXT);
    if (strcmp(pName, "vkCreateIndirectCommandsLayoutEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateIndirectCommandsLayoutEXT);
    if (strcmp(pName, "vkDestroyIndirectCommandsLayoutEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyIndirectCommandsLayoutEXT);
    if (strcmp(pName, "vkCreateIndirectExecutionSetEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateIndirectExecutionSetEXT);
    if (strcmp(pName, "vkDestroyIndirectExecutionSetEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyIndirectExecutionSetEXT);
    if (strcmp(pName, "vkUpdateIndirectExecutionSetPipelineEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUpdateIndirectExecutionSetPipelineEXT);
    if (strcmp(pName, "vkUpdateIndirectExecutionSetShaderEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkUpdateIndirectExecutionSetShaderEXT);
#if defined(VK_USE_PLATFORM_METAL_EXT)
    if (strcmp(pName, "vkGetMemoryMetalHandleEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryMetalHandleEXT);
    if (strcmp(pName, "vkGetMemoryMetalHandlePropertiesEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetMemoryMetalHandlePropertiesEXT);
#endif  // VK_USE_PLATFORM_METAL_EXT
    if (strcmp(pName, "vkCreateShaderInstrumentationARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateShaderInstrumentationARM);
    if (strcmp(pName, "vkDestroyShaderInstrumentationARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyShaderInstrumentationARM);
    if (strcmp(pName, "vkCmdBeginShaderInstrumentationARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginShaderInstrumentationARM);
    if (strcmp(pName, "vkCmdEndShaderInstrumentationARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndShaderInstrumentationARM);
    if (strcmp(pName, "vkGetShaderInstrumentationValuesARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetShaderInstrumentationValuesARM);
    if (strcmp(pName, "vkClearShaderInstrumentationMetricsARM") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkClearShaderInstrumentationMetricsARM);
    if (strcmp(pName, "vkCmdEndRendering2EXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdEndRendering2EXT);
    if (strcmp(pName, "vkCmdBeginCustomResolveEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBeginCustomResolveEXT);
    if (strcmp(pName, "vkCmdSetComputeOccupancyPriorityNV") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetComputeOccupancyPriorityNV);
    if (strcmp(pName, "vkCmdSetPrimitiveRestartIndexEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetPrimitiveRestartIndexEXT);
    if (strcmp(pName, "vkCreateAccelerationStructureKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateAccelerationStructureKHR);
    if (strcmp(pName, "vkDestroyAccelerationStructureKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkDestroyAccelerationStructureKHR);
    if (strcmp(pName, "vkCmdBuildAccelerationStructuresKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBuildAccelerationStructuresKHR);
    if (strcmp(pName, "vkCmdBuildAccelerationStructuresIndirectKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdBuildAccelerationStructuresIndirectKHR);
    if (strcmp(pName, "vkBuildAccelerationStructuresKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkBuildAccelerationStructuresKHR);
    if (strcmp(pName, "vkCopyAccelerationStructureKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyAccelerationStructureKHR);
    if (strcmp(pName, "vkCopyAccelerationStructureToMemoryKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyAccelerationStructureToMemoryKHR);
    if (strcmp(pName, "vkCopyMemoryToAccelerationStructureKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCopyMemoryToAccelerationStructureKHR);
    if (strcmp(pName, "vkWriteAccelerationStructuresPropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkWriteAccelerationStructuresPropertiesKHR);
    if (strcmp(pName, "vkCmdCopyAccelerationStructureKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyAccelerationStructureKHR);
    if (strcmp(pName, "vkCmdCopyAccelerationStructureToMemoryKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyAccelerationStructureToMemoryKHR);
    if (strcmp(pName, "vkCmdCopyMemoryToAccelerationStructureKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdCopyMemoryToAccelerationStructureKHR);
    if (strcmp(pName, "vkGetAccelerationStructureDeviceAddressKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetAccelerationStructureDeviceAddressKHR);
    if (strcmp(pName, "vkCmdWriteAccelerationStructuresPropertiesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdWriteAccelerationStructuresPropertiesKHR);
    if (strcmp(pName, "vkGetDeviceAccelerationStructureCompatibilityKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetDeviceAccelerationStructureCompatibilityKHR);
    if (strcmp(pName, "vkGetAccelerationStructureBuildSizesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetAccelerationStructureBuildSizesKHR);
    if (strcmp(pName, "vkCmdTraceRaysKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdTraceRaysKHR);
    if (strcmp(pName, "vkCreateRayTracingPipelinesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCreateRayTracingPipelinesKHR);
    if (strcmp(pName, "vkGetRayTracingCaptureReplayShaderGroupHandlesKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetRayTracingCaptureReplayShaderGroupHandlesKHR);
    if (strcmp(pName, "vkCmdTraceRaysIndirectKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdTraceRaysIndirectKHR);
    if (strcmp(pName, "vkGetRayTracingShaderGroupStackSizeKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkGetRayTracingShaderGroupStackSizeKHR);
    if (strcmp(pName, "vkCmdSetRayTracingPipelineStackSizeKHR") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdSetRayTracingPipelineStackSizeKHR);
    if (strcmp(pName, "vkCmdDrawMeshTasksEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawMeshTasksEXT);
    if (strcmp(pName, "vkCmdDrawMeshTasksIndirectEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawMeshTasksIndirectEXT);
    if (strcmp(pName, "vkCmdDrawMeshTasksIndirectCountEXT") == 0)
        return reinterpret_cast<PFN_vkVoidFunction>(vkCmdDrawMeshTasksIndirectCountEXT);

    return nullptr;
}

}  // namespace cputiming
