#!/usr/bin/python3 -i
#
# Copyright (c) 2015-2026 Valve Corporation
# Copyright (c) 2015-2026 LunarG, Inc.
# Copyright (c) 2015-2016, 2019, 2021 Google Inc.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

from base_generator import BaseGenerator
from vulkan_object import Command

# These commands are handled by LayerBase virtual overrides (or resolved by the loader)
MANUALLY_IMPLEMENTED_COMMANDS = [
    'vkCreateInstance',
    'vkDestroyInstance',
    'vkCreateDevice',
    'vkDestroyDevice',
    'vkEnumerateInstanceExtensionProperties',
    'vkEnumerateInstanceLayerProperties',
    'vkEnumerateInstanceVersion',
    'vkEnumerateDeviceLayerProperties',
    'vkEnumerateDeviceExtensionProperties',
    'vkGetInstanceProcAddr',
    'vkGetDeviceProcAddr',
    'vkGetPhysicalDeviceToolPropertiesEXT',
    'vkGetPhysicalDeviceToolProperties',
]

class PlatformGuardHelper():
    """Used to elide platform guards together, so redundant #endif then #ifdefs are removed
    Note - be sure to call add_guard(None) when done to add a trailing #endif if needed
    """
    def __init__(self):
        self.current_guard = None

    def add_guard(self, generator, guard):
        if self.current_guard != guard and self.current_guard is not None:
            generator.write(f'#endif  // {self.current_guard}')
        if self.current_guard != guard and guard is not None:
            generator.write(f'#if defined({guard})')
        self.current_guard = guard

# Returns the command's parameters declaration. ex) uint32_t foo, float bar, char* baz
def command_param_declaration_text(command : Command):
    return ', '.join(str.strip(p.cDeclaration) for p in command.params)

# Comma separate the names of the parameters. ex) foo, bar, baz
def command_param_usage_text(command : Command):
    return ', '.join(p.name for p in command.params)

# Returns the category for the command based on its first parameter type
def get_command_category(command: Command):
    if not command.params:
        return 'CPUTimingCategory::Other'
    
    first_param_type = command.params[0].type
    if first_param_type == 'VkDevice':
        return 'CPUTimingCategory::VkDevice'
    elif first_param_type == 'VkPhysicalDevice':
        return 'CPUTimingCategory::VkPhysicalDevice'
    elif first_param_type == 'VkInstance':
        return 'CPUTimingCategory::VkInstance'
    elif first_param_type == 'VkQueue':
        return 'CPUTimingCategory::VkQueue'
    elif first_param_type == 'VkCommandBuffer':
        if command.name.startswith('vkCmd') and not ('Begin' in command.name or 'End' in command.name):
            return 'CPUTimingCategory::VkCmd'
        return 'CPUTimingCategory::VkCommandBuffer'
    else:
        return 'CPUTimingCategory::Other'


class CpuTimingGenerator(BaseGenerator):
    def __init__(self):
        BaseGenerator.__init__(self)

    def generate(self):
        self.generate_copyright()
        if self.filename == 'cputiming_dispatch.h':
            self.generate_dispatch_codegen()


    def generate_copyright(self):
        self.write('''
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
''')

    def generate_dispatch_codegen(self):

        self.write('''#pragma once

// This file defines the CPUTiming dispatch implementations and must be included from
// exactly one translation unit (cputiming.cpp).
''')
        self.write('#include "common/dispatch_downstream.h"\n')
        self.write('#include "timer.h"\n')
        self.write('#include <cstring>\n')

        self.write('''
            // The intercepts are named after the Vulkan commands. They live in an anonymous namespace
            // inside namespace cputiming so they have internal linkage and do not collide with the
            // Vulkan loader exports when linked into the same binary (e.g. tests).
            namespace cputiming {
            namespace {

            // Autogen instance functions
            ''')

        protect = PlatformGuardHelper()
        for command in [x for x in self.vk.commands.values() if x.instance]:
            if command.name in MANUALLY_IMPLEMENTED_COMMANDS:
                continue
            protect.add_guard(self, command.protect)
            self.write(f'VKAPI_ATTR {command.returnType} VKAPI_CALL {command.name}({command_param_declaration_text(command)})')
            self.write('{')
            self.write(f'Timer timer({get_command_category(command)}, "{command.name}");')

            return_str = 'return ' if command.returnType != 'void' else ''
            self.write(f'{return_str}layersvt::DispatchDownstream<&VkuInstanceDispatchTable::{command.name[2:]}>({command_param_usage_text(command)});')
            self.write('}')
        protect.add_guard(self, None)

        self.write('\n// Autogen device functions\n')

        for command in [x for x in self.vk.commands.values() if x.device and x.name not in MANUALLY_IMPLEMENTED_COMMANDS]:
            if command.name in MANUALLY_IMPLEMENTED_COMMANDS: # Double check, although list comprehension filters most
                continue

            protect.add_guard(self, command.protect)

            self.write(f'VKAPI_ATTR {command.returnType} VKAPI_CALL {command.name}({command_param_declaration_text(command)})')
            self.write('{')

            self.write(f'Timer timer({get_command_category(command)}, "{command.name}");')

            return_str = 'return ' if command.returnType != 'void' else ''
            self.write(f'{return_str}layersvt::DispatchDownstream<&VkuDeviceDispatchTable::{command.name[2:]}>({command_param_usage_text(command)});')
            self.write('}')
        protect.add_guard(self, None)

        self.write('\n}  // namespace\n')

        # LayerBase::GetInstanceProcAddr centrally gates non-global hooks on downstream support.
        self.write('\nVKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL cputiming_known_instance_functions(const char* pName)')
        self.write('{\n')
        for command in [x for x in self.vk.commands.values() if x.instance and x.name not in MANUALLY_IMPLEMENTED_COMMANDS]:
            protect.add_guard(self, command.protect)
            self.write(f'if(strcmp(pName, "{command.name}") == 0)')
            self.write(f'return reinterpret_cast<PFN_vkVoidFunction>({command.name});')
        protect.add_guard(self, None)
        self.write('\n    return nullptr;')
        self.write('}\n')

        # LayerBase::GetInstanceProcAddr and LayerBase::GetDeviceProcAddr centrally gate device
        # hooks on downstream support.
        self.write('VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL cputiming_known_device_functions(const char* pName)')
        self.write('{\n')
        for command in [x for x in self.vk.commands.values() if x.device and x.name not in MANUALLY_IMPLEMENTED_COMMANDS]:
            protect.add_guard(self, command.protect)
            self.write(f'if(strcmp(pName, "{command.name}") == 0)')
            self.write(f'return reinterpret_cast<PFN_vkVoidFunction>({command.name});')
        protect.add_guard(self, None)

        self.write('\n    return nullptr;')
        self.write('}')
        self.write('\n}  // namespace cputiming')
