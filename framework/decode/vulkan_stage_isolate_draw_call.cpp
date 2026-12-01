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

#include "decode/vulkan_stage_isolate_draw_call.h"

#include "encode/parameter_encoder.h"
#include "generated/generated_vulkan_decoder.h"
#include "util/memory_output_stream.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

namespace
{

// The stage invents these calls, so they have no app addresses to write.
constexpr bool kOmitAddresses = true;

// A part stores its attachments in these stages, with these accesses. A depth or stencil store runs in the late
// fragment tests, and a resolve writes like a color store.
constexpr VkPipelineStageFlags kStoreStages =
    VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
constexpr VkAccessFlags kStoreAccess =
    VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

// The next part loads its attachments, and then its draw reads and writes them. A depth or stencil load runs in the
// early fragment tests.
constexpr VkPipelineStageFlags kLoadStages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                                             VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
                                             VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
constexpr VkAccessFlags kLoadAccess = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                                      VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
                                      VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

// Each function below writes the parameters of one call in the order that its Decode_vk* function reads them.

// Also the bytes of vkCmdEndRenderingKHR.
util::MemoryOutputStream EncodeEndRendering(format::HandleId command_buffer)
{
    util::MemoryOutputStream stream;
    encode::ParameterEncoder encoder(&stream, kOmitAddresses);

    encoder.EncodeHandleIdValue(command_buffer); // commandBuffer

    return stream;
}

// Two parts of an instance write the same attachments, and nothing else orders the stores of one part before the
// loads of the next. One VkMemoryBarrier does, and needs no image or view.
util::MemoryOutputStream EncodeAttachmentBarrier(format::HandleId command_buffer)
{
    util::MemoryOutputStream stream;
    encode::ParameterEncoder encoder(&stream, kOmitAddresses);

    encoder.EncodeHandleIdValue(command_buffer); // commandBuffer
    encoder.EncodeFlagsValue(kStoreStages);      // srcStageMask
    encoder.EncodeFlagsValue(kLoadStages);       // dstStageMask
    encoder.EncodeFlagsValue(0);                 // dependencyFlags

    // pMemoryBarriers. The encoder only checks that the pointer is not null.
    const VkMemoryBarrier barrier{ VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, kStoreAccess, kLoadAccess };
    encoder.EncodeUInt32Value(1);                   // memoryBarrierCount
    encoder.EncodeStructArrayPreamble(&barrier, 1); // pMemoryBarriers
    encoder.EncodeEnumValue(barrier.sType);         // sType
    encoder.EncodeStructPtrPreamble(nullptr);       // pNext
    encoder.EncodeFlagsValue(barrier.srcAccessMask);
    encoder.EncodeFlagsValue(barrier.dstAccessMask);

    encoder.EncodeUInt32Value(0);                  // bufferMemoryBarrierCount
    encoder.EncodeStructArrayPreamble(nullptr, 0); // pBufferMemoryBarriers
    encoder.EncodeUInt32Value(0);                  // imageMemoryBarrierCount
    encoder.EncodeStructArrayPreamble(nullptr, 0); // pImageMemoryBarriers

    return stream;
}

// Every part stores its attachments, so the next part can load what it drew. Every part after the first loads them
// in place of the app's load op. Dump resources edits the ops of its clones the same way.
void SetAttachmentOps(StructPointerDecoder<Decoded_VkRenderingAttachmentInfo>* attachments, bool load)
{
    if (attachments == nullptr || attachments->IsNull())
    {
        return;
    }

    VkRenderingAttachmentInfo*               infos      = attachments->GetPointer();
    const Decoded_VkRenderingAttachmentInfo* meta_infos = attachments->GetMetaStructPointer();
    for (size_t i = 0; i < attachments->GetLength(); ++i)
    {
        // An attachment without a view is not loaded or stored.
        if (meta_infos[i].imageView == format::kNullHandleId)
        {
            continue;
        }

        infos[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        if (load)
        {
            infos[i].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        }
    }
}

void SetAttachmentOps(Decoded_VkRenderingInfo& rendering_info, bool load)
{
    SetAttachmentOps(rendering_info.pColorAttachments, load);
    SetAttachmentOps(rendering_info.pDepthAttachment, load);
    SetAttachmentOps(rendering_info.pStencilAttachment, load);
}

} // namespace

// Command buffers

void VulkanStageIsolateDrawCall::Process_vkAllocateCommandBuffers(const ApiCallInfo&            call_info,
                                                                  args::AllocateCommandBuffers& args)
{
    const auto* allocate_info = args.pAllocateInfo.GetMetaStructPointer();

    // VulkanStageIsolateRenderPass splits only primaries, so a split in a secondary would isolate nothing.
    if (allocate_info->decoded_value->level == VK_COMMAND_BUFFER_LEVEL_PRIMARY)
    {
        for (const format::HandleId command_buffer_id : args.pCommandBuffers.GetSpan())
        {
            command_buffer_to_instance_map_[command_buffer_id] = Instance{ allocate_info->commandPool };
        }
    }

    Forward(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkFreeCommandBuffers(const ApiCallInfo&        call_info,
                                                              args::FreeCommandBuffers& args)
{
    for (const format::HandleId command_buffer_id : args.pCommandBuffers.GetSpan())
    {
        command_buffer_to_instance_map_.erase(command_buffer_id);
    }

    Forward(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkDestroyCommandPool(const ApiCallInfo&        call_info,
                                                              args::DestroyCommandPool& args)
{
    // Destroying a pool frees its command buffers.
    std::erase_if(command_buffer_to_instance_map_,
                  [&args](const auto& entry) { return entry.second.pool_id == args.commandPool; });

    Forward(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkBeginCommandBuffer(const ApiCallInfo&        call_info,
                                                              args::BeginCommandBuffer& args)
{
    // A reset can end a recording inside an instance, so each recording starts outside one.
    if (Instance* instance = FindInstance(args.commandBuffer))
    {
        instance->active = false;
    }

    Forward(call_info, args);
}

void VulkanStageIsolateDrawCall::OnCommand(const ApiCallInfo& call_info, format::HandleId& command_buffer_id)
{
    Instance* instance = FindActiveInstance(command_buffer_id);
    if (instance != nullptr && instance->split_pending)
    {
        Split(command_buffer_id, *instance, call_info);
    }
}

void VulkanStageIsolateDrawCall::OnDraw(const ApiCallInfo& call_info, format::HandleId& command_buffer_id)
{
    Instance* instance = FindActiveInstance(command_buffer_id);
    if (instance != nullptr)
    {
        if (instance->split_pending)
        {
            Split(command_buffer_id, *instance, call_info);
        }

        instance->split_pending = true;
    }
}

// Dynamic rendering

template <typename ArgsT>
void VulkanStageIsolateDrawCall::ProcessBeginRendering(const ApiCallInfo& call_info, ArgsT& args)
{
    if (Instance* instance = FindInstance(args.commandBuffer))
    {
        instance->active        = true;
        instance->split_pending = false;

        // The bytes hold the app's values, so each later part starts from them and not from the edit below.
        const CallBytes& bytes  = GetCurrentCallBytes();
        instance->begin_call_id = bytes.call_id;
        instance->begin_bytes.assign(bytes.parameter_buffer, bytes.parameter_buffer + bytes.buffer_size);

        SetAttachmentOps(*args.pRenderingInfo.GetMetaStructPointer(), false);
    }

    Forward(call_info, args);
}

template <typename ArgsT>
void VulkanStageIsolateDrawCall::ProcessEndRendering(const ApiCallInfo& call_info, ArgsT& args)
{
    if (Instance* instance = FindInstance(args.commandBuffer))
    {
        instance->active = false;
    }

    Forward(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginRendering(const ApiCallInfo&       call_info,
                                                             args::CmdBeginRendering& args)
{
    ProcessBeginRendering(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginRenderingKHR(const ApiCallInfo&          call_info,
                                                                args::CmdBeginRenderingKHR& args)
{
    ProcessBeginRendering(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndRendering(const ApiCallInfo& call_info, args::CmdEndRendering& args)
{
    ProcessEndRendering(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndRenderingKHR(const ApiCallInfo&        call_info,
                                                              args::CmdEndRenderingKHR& args)
{
    ProcessEndRendering(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndRendering2EXT(const ApiCallInfo&         call_info,
                                                               args::CmdEndRendering2EXT& args)
{
    ProcessEndRendering(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndRendering2KHR(const ApiCallInfo&         call_info,
                                                               args::CmdEndRendering2KHR& args)
{
    ProcessEndRendering(call_info, args);
}

// Rebegin

void VulkanStageIsolateDrawCall::Rebegin::Send(format::ApiCallId        call_id,
                                               const ApiCallInfo&       call_info,
                                               std::span<const uint8_t> bytes)
{
    VulkanDecoder decoder;
    decoder.AddConsumer(this);
    decoder.DecodeFunctionCall(call_id, call_info, bytes);

    // The next consumers hold the bytes of the copy. Give them back the bytes of the app call, because the stage
    // forwards that call next.
    stage_.Broadcast(&VulkanConsumer::SetCurrentCallBytes, stage_.GetCurrentCallBytes());
}

void VulkanStageIsolateDrawCall::Rebegin::SetCurrentCallBytes(const CallBytes& call_bytes)
{
    stage_.Broadcast(&VulkanConsumer::SetCurrentCallBytes, call_bytes);
}

void VulkanStageIsolateDrawCall::Rebegin::Process_vkCmdBeginRendering(const ApiCallInfo&       call_info,
                                                                      args::CmdBeginRendering& args)
{
    SetAttachmentOps(*args.pRenderingInfo.GetMetaStructPointer(), true);
    stage_.Forward(call_info, args);
}

void VulkanStageIsolateDrawCall::Rebegin::Process_vkCmdBeginRenderingKHR(const ApiCallInfo&          call_info,
                                                                         args::CmdBeginRenderingKHR& args)
{
    SetAttachmentOps(*args.pRenderingInfo.GetMetaStructPointer(), true);
    stage_.Forward(call_info, args);
}

// Helpers

VulkanStageIsolateDrawCall::Instance* VulkanStageIsolateDrawCall::FindInstance(format::HandleId command_buffer_id)
{
    auto entry = command_buffer_to_instance_map_.find(command_buffer_id);
    return (entry != command_buffer_to_instance_map_.end()) ? &entry->second : nullptr;
}

VulkanStageIsolateDrawCall::Instance* VulkanStageIsolateDrawCall::FindActiveInstance(format::HandleId command_buffer_id)
{
    Instance* instance = FindInstance(command_buffer_id);
    return (instance != nullptr && instance->active) ? instance : nullptr;
}

void VulkanStageIsolateDrawCall::Split(format::HandleId   command_buffer_id,
                                       Instance&          instance,
                                       const ApiCallInfo& call_info)
{
    instance.split_pending = false;

    // The end matches the begin, because vkCmdEndRendering needs Vulkan 1.3 and vkCmdEndRenderingKHR the extension.
    const format::ApiCallId end_call_id = (instance.begin_call_id == format::ApiCallId::ApiCall_vkCmdBeginRenderingKHR)
                                              ? format::ApiCallId::ApiCall_vkCmdEndRenderingKHR
                                              : format::ApiCallId::ApiCall_vkCmdEndRendering;

    Emit(end_call_id, call_info, EncodeEndRendering(command_buffer_id).GetBytes());
    Emit(format::ApiCallId::ApiCall_vkCmdPipelineBarrier,
         call_info,
         EncodeAttachmentBarrier(command_buffer_id).GetBytes());
    rebegin_.Send(instance.begin_call_id, call_info, instance.begin_bytes);
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
