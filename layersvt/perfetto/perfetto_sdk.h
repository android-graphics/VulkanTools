#ifndef LAYERSVT_PERFETTO_SDK_H
#define LAYERSVT_PERFETTO_SDK_H

// Includes the amalgamated Perfetto SDK. Include this header instead of perfetto.h.
//
// On Windows, <windows.h> (through <winerror.h>) defines SEVERITY_ERROR as a macro, which collides
// with the StackSample.ErrorDescriptor.Severity enum value of the same name in perfetto.h. The
// macro is hidden while perfetto.h is parsed and restored afterwards, so that this header can be
// included after <windows.h> (e.g. after <vulkan/vulkan.h> with VK_USE_PLATFORM_WIN32_KHR).
#pragma push_macro("SEVERITY_ERROR")
#undef SEVERITY_ERROR
#include "perfetto.h"
#pragma pop_macro("SEVERITY_ERROR")

#endif  // LAYERSVT_PERFETTO_SDK_H
