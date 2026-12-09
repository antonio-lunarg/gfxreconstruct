/*
** Copyright (c) 2026 LunarG, Inc.
**
** Permission is hereby granted, free of charge, to any person obtaining a
** copy of this software and associated documentation files (the "Software"),
** to deal in the Software without restriction, including without limitation
** the rights to use, copy, modify, merge, publish, distribute, sublicense,
** and/or sell copies of the Software, and to permit persons to whom the
** Software is furnished to do so, subject to the following conditions:
**
** The above copyright notice and this permission notice shall be included in
** all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
** IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
** FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
** AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
** LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
** FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
** DEALINGS IN THE SOFTWARE.
*/

#include <catch2/catch.hpp>

#include "decode/api_decoder.h"
#include "decode/decode_allocator.h"
#include "decode/vulkan_decoder_args.h"
#include "encode/parameter_buffer.h"
#include "encode/parameter_encoder.h"
#include "encode/struct_pointer_encoder.h"
#include "format/api_call_id.h"
#include "generated/generated_vulkan_consumer.h"
#include "generated/generated_vulkan_consumer_stage.h"
#include "generated/generated_vulkan_decoder.h"
#include "generated/generated_vulkan_decoder_args.h"
#include "generated/generated_vulkan_struct_encoders.h"

#include "vulkan/vulkan.h"

#include <map>
#include <memory>
#include <span>
#include <vector>

namespace
{

// Encodes vkCmdBeginRendering on command buffer 42, with a 64 x 32 render area and one color attachment.
void EncodeBeginRendering(gfxrecon::encode::ParameterBuffer* buffer)
{
    VkRenderingAttachmentInfo color_attachment{ VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    color_attachment.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    color_attachment.loadOp      = VK_ATTACHMENT_LOAD_OP_CLEAR;
    color_attachment.storeOp     = VK_ATTACHMENT_STORE_OP_STORE;

    VkRenderingInfo rendering_info{ VK_STRUCTURE_TYPE_RENDERING_INFO };
    rendering_info.renderArea           = { { 0, 0 }, { 64, 32 } };
    rendering_info.layerCount           = 1;
    rendering_info.colorAttachmentCount = 1;
    rendering_info.pColorAttachments    = &color_attachment;

    gfxrecon::encode::ParameterEncoder encoder(buffer);
    encoder.EncodeHandleIdValue(42);
    gfxrecon::encode::EncodeStructPtr(&encoder, &rendering_info);
}

// Encodes the data of a descriptor update template with one buffer descriptor: buffer 7, offset 16 and range 256.
void EncodeTemplateData(gfxrecon::encode::ParameterEncoder* encoder)
{
    // The decoder reads the data only behind a pointer that is not null, so any address will do.
    const int pointee = 0;
    encoder->EncodeStructPtrPreamble(&pointee);

    // The counts of the image, buffer and texel buffer view descriptors come before the descriptors.
    encoder->EncodeSizeTValue(0);
    encoder->EncodeSizeTValue(1);
    encoder->EncodeSizeTValue(0);

    encoder->EncodeHandleIdValue(7);
    encoder->EncodeUInt64Value(16);
    encoder->EncodeUInt64Value(256);
}

// Copies what the decoder handed it, so the test can check the values after the call.
class RenderingRecorder : public gfxrecon::decode::VulkanConsumer
{
  public:
    void Process_vkCmdBeginRendering(const gfxrecon::decode::ApiCallInfo&       call_info,
                                     gfxrecon::decode::args::CmdBeginRendering& args) override
    {
        command_buffer   = args.commandBuffer;
        rendering_info   = *args.pRenderingInfo.GetPointer();
        color_attachment = rendering_info.pColorAttachments[0];
    }

    gfxrecon::format::HandleId command_buffer{ gfxrecon::format::kNullHandleId };
    VkRenderingInfo            rendering_info{};
    VkRenderingAttachmentInfo  color_attachment{};
};

// Keeps the args of the call, like a stage that replays the call later.
class RenderingKeeper : public gfxrecon::decode::VulkanConsumer
{
  public:
    void Process_vkCmdBeginRendering(const gfxrecon::decode::ApiCallInfo&       call_info,
                                     gfxrecon::decode::args::CmdBeginRendering& args) override
    {
        kept_args = std::make_unique<gfxrecon::decode::args::CmdBeginRendering>(std::move(args));
    }

    std::unique_ptr<gfxrecon::decode::args::CmdBeginRendering> kept_args;
};

// Encodes vkCreateRayTracingPipelinesKHR with count create infos. Each has maxPipelineRayRecursionDepth set to depth,
// so the test can tell the calls apart.
void EncodeCreateRayTracingPipelines(gfxrecon::encode::ParameterBuffer* buffer,
                                     gfxrecon::format::HandleId         operation,
                                     uint32_t                           count,
                                     uint32_t                           depth)
{
    VkRayTracingPipelineCreateInfoKHR create_info{ VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_CREATE_INFO_KHR };
    create_info.maxPipelineRayRecursionDepth = depth;

    std::vector<VkRayTracingPipelineCreateInfoKHR> create_infos(count, create_info);
    std::vector<gfxrecon::format::HandleId>        pipelines(count, gfxrecon::format::kNullHandleId);

    gfxrecon::encode::ParameterEncoder encoder(buffer);
    encoder.EncodeHandleIdValue(1);
    encoder.EncodeHandleIdValue(operation);
    encoder.EncodeHandleIdValue(gfxrecon::format::kNullHandleId);
    encoder.EncodeUInt32Value(count);
    gfxrecon::encode::EncodeStructArray(&encoder, create_infos.data(), count);
    gfxrecon::encode::EncodeStructPtr(&encoder, static_cast<const VkAllocationCallbacks*>(nullptr));
    encoder.EncodeHandleIdArray(pipelines.data(), count);
    encoder.EncodeEnumValue(VK_OPERATION_DEFERRED_KHR);
}

void EncodeDeferredOperationJoin(gfxrecon::encode::ParameterBuffer* buffer, gfxrecon::format::HandleId operation)
{
    gfxrecon::encode::ParameterEncoder encoder(buffer);
    encoder.EncodeHandleIdValue(1);
    encoder.EncodeHandleIdValue(operation);
    encoder.EncodeEnumValue(VK_SUCCESS);
}

// Keeps a pointer to the create infos of each creation, like a driver that reads them until the operation joins.
class CreateInfoReader : public gfxrecon::decode::VulkanConsumer
{
  public:
    void Process_vkCreateRayTracingPipelinesKHR(const gfxrecon::decode::ApiCallInfo&                  call_info,
                                                gfxrecon::decode::args::CreateRayTracingPipelinesKHR& args) override
    {
        create_infos[args.deferredOperation] = args.pCreateInfos.GetPointer();
    }

    std::map<gfxrecon::format::HandleId, const VkRayTracingPipelineCreateInfoKHR*> create_infos;
};

// Sends a kept vkCmdBeginRendering again with four layers, like a stage that replays an edited copy of a call.
class LayerEditor : public gfxrecon::decode::VulkanConsumerStage
{
  public:
    void Send(std::span<const uint8_t> bytes)
    {
        gfxrecon::decode::args::CmdBeginRendering args;
        gfxrecon::decode::args::DecodeArgs(bytes, args);

        args.pRenderingInfo.GetPointer()->layerCount = 4;
        Forward(gfxrecon::decode::ApiCallInfo{}, args);
    }
};

} // namespace

TEST_CASE("A Vulkan call decodes with no block open", "[args_arena]")
{
    using namespace gfxrecon;

    encode::ParameterBuffer buffer;
    EncodeBeginRendering(&buffer);

    RenderingRecorder     recorder;
    decode::VulkanDecoder decoder;
    decoder.AddConsumer(&recorder);

    // The args own the memory of their wrappers, so the decoder needs no DecodeAllocator::Begin.
    decode::ApiCallInfo call_info{};
    decoder.DecodeFunctionCall(
        format::ApiCallId::ApiCall_vkCmdBeginRendering, call_info, buffer.GetData(), buffer.GetDataSize());

    REQUIRE(recorder.command_buffer == 42);
    REQUIRE(recorder.rendering_info.renderArea.extent.width == 64);
    REQUIRE(recorder.rendering_info.renderArea.extent.height == 32);
    REQUIRE(recorder.rendering_info.layerCount == 1);
    REQUIRE(recorder.rendering_info.colorAttachmentCount == 1);
    REQUIRE(recorder.color_attachment.loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR);
    REQUIRE(recorder.color_attachment.storeOp == VK_ATTACHMENT_STORE_OP_STORE);
}

TEST_CASE("Args keep their call after a move", "[args_arena]")
{
    using namespace gfxrecon;

    encode::ParameterBuffer buffer;
    EncodeBeginRendering(&buffer);

    RenderingKeeper       keeper;
    decode::VulkanDecoder decoder;
    decoder.AddConsumer(&keeper);

    decode::ApiCallInfo call_info{};
    decoder.DecodeFunctionCall(
        format::ApiCallId::ApiCall_vkCmdBeginRendering, call_info, buffer.GetData(), buffer.GetDataSize());

    // The decoder destroyed its own args when the call returned. The arena moved to the kept args.
    REQUIRE(keeper.kept_args != nullptr);
    const VkRenderingInfo* rendering_info = keeper.kept_args->pRenderingInfo.GetPointer();
    REQUIRE(keeper.kept_args->commandBuffer == 42);
    REQUIRE(rendering_info->renderArea.extent.width == 64);
    REQUIRE(rendering_info->renderArea.extent.height == 32);
    REQUIRE(rendering_info->colorAttachmentCount == 1);
    REQUIRE(rendering_info->pColorAttachments[0].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR);
}

TEST_CASE("A deferred ray-tracing creation keeps its create infos until its own join", "[args_arena]")
{
    using namespace gfxrecon;

    encode::ParameterBuffer create_on_7;
    encode::ParameterBuffer create_on_8;
    encode::ParameterBuffer join_7;
    encode::ParameterBuffer create_later;
    EncodeCreateRayTracingPipelines(&create_on_7, 7, 1, 1);
    EncodeCreateRayTracingPipelines(&create_on_8, 8, 1, 2);
    EncodeDeferredOperationJoin(&join_7, 7);

    // Enough create infos to overwrite the memory of the two creations above, if that memory were reused.
    EncodeCreateRayTracingPipelines(&create_later, format::kNullHandleId, 64, 3);

    CreateInfoReader      reader;
    decode::VulkanDecoder decoder;
    decoder.AddConsumer(&reader);

    // Each call is a block of its own, as in the dispatch visitor.
    auto decode_block = [&decoder](format::ApiCallId call_id, const encode::ParameterBuffer& buffer) {
        decode::ApiCallInfo call_info{};
        decode::DecodeAllocator::Begin();
        decoder.DecodeFunctionCall(call_id, call_info, buffer.GetData(), buffer.GetDataSize());
        decode::DecodeAllocator::End();
    };

    decode_block(format::ApiCallId::ApiCall_vkCreateRayTracingPipelinesKHR, create_on_7);
    decode_block(format::ApiCallId::ApiCall_vkCreateRayTracingPipelinesKHR, create_on_8);
    decode_block(format::ApiCallId::ApiCall_vkDeferredOperationJoinKHR, join_7);
    decode_block(format::ApiCallId::ApiCall_vkCreateRayTracingPipelinesKHR, create_later);

    // Operation 8 has not joined, so the driver may still read its create infos.
    const VkRayTracingPipelineCreateInfoKHR* create_info = reader.create_infos[8];
    REQUIRE(create_info->sType == VK_STRUCTURE_TYPE_RAY_TRACING_PIPELINE_CREATE_INFO_KHR);
    REQUIRE(create_info->maxPipelineRayRecursionDepth == 2);
}

TEST_CASE("DecodeArgs fills the args without a decoder", "[args_arena]")
{
    using namespace gfxrecon;

    encode::ParameterBuffer buffer;
    EncodeBeginRendering(&buffer);

    decode::args::CmdBeginRendering args;
    const size_t bytes_read = decode::args::DecodeArgs({ buffer.GetData(), buffer.GetDataSize() }, args);

    // The decoder skips to the next call by this count, so it must cover every byte of the call.
    REQUIRE(bytes_read == buffer.GetDataSize());

    const VkRenderingInfo* rendering_info = args.pRenderingInfo.GetPointer();
    REQUIRE(args.commandBuffer == 42);
    REQUIRE(rendering_info->renderArea.extent.width == 64);
    REQUIRE(rendering_info->renderArea.extent.height == 32);
    REQUIRE(rendering_info->colorAttachmentCount == 1);
    REQUIRE(rendering_info->pColorAttachments[0].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR);
}

TEST_CASE("A stage decodes kept bytes, edits the args and forwards them", "[args_arena]")
{
    using namespace gfxrecon;

    encode::ParameterBuffer buffer;
    EncodeBeginRendering(&buffer);

    // The decoder path gives the values that the stage path must match.
    RenderingRecorder     from_decoder;
    decode::VulkanDecoder decoder;
    decoder.AddConsumer(&from_decoder);

    decode::ApiCallInfo call_info{};
    decoder.DecodeFunctionCall(
        format::ApiCallId::ApiCall_vkCmdBeginRendering, call_info, buffer.GetData(), buffer.GetDataSize());

    RenderingRecorder from_stage;
    LayerEditor       editor;
    editor.AddNext(&from_stage);
    editor.Send({ buffer.GetData(), buffer.GetDataSize() });

    REQUIRE(from_stage.command_buffer == from_decoder.command_buffer);
    REQUIRE(from_stage.rendering_info.renderArea.extent.width == from_decoder.rendering_info.renderArea.extent.width);
    REQUIRE(from_stage.rendering_info.renderArea.extent.height == from_decoder.rendering_info.renderArea.extent.height);
    REQUIRE(from_stage.rendering_info.colorAttachmentCount == from_decoder.rendering_info.colorAttachmentCount);
    REQUIRE(from_stage.color_attachment.loadOp == from_decoder.color_attachment.loadOp);
    REQUIRE(from_stage.color_attachment.storeOp == from_decoder.color_attachment.storeOp);

    // Only the edit tells the two paths apart.
    REQUIRE(from_decoder.rendering_info.layerCount == 1);
    REQUIRE(from_stage.rendering_info.layerCount == 4);
}

TEST_CASE("DecodeArgs fills the args of a command that is decoded by hand", "[args_arena]")
{
    using namespace gfxrecon;

    // vkUpdateDescriptorSetWithTemplate on device 1, with descriptor set 2 and template 3.
    encode::ParameterBuffer  buffer;
    encode::ParameterEncoder encoder(&buffer);
    encoder.EncodeHandleIdValue(1);
    encoder.EncodeHandleIdValue(2);
    encoder.EncodeHandleIdValue(3);
    EncodeTemplateData(&encoder);

    decode::args::UpdateDescriptorSetWithTemplate args;
    const size_t bytes_read = decode::args::DecodeArgs({ buffer.GetData(), buffer.GetDataSize() }, args);

    REQUIRE(bytes_read == buffer.GetDataSize());
    REQUIRE(args.device == 1);
    REQUIRE(args.descriptorSet == 2);
    REQUIRE(args.descriptorUpdateTemplate == 3);
    REQUIRE(args.pData.GetBufferInfoCount() == 1);
    REQUIRE(args.pData.GetBufferInfoMetaStructPointer()[0].buffer == 7);
    REQUIRE(args.pData.GetBufferInfoPointer()[0].offset == 16);
    REQUIRE(args.pData.GetBufferInfoPointer()[0].range == 256);
}

TEST_CASE("The DecodeArgs of a core command fills the args of its KHR twin", "[args_arena]")
{
    using namespace gfxrecon;

    // vkCmdPushDescriptorSetWithTemplateKHR on command buffer 1, with template 2, layout 3 and set 4.
    encode::ParameterBuffer  buffer;
    encode::ParameterEncoder encoder(&buffer);
    encoder.EncodeHandleIdValue(1);
    encoder.EncodeHandleIdValue(2);
    encoder.EncodeHandleIdValue(3);
    encoder.EncodeUInt32Value(4);
    EncodeTemplateData(&encoder);

    // The KHR args have no DecodeArgs of their own, so this call must find the one of the core command.
    decode::args::CmdPushDescriptorSetWithTemplateKHR args;
    const size_t bytes_read = decode::args::DecodeArgs({ buffer.GetData(), buffer.GetDataSize() }, args);

    REQUIRE(bytes_read == buffer.GetDataSize());
    REQUIRE(args.commandBuffer == 1);
    REQUIRE(args.descriptorUpdateTemplate == 2);
    REQUIRE(args.layout == 3);
    REQUIRE(args.set == 4);
    REQUIRE(args.pData.GetBufferInfoCount() == 1);
    REQUIRE(args.pData.GetBufferInfoMetaStructPointer()[0].buffer == 7);
}
