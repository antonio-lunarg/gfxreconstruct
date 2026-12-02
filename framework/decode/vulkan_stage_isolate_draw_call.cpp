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
#include "util/logging.h"
#include "util/memory_output_stream.h"

#include <algorithm>
#include <type_traits>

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

// A render pass without a dependency from outside gets an implicit one, and the split dependency takes its place. The
// implicit dependency also orders the layout change at the begin before input attachment reads, so this one does too.
constexpr VkPipelineStageFlags kSplitDependencyDstStages = kLoadStages | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
constexpr VkAccessFlags        kSplitDependencyDstAccess = kLoadAccess | VK_ACCESS_INPUT_ATTACHMENT_READ_BIT;

bool IsDynamicRendering(format::ApiCallId begin_call_id)
{
    return begin_call_id == format::ApiCallId::ApiCall_vkCmdBeginRendering ||
           begin_call_id == format::ApiCallId::ApiCall_vkCmdBeginRenderingKHR;
}

// The end of an instance matches its begin, because each variant needs its own Vulkan version or extension.
format::ApiCallId GetEndCallId(format::ApiCallId begin_call_id)
{
    switch (begin_call_id)
    {
        case format::ApiCallId::ApiCall_vkCmdBeginRenderingKHR:
            return format::ApiCallId::ApiCall_vkCmdEndRenderingKHR;
        case format::ApiCallId::ApiCall_vkCmdBeginRenderPass:
            return format::ApiCallId::ApiCall_vkCmdEndRenderPass;
        case format::ApiCallId::ApiCall_vkCmdBeginRenderPass2:
            return format::ApiCallId::ApiCall_vkCmdEndRenderPass2;
        case format::ApiCallId::ApiCall_vkCmdBeginRenderPass2KHR:
            return format::ApiCallId::ApiCall_vkCmdEndRenderPass2KHR;
        default:
            GFXRECON_ASSERT(begin_call_id == format::ApiCallId::ApiCall_vkCmdBeginRendering);
            return format::ApiCallId::ApiCall_vkCmdEndRendering;
    }
}

// Each function below writes the parameters of one call in the order that its Decode_vk* function reads them.

util::MemoryOutputStream EncodeEnd(format::ApiCallId end_call_id, format::HandleId command_buffer)
{
    util::MemoryOutputStream stream;
    encode::ParameterEncoder encoder(&stream, kOmitAddresses);

    encoder.EncodeHandleIdValue(command_buffer); // commandBuffer

    // Only vkCmdEndRenderPass2 and vkCmdEndRenderPass2KHR take more.
    if (end_call_id == format::ApiCallId::ApiCall_vkCmdEndRenderPass2 ||
        end_call_id == format::ApiCallId::ApiCall_vkCmdEndRenderPass2KHR)
    {
        // pSubpassEndInfo. The encoder only checks that the pointer is not null.
        const VkSubpassEndInfo end_info{ VK_STRUCTURE_TYPE_SUBPASS_END_INFO, nullptr };
        encoder.EncodeStructPtrPreamble(&end_info);
        encoder.EncodeEnumValue(end_info.sType);  // sType
        encoder.EncodeStructPtrPreamble(nullptr); // pNext
    }

    return stream;
}

// Two parts of a dynamic rendering instance write the same attachments, and nothing else orders the stores of one
// part before the loads of the next. One VkMemoryBarrier does, and needs no image or view.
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

util::MemoryOutputStream EncodeDestroyRenderPass(format::HandleId device, format::HandleId render_pass)
{
    util::MemoryOutputStream stream;
    encode::ParameterEncoder encoder(&stream, kOmitAddresses);

    encoder.EncodeHandleIdValue(device);      // device
    encoder.EncodeHandleIdValue(render_pass); // renderPass
    encoder.EncodeStructPtrPreamble(nullptr); // pAllocator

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

// The clones of a render pass follow the same rule as the parts of dynamic rendering. Between two parts each
// attachment rests in the app's final layout, so the load clone starts from it. Ops of an aspect that the format
// lacks are ignored, so the clone sets them all.
void SetCloneOps(VkAttachmentDescription& attachment, bool load)
{
    attachment.storeOp        = VK_ATTACHMENT_STORE_OP_STORE;
    attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
    if (load)
    {
        attachment.loadOp        = VK_ATTACHMENT_LOAD_OP_LOAD;
        attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        attachment.initialLayout = attachment.finalLayout;
    }
}

void SetCloneOps(VkAttachmentDescription2& attachment, bool load)
{
    attachment.storeOp        = VK_ATTACHMENT_STORE_OP_STORE;
    attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
    if (!load)
    {
        return;
    }

    attachment.loadOp        = VK_ATTACHMENT_LOAD_OP_LOAD;
    attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    attachment.initialLayout = attachment.finalLayout;

    // A depth/stencil attachment may give its stencil aspect layouts of its own. The decoder owns the chain in the
    // decode arena, so the clone may edit it.
    for (auto* next = reinterpret_cast<VkBaseOutStructure*>(const_cast<void*>(attachment.pNext)); next != nullptr;
         next       = next->pNext)
    {
        if (next->sType == VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_STENCIL_LAYOUT)
        {
            auto* stencil_layout                 = reinterpret_cast<VkAttachmentDescriptionStencilLayout*>(next);
            stencil_layout->stencilInitialLayout = stencil_layout->stencilFinalLayout;
        }
    }
}

// A VkRenderPassMultiviewCreateInfo that lists view offsets must list one for each dependency, so the split dependency
// needs one too. Offset 0 suits it, because the dependency is not view-local.
void AddViewOffset(VkRenderPassCreateInfo& create_info)
{
    // The decoder owns the chain in the decode arena, so the clone may edit it.
    for (auto* next = reinterpret_cast<VkBaseOutStructure*>(const_cast<void*>(create_info.pNext)); next != nullptr;
         next       = next->pNext)
    {
        if (next->sType != VK_STRUCTURE_TYPE_RENDER_PASS_MULTIVIEW_CREATE_INFO)
        {
            continue;
        }

        auto* multiview = reinterpret_cast<VkRenderPassMultiviewCreateInfo*>(next);
        if (multiview->dependencyCount == 0)
        {
            continue;
        }

        int32_t* view_offsets = DecodeAllocator::Allocate<int32_t>(multiview->dependencyCount + 1);
        std::copy_n(multiview->pViewOffsets, multiview->dependencyCount, view_offsets);
        multiview->pViewOffsets = view_offsets;
        ++multiview->dependencyCount;
    }
}

// The version 2 create info keeps the view offset in each dependency.
void AddViewOffset(VkRenderPassCreateInfo2&) {}

// The load clone begins with a layout change from the app's final layout. That change runs after the first scope of
// the dependency from outside the render pass, which the app may leave out. So the load clone needs one more
// dependency, which covers the stores of the part before it. A pipeline barrier before the begin would not cover the
// layout change.
//
// Render passes are compatible only when their dependencies are equal. So the app's render pass and the store clone
// get the same dependency, and the app's framebuffers and pipelines stay compatible with both clones.
template <typename CreateInfoT>
void AddSplitDependency(CreateInfoT& create_info)
{
    // The decoded array lives in the decode arena, so the larger one does too.
    using DependencyT         = std::remove_const_t<std::remove_pointer_t<decltype(create_info.pDependencies)>>;
    DependencyT* dependencies = DecodeAllocator::Allocate<DependencyT>(create_info.dependencyCount + 1);
    std::copy_n(create_info.pDependencies, create_info.dependencyCount, dependencies);

    DependencyT& dependency = dependencies[create_info.dependencyCount];
    if constexpr (std::is_same_v<DependencyT, VkSubpassDependency2>)
    {
        dependency.sType = VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2;
    }
    dependency.srcSubpass    = VK_SUBPASS_EXTERNAL;
    dependency.dstSubpass    = 0;
    dependency.srcStageMask  = kStoreStages;
    dependency.dstStageMask  = kSplitDependencyDstStages;
    dependency.srcAccessMask = kStoreAccess;
    dependency.dstAccessMask = kSplitDependencyDstAccess;

    create_info.pDependencies = dependencies;
    ++create_info.dependencyCount;

    AddViewOffset(create_info);
}

// MakeClone edits a decoded create info of the app's render pass into the store or the load clone.
template <typename MetaCreateInfoT>
void MakeClone(MetaCreateInfoT& meta_create_info, bool load)
{
    auto& create_info = *meta_create_info.decoded_value;
    auto* attachments = meta_create_info.pAttachments->GetPointer();
    for (uint32_t i = 0; i < create_info.attachmentCount; ++i)
    {
        SetCloneOps(attachments[i], load);
    }

    AddSplitDependency(create_info);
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
    if (Instance* instance = FindActiveInstance(command_buffer_id))
    {
        SplitIfPending(command_buffer_id, *instance, call_info);
    }
}

void VulkanStageIsolateDrawCall::OnDraw(const ApiCallInfo& call_info, format::HandleId& command_buffer_id)
{
    if (Instance* instance = FindActiveInstance(command_buffer_id))
    {
        SplitIfPending(command_buffer_id, *instance, call_info);
        instance->split_pending = true;
    }
}

// Render passes

template <typename ArgsT>
void VulkanStageIsolateDrawCall::ProcessCreateRenderPass(const ApiCallInfo& call_info, ArgsT& args)
{
    auto& create_info = *args.pCreateInfo.GetMetaStructPointer()->decoded_value;

    if (args.result != VK_SUCCESS)
    {
        Forward(call_info, args);
        return;
    }

    // A render pass with more subpasses needs a clone for each subpass that a part can resume in.
    if (create_info.subpassCount != 1)
    {
        GFXRECON_LOG_WARNING_ONCE("Isolating draw calls keeps each instance of a render pass with more than one "
                                  "subpass whole, so its draws share one submit");
        Forward(call_info, args);
        return;
    }

    AddSplitDependency(create_info);
    Forward(call_info, args);

    RenderPassClones clones{ kSyntheticBit | next_synthetic_id_++, kSyntheticBit | next_synthetic_id_++ };

    // The bytes of the app's create stay valid until this call returns, so the clones decode them directly. The bytes
    // lack the split dependency, so each clone adds it again.
    const CallBytes&               bytes = GetCurrentCallBytes();
    const std::span<const uint8_t> create_bytes(bytes.parameter_buffer, bytes.buffer_size);

    clone_.clone_id = clones.store_id;
    clone_.load     = false;
    clone_.Send(bytes.call_id, call_info, create_bytes);

    clone_.clone_id = clones.load_id;
    clone_.load     = true;
    clone_.Send(bytes.call_id, call_info, create_bytes);

    render_pass_to_clones_map_[*args.pRenderPass.GetPointer()] = clones;
}

void VulkanStageIsolateDrawCall::Process_vkCreateRenderPass(const ApiCallInfo& call_info, args::CreateRenderPass& args)
{
    ProcessCreateRenderPass(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCreateRenderPass2(const ApiCallInfo&       call_info,
                                                             args::CreateRenderPass2& args)
{
    ProcessCreateRenderPass(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCreateRenderPass2KHR(const ApiCallInfo&          call_info,
                                                                args::CreateRenderPass2KHR& args)
{
    ProcessCreateRenderPass(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkDestroyRenderPass(const ApiCallInfo&       call_info,
                                                             args::DestroyRenderPass& args)
{
    Forward(call_info, args);

    if (const RenderPassClones* clones = FindClones(args.renderPass))
    {
        for (const format::HandleId clone_id : { clones->store_id, clones->load_id })
        {
            Emit(format::ApiCallId::ApiCall_vkDestroyRenderPass,
                 call_info,
                 EncodeDestroyRenderPass(args.device, clone_id).GetBytes());
        }

        render_pass_to_clones_map_.erase(args.renderPass);
    }
}

template <typename ArgsT>
void VulkanStageIsolateDrawCall::ProcessBeginRenderPass(const ApiCallInfo& call_info, ArgsT& args)
{
    Decoded_VkRenderPassBeginInfo* begin_info = args.pRenderPassBegin.GetMetaStructPointer();

    Instance*               instance = FindInstance(args.commandBuffer);
    const RenderPassClones* clones   = FindClones(begin_info->renderPass);
    if (instance != nullptr && clones != nullptr)
    {
        Open(*instance);
        begin_info->renderPass = clones->store_id;
    }

    Forward(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginRenderPass(const ApiCallInfo&        call_info,
                                                              args::CmdBeginRenderPass& args)
{
    ProcessBeginRenderPass(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginRenderPass2(const ApiCallInfo&         call_info,
                                                               args::CmdBeginRenderPass2& args)
{
    ProcessBeginRenderPass(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginRenderPass2KHR(const ApiCallInfo&            call_info,
                                                                  args::CmdBeginRenderPass2KHR& args)
{
    ProcessBeginRenderPass(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndRenderPass(const ApiCallInfo& call_info, args::CmdEndRenderPass& args)
{
    ProcessEnd(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndRenderPass2(const ApiCallInfo&       call_info,
                                                             args::CmdEndRenderPass2& args)
{
    ProcessEnd(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndRenderPass2KHR(const ApiCallInfo&          call_info,
                                                                args::CmdEndRenderPass2KHR& args)
{
    ProcessEnd(call_info, args);
}

// Dynamic rendering

template <typename ArgsT>
void VulkanStageIsolateDrawCall::ProcessBeginRendering(const ApiCallInfo& call_info, ArgsT& args)
{
    // A suspended instance goes on in the next begin, which must resume it. A split in between would end it instead.
    const VkRenderingFlags suspend_or_resume = VK_RENDERING_SUSPENDING_BIT | VK_RENDERING_RESUMING_BIT;
    const bool             whole             = (args.pRenderingInfo.GetPointer()->flags & suspend_or_resume) != 0;
    if (whole)
    {
        GFXRECON_LOG_WARNING_ONCE("Isolating draw calls keeps each dynamic rendering instance that suspends or resumes "
                                  "whole, so its draws share one submit");
    }

    Instance* instance = FindInstance(args.commandBuffer);
    if (instance != nullptr && !whole)
    {
        Open(*instance);
        SetAttachmentOps(*args.pRenderingInfo.GetMetaStructPointer(), false);
    }

    Forward(call_info, args);
}

template <typename ArgsT>
void VulkanStageIsolateDrawCall::ProcessEnd(const ApiCallInfo& call_info, ArgsT& args)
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
    ProcessEnd(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndRenderingKHR(const ApiCallInfo&        call_info,
                                                              args::CmdEndRenderingKHR& args)
{
    ProcessEnd(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndRendering2EXT(const ApiCallInfo&         call_info,
                                                               args::CmdEndRendering2EXT& args)
{
    ProcessEnd(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndRendering2KHR(const ApiCallInfo&         call_info,
                                                               args::CmdEndRendering2KHR& args)
{
    ProcessEnd(call_info, args);
}

// Scopes

template <typename ArgsT>
void VulkanStageIsolateDrawCall::ProcessBeginScope(const ApiCallInfo& call_info, ArgsT& args)
{
    ProcessCommand(call_info, args);

    // A scope that began outside the instance ends outside it too, so only one that begins inside holds splits back.
    if (Instance* instance = FindActiveInstance(args.commandBuffer))
    {
        ++instance->open_scopes;
    }
}

template <typename ArgsT>
void VulkanStageIsolateDrawCall::ProcessEndScope(const ApiCallInfo& call_info, ArgsT& args)
{
    ProcessCommand(call_info, args);

    Instance* instance = FindActiveInstance(args.commandBuffer);
    if (instance != nullptr && instance->open_scopes > 0)
    {
        --instance->open_scopes;
    }
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginQuery(const ApiCallInfo& call_info, args::CmdBeginQuery& args)
{
    ProcessBeginScope(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginQueryIndexedEXT(const ApiCallInfo&             call_info,
                                                                   args::CmdBeginQueryIndexedEXT& args)
{
    ProcessBeginScope(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndQuery(const ApiCallInfo& call_info, args::CmdEndQuery& args)
{
    ProcessEndScope(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndQueryIndexedEXT(const ApiCallInfo&           call_info,
                                                                 args::CmdEndQueryIndexedEXT& args)
{
    ProcessEndScope(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginConditionalRenderingEXT(const ApiCallInfo& call_info,
                                                                           args::CmdBeginConditionalRenderingEXT& args)
{
    ProcessBeginScope(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginConditionalRendering2EXT(
    const ApiCallInfo& call_info, args::CmdBeginConditionalRendering2EXT& args)
{
    ProcessBeginScope(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndConditionalRenderingEXT(const ApiCallInfo&                   call_info,
                                                                         args::CmdEndConditionalRenderingEXT& args)
{
    ProcessEndScope(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginTransformFeedbackEXT(const ApiCallInfo&                  call_info,
                                                                        args::CmdBeginTransformFeedbackEXT& args)
{
    ProcessBeginScope(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdBeginTransformFeedback2EXT(const ApiCallInfo&                   call_info,
                                                                         args::CmdBeginTransformFeedback2EXT& args)
{
    ProcessBeginScope(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndTransformFeedbackEXT(const ApiCallInfo&                call_info,
                                                                      args::CmdEndTransformFeedbackEXT& args)
{
    ProcessEndScope(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdEndTransformFeedback2EXT(const ApiCallInfo&                 call_info,
                                                                       args::CmdEndTransformFeedback2EXT& args)
{
    ProcessEndScope(call_info, args);
}

// Local read state

template <typename ArgsT>
void VulkanStageIsolateDrawCall::ProcessLocalReadState(const ApiCallInfo& call_info, ArgsT& args)
{
    ProcessCommand(call_info, args);

    if (Instance* instance = FindActiveInstance(args.commandBuffer))
    {
        GFXRECON_LOG_WARNING_ONCE("Isolating draw calls keeps the draws after vkCmdSetRenderingAttachmentLocations or "
                                  "vkCmdSetRenderingInputAttachmentIndices in one submit, because a new begin would "
                                  "lose that state");
        instance->active = false;
    }
}

void VulkanStageIsolateDrawCall::Process_vkCmdSetRenderingAttachmentLocations(
    const ApiCallInfo& call_info, args::CmdSetRenderingAttachmentLocations& args)
{
    ProcessLocalReadState(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdSetRenderingAttachmentLocationsKHR(
    const ApiCallInfo& call_info, args::CmdSetRenderingAttachmentLocationsKHR& args)
{
    ProcessLocalReadState(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdSetRenderingInputAttachmentIndices(
    const ApiCallInfo& call_info, args::CmdSetRenderingInputAttachmentIndices& args)
{
    ProcessLocalReadState(call_info, args);
}

void VulkanStageIsolateDrawCall::Process_vkCmdSetRenderingInputAttachmentIndicesKHR(
    const ApiCallInfo& call_info, args::CmdSetRenderingInputAttachmentIndicesKHR& args)
{
    ProcessLocalReadState(call_info, args);
}

// Secondary command buffers

void VulkanStageIsolateDrawCall::Process_vkCmdExecuteCommands(const ApiCallInfo&        call_info,
                                                              args::CmdExecuteCommands& args)
{
    if (FindActiveInstance(args.commandBuffer) != nullptr)
    {
        GFXRECON_LOG_WARNING_ONCE("Isolating draw calls keeps the draws of a secondary command buffer in the submit "
                                  "of their vkCmdExecuteCommands");
    }

    ProcessDraw(call_info, args);
}

// CopyEditor

void VulkanStageIsolateDrawCall::CopyEditor::Send(format::ApiCallId        call_id,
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

void VulkanStageIsolateDrawCall::CopyEditor::SetCurrentCallBytes(const CallBytes& call_bytes)
{
    stage_.Broadcast(&VulkanConsumer::SetCurrentCallBytes, call_bytes);
}

// Rebegin

template <typename ArgsT>
void VulkanStageIsolateDrawCall::Rebegin::ProcessBeginRenderPass(const ApiCallInfo& call_info, ArgsT& args)
{
    // The copy names the app's render pass, which the stage cloned when the instance opened.
    Decoded_VkRenderPassBeginInfo* begin_info = args.pRenderPassBegin.GetMetaStructPointer();
    const RenderPassClones*        clones     = stage_.FindClones(begin_info->renderPass);
    GFXRECON_ASSERT(clones != nullptr);

    begin_info->renderPass = clones->load_id;
    stage_.Forward(call_info, args);
}

void VulkanStageIsolateDrawCall::Rebegin::Process_vkCmdBeginRenderPass(const ApiCallInfo&        call_info,
                                                                       args::CmdBeginRenderPass& args)
{
    ProcessBeginRenderPass(call_info, args);
}

void VulkanStageIsolateDrawCall::Rebegin::Process_vkCmdBeginRenderPass2(const ApiCallInfo&         call_info,
                                                                        args::CmdBeginRenderPass2& args)
{
    ProcessBeginRenderPass(call_info, args);
}

void VulkanStageIsolateDrawCall::Rebegin::Process_vkCmdBeginRenderPass2KHR(const ApiCallInfo&            call_info,
                                                                           args::CmdBeginRenderPass2KHR& args)
{
    ProcessBeginRenderPass(call_info, args);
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

// CloneRenderPass

template <typename ArgsT>
void VulkanStageIsolateDrawCall::CloneRenderPass::ProcessCreateRenderPass(const ApiCallInfo& call_info, ArgsT& args)
{
    MakeClone(*args.pCreateInfo.GetMetaStructPointer(), load);
    *args.pRenderPass.GetPointerMutable() = clone_id;
    stage_.Forward(call_info, args);
}

void VulkanStageIsolateDrawCall::CloneRenderPass::Process_vkCreateRenderPass(const ApiCallInfo&      call_info,
                                                                             args::CreateRenderPass& args)
{
    ProcessCreateRenderPass(call_info, args);
}

void VulkanStageIsolateDrawCall::CloneRenderPass::Process_vkCreateRenderPass2(const ApiCallInfo&       call_info,
                                                                              args::CreateRenderPass2& args)
{
    ProcessCreateRenderPass(call_info, args);
}

void VulkanStageIsolateDrawCall::CloneRenderPass::Process_vkCreateRenderPass2KHR(const ApiCallInfo&          call_info,
                                                                                 args::CreateRenderPass2KHR& args)
{
    ProcessCreateRenderPass(call_info, args);
}

// Helpers

void VulkanStageIsolateDrawCall::Open(Instance& instance)
{
    instance.active        = true;
    instance.split_pending = false;
    instance.open_scopes   = 0;

    // The bytes hold the app's values, so each later part starts from them and not from the edits of the first part.
    const CallBytes& bytes = GetCurrentCallBytes();
    instance.begin_call_id = bytes.call_id;
    instance.begin_bytes.assign(bytes.parameter_buffer, bytes.parameter_buffer + bytes.buffer_size);
}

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

const VulkanStageIsolateDrawCall::RenderPassClones*
VulkanStageIsolateDrawCall::FindClones(format::HandleId render_pass_id) const
{
    auto entry = render_pass_to_clones_map_.find(render_pass_id);
    return (entry != render_pass_to_clones_map_.end()) ? &entry->second : nullptr;
}

void VulkanStageIsolateDrawCall::SplitIfPending(format::HandleId   command_buffer_id,
                                                Instance&          instance,
                                                const ApiCallInfo& call_info)
{
    if (!instance.split_pending)
    {
        return;
    }

    if (instance.open_scopes > 0)
    {
        GFXRECON_LOG_WARNING_ONCE("Isolating draw calls keeps the draws inside a query, conditional rendering or "
                                  "transform feedback in one submit, because each must end in the instance where it "
                                  "began");
        return;
    }

    Split(command_buffer_id, instance, call_info);
}

void VulkanStageIsolateDrawCall::Split(format::HandleId   command_buffer_id,
                                       Instance&          instance,
                                       const ApiCallInfo& call_info)
{
    instance.split_pending = false;

    const format::ApiCallId end_call_id = GetEndCallId(instance.begin_call_id);
    Emit(end_call_id, call_info, EncodeEnd(end_call_id, command_buffer_id).GetBytes());

    // The load clone of a render pass carries its own dependency on the part before it.
    if (IsDynamicRendering(instance.begin_call_id))
    {
        Emit(format::ApiCallId::ApiCall_vkCmdPipelineBarrier,
             call_info,
             EncodeAttachmentBarrier(command_buffer_id).GetBytes());
    }

    rebegin_.Send(instance.begin_call_id, call_info, instance.begin_bytes);
}

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)
