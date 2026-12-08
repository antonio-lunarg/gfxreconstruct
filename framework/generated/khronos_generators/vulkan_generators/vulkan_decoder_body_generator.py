#!/usr/bin/python3 -i
#
# Copyright (c) 2018-2020 Valve Corporation
# Copyright (c) 2018-2020 LunarG, Inc.
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to
# deal in the Software without restriction, including without limitation the
# rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
# sell copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
# FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
# IN THE SOFTWARE.

import sys
from khronos_base_generator import ValueInfo
from vulkan_base_generator import VulkanBaseGenerator, VulkanBaseGeneratorOptions, write
from khronos_decoder_body_generator import KhronosDecoderBodyGenerator

class VulkanDecoderBodyGeneratorOptions(VulkanBaseGeneratorOptions):
    """Options for generating a C++ class for Vulkan API parameter decoding."""

    def __init__(
        self,
        blacklists=None,  # Path to JSON file listing apicalls and structs to ignore.
        platform_types=None,  # Path to JSON file listing platform (WIN32, X11, etc.) defined types.
        filename=None,
        directory='.',
        prefix_text='',
        protect_file=False,
        protect_feature=True,
        extra_headers=[]
    ):
        VulkanBaseGeneratorOptions.__init__(
            self,
            blacklists,
            platform_types,
            filename,
            directory,
            prefix_text,
            protect_file,
            protect_feature,
            extra_headers=extra_headers
        )

        self.begin_end_file_data.specific_headers.extend((
            'decode/handle_pointer_decoder.h',
            'decode/pointer_decoder.h',
            'decode/string_array_decoder.h',
            'decode/string_decoder.h',
            'decode/struct_pointer_decoder.h',
            'decode/value_decoder.h',
            'decode/vulkan_decoder_args.h',
            'decode/vulkan_pnext_node.h',
            'generated/generated_vulkan_decoder.h',
            'generated/generated_vulkan_struct_decoders_forward.h',
            'generated/generated_vulkan_decoder_args.h',
            'util/defines.h',
        ))
        self.begin_end_file_data.system_headers.extend(('cstddef', 'span'))
        self.begin_end_file_data.namespaces.extend(('gfxrecon', 'decode'))


class VulkanDecoderBodyGenerator(VulkanBaseGenerator, KhronosDecoderBodyGenerator):
    """VulkanDecoderBodyGenerator - subclass of VulkanBaseGenerator.
    Generates C++ member functions for the VulkanDecoder class responsible for decoding
    Vulkan API call parameter data.
    Generate a C++ class for Vulkan API parameter decoding.
    """

    def __init__(
        self, err_file=sys.stderr, warn_file=sys.stderr, diag_file=sys.stdout
    ):
        KhronosDecoderBodyGenerator.__init__(self)

        VulkanBaseGenerator.__init__(
            self,
            err_file=err_file,
            warn_file=warn_file,
            diag_file=diag_file
        )

    def endFile(self):
        """Method override."""
        self.newline()
        self.generate_commands()

        self.newline()
        # Generate the VulkanDecoder::DecodeFunctionCall method for all of the commands processed by the generator.
        self.generate_decode_cases()
        self.newline()

        # Finish processing in superclass
        VulkanBaseGenerator.endFile(self)


    def generate_commands(self):
        """Method override.

        Each command gets a free DecodeArgs that only fills the args, so a stage can decode bytes without a decoder.
        The member keeps the dispatch to the consumers.
        """
        first = True
        for cmd in self.get_all_filtered_cmd_names():
            if self.is_manually_generated_cmd_name(cmd):
                continue

            info = self.all_cmd_params[cmd]
            return_type = info[0]
            values = info[2]
            args_struct_name = VulkanBaseGenerator.make_args_struct_name(cmd, namespace='args::')

            cmddef = '' if first else '\n'
            # The wrappers decode from a pointer and a size, so the span is split once at the top.
            cmddef += f'size_t args::DecodeArgs(std::span<const uint8_t> bytes, {args_struct_name}& args)\n'
            cmddef += '{\n'
            cmddef += '    const uint8_t* parameter_buffer = bytes.data();\n'
            cmddef += '    const size_t buffer_size = bytes.size();\n'
            cmddef += '    size_t bytes_read = 0;\n'
            cmddef += self.make_decode_args_body(return_type, cmd, values)
            cmddef += '\n'
            cmddef += '    return bytes_read;\n'
            cmddef += '}\n'
            cmddef += '\n'
            cmddef += f'size_t VulkanDecoder::Decode_{cmd}(const ApiCallInfo& call_info, const uint8_t* parameter_buffer, size_t buffer_size)\n'
            cmddef += '{\n'
            cmddef += f'    {args_struct_name} args;\n'
            cmddef += '    const size_t bytes_read = args::DecodeArgs(std::span<const uint8_t>(parameter_buffer, buffer_size), args);\n'
            cmddef += '\n'
            cmddef += '    for (auto consumer : GetConsumers())\n'
            cmddef += '    {\n'
            cmddef += f'        consumer->Process_{cmd}(call_info, args);\n'
            cmddef += '    }\n'
            cmddef += '\n'
            cmddef += '    return bytes_read;\n'
            cmddef += '}'

            write(cmddef, file=self.outFile)
            first = False

    def make_decode_args_body(self, return_type, name, values):
        """Generate the decode calls that fill the args of one command."""
        preamble = ''
        main_body = '\n'
        epilogue = ''

        prefix = self.get_param_prefix()
        for value in values:
            preamble, main_body, epilogue = KhronosDecoderBodyGenerator.make_decode_invocation(
                self, value, preamble, main_body, epilogue, target_prefix=prefix
            )
        if return_type and return_type != 'void':
            preamble, main_body, epilogue = KhronosDecoderBodyGenerator.make_decode_invocation(
                self, ValueInfo('args.result', return_type, return_type, prefix=prefix), preamble, main_body, epilogue
            )

        # An epilogue frees memory when DecodeArgs returns, but the consumers read the args after that.
        assert not preamble and not epilogue, f'{name} needs code around its decode calls'

        # The args own the memory of their wrappers, so the decoded call lives as long as the args.
        main_body = self.declare_arena(main_body, 0, 'args.arena')

        return main_body
