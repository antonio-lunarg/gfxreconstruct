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

// Catch must come before the Vulkan headers.
#include <catch2/catch.hpp>

#include "decode/vulkan_stage_isolate_command_buffer.h"
#include "decode/vulkan_stage_isolate_draw_call.h"
#include "decode/vulkan_stage_isolate_render_pass.h"
#include "vulkan_stage_test_util.h"

#include <algorithm>
#include <map>
#include <type_traits>

using namespace stage_test;

namespace
{

// Prints what CallLog leaves out: the flags, pNext and attachment ops of each dynamic rendering begin, the masks of
// each pipeline barrier, and each render pass that is created, begun or destroyed. A synthetic render pass id prints
// as R1, R2 and so on, in the order that it first appears.
class DetailLog : public VulkanConsumer
{
  public:
    void Process_vkCreateRenderPass(const ApiCallInfo&, args::CreateRenderPass& args) override
    {
        LogCreate("CreateRenderPass", args);
    }

    void Process_vkCreateRenderPass2(const ApiCallInfo&, args::CreateRenderPass2& args) override
    {
        LogCreate("CreateRenderPass2", args);
    }

    void Process_vkCreateRenderPass2KHR(const ApiCallInfo&, args::CreateRenderPass2KHR& args) override
    {
        LogCreate("CreateRenderPass2KHR", args);
    }

    void Process_vkDestroyRenderPass(const ApiCallInfo&, args::DestroyRenderPass& args) override
    {
        lines.push_back("DestroyRenderPass " + RenderPassName(args.renderPass));
    }

    void Process_vkCmdBeginRenderPass(const ApiCallInfo&, args::CmdBeginRenderPass& args) override
    {
        lines.push_back("BeginRenderPass " + RenderPassName(args.pRenderPassBegin.GetMetaStructPointer()->renderPass));
    }

    void Process_vkCmdBeginRenderPass2(const ApiCallInfo&, args::CmdBeginRenderPass2& args) override
    {
        lines.push_back("BeginRenderPass2 " + RenderPassName(args.pRenderPassBegin.GetMetaStructPointer()->renderPass));
    }

    void Process_vkCmdBeginRenderPass2KHR(const ApiCallInfo&, args::CmdBeginRenderPass2KHR& args) override
    {
        lines.push_back("BeginRenderPass2KHR " +
                        RenderPassName(args.pRenderPassBegin.GetMetaStructPointer()->renderPass));
    }

    void Process_vkCmdBeginRendering(const ApiCallInfo&, args::CmdBeginRendering& args) override
    {
        lines.push_back("BeginRendering" + Describe(*args.pRenderingInfo.GetMetaStructPointer()));
    }

    void Process_vkCmdBeginRenderingKHR(const ApiCallInfo&, args::CmdBeginRenderingKHR& args) override
    {
        lines.push_back("BeginRenderingKHR" + Describe(*args.pRenderingInfo.GetMetaStructPointer()));
    }

    void Process_vkCmdPipelineBarrier(const ApiCallInfo&, args::CmdPipelineBarrier& args) override
    {
        std::string line = "PipelineBarrier stages " + std::to_string(args.srcStageMask) + " " +
                           std::to_string(args.dstStageMask) + " flags " + std::to_string(args.dependencyFlags);
        for (const VkMemoryBarrier& barrier : args.pMemoryBarriers.GetSpan())
        {
            line += " memory " + std::to_string(barrier.srcAccessMask) + " " + std::to_string(barrier.dstAccessMask);
        }
        line += " buffers " + std::to_string(args.bufferMemoryBarrierCount) + " images " +
                std::to_string(args.imageMemoryBarrierCount);
        lines.push_back(line);
    }

    std::vector<std::string> lines;

  private:
    // Each attachment prints its ops, its stencil ops and its layouts. Each dependency prints its subpasses, stages
    // and accesses.
    template <typename ArgsT>
    void LogCreate(const std::string& name, ArgsT& args)
    {
        const auto& info = *args.pCreateInfo.GetPointer();

        std::string line = name + " " + RenderPassName(*args.pRenderPass.GetPointer());
        for (uint32_t i = 0; i < info.attachmentCount; ++i)
        {
            const auto& attachment = info.pAttachments[i];
            line += " attachment " + LoadName(attachment.loadOp) + "/" + StoreName(attachment.storeOp) + " " +
                    LoadName(attachment.stencilLoadOp) + "/" + StoreName(attachment.stencilStoreOp) + " " +
                    LayoutName(attachment.initialLayout) + ">" + LayoutName(attachment.finalLayout);

            if constexpr (std::is_same_v<std::decay_t<decltype(attachment)>, VkAttachmentDescription2>)
            {
                for (auto* next = static_cast<const VkBaseInStructure*>(attachment.pNext); next != nullptr;
                     next       = next->pNext)
                {
                    if (next->sType == VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_STENCIL_LAYOUT)
                    {
                        const auto* layout = reinterpret_cast<const VkAttachmentDescriptionStencilLayout*>(next);
                        line += " stencil " + LayoutName(layout->stencilInitialLayout) + ">" +
                                LayoutName(layout->stencilFinalLayout);
                    }
                }
            }
        }
        if constexpr (std::is_same_v<std::decay_t<decltype(info)>, VkRenderPassCreateInfo>)
        {
            for (auto* next = static_cast<const VkBaseInStructure*>(info.pNext); next != nullptr; next = next->pNext)
            {
                if (next->sType == VK_STRUCTURE_TYPE_RENDER_PASS_MULTIVIEW_CREATE_INFO)
                {
                    const auto* multiview = reinterpret_cast<const VkRenderPassMultiviewCreateInfo*>(next);
                    line += " view offsets";
                    for (uint32_t i = 0; i < multiview->dependencyCount; ++i)
                    {
                        line += " " + std::to_string(multiview->pViewOffsets[i]);
                    }
                }
            }
        }
        for (uint32_t i = 0; i < info.dependencyCount; ++i)
        {
            const auto& dependency = info.pDependencies[i];
            line += " dependency " + SubpassName(dependency.srcSubpass) + ">" + SubpassName(dependency.dstSubpass) +
                    " stages " + std::to_string(dependency.srcStageMask) + " " +
                    std::to_string(dependency.dstStageMask) + " access " + std::to_string(dependency.srcAccessMask) +
                    " " + std::to_string(dependency.dstAccessMask);

            if constexpr (std::is_same_v<std::decay_t<decltype(dependency)>, VkSubpassDependency2>)
            {
                if (dependency.sType != VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2)
                {
                    line += " wrong sType";
                }
            }
        }
        lines.push_back(line);
    }

    std::string RenderPassName(format::HandleId id)
    {
        if ((id & (1ull << 63)) == 0)
        {
            return std::to_string(id);
        }
        auto entry = synthetic_names_.try_emplace(id, synthetic_names_.size() + 1).first;
        return "R" + std::to_string(entry->second);
    }

    static std::string SubpassName(uint32_t subpass)
    {
        return subpass == VK_SUBPASS_EXTERNAL ? "external" : std::to_string(subpass);
    }

    static std::string LayoutName(VkImageLayout layout)
    {
        switch (layout)
        {
            case VK_IMAGE_LAYOUT_UNDEFINED:
                return "undefined";
            case VK_IMAGE_LAYOUT_PRESENT_SRC_KHR:
                return "present";
            case VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL:
                return "depth_stencil";
            case VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL:
                return "stencil";
            default:
                return std::to_string(layout);
        }
    }

    std::map<format::HandleId, size_t> synthetic_names_;

    static std::string Describe(const Decoded_VkRenderingInfo& info)
    {
        std::string text = " flags " + std::to_string(info.decoded_value->flags);
        if (info.pNext != nullptr)
        {
            text += " pNext " + std::to_string(static_cast<const VkBaseInStructure*>(info.pNext->GetPointer())->sType);
        }
        for (const VkRenderingAttachmentInfo& color : info.pColorAttachments->GetSpan())
        {
            text += " color " + Ops(color);
        }
        if (!info.pDepthAttachment->IsNull())
        {
            text += " depth " + Ops(*info.pDepthAttachment->GetPointer());
        }
        if (!info.pStencilAttachment->IsNull())
        {
            text += " stencil " + Ops(*info.pStencilAttachment->GetPointer());
        }
        return text;
    }

    static std::string Ops(const VkRenderingAttachmentInfo& attachment)
    {
        return LoadName(attachment.loadOp) + "/" + StoreName(attachment.storeOp);
    }

    static std::string LoadName(VkAttachmentLoadOp op)
    {
        switch (op)
        {
            case VK_ATTACHMENT_LOAD_OP_LOAD:
                return "load";
            case VK_ATTACHMENT_LOAD_OP_CLEAR:
                return "clear";
            case VK_ATTACHMENT_LOAD_OP_DONT_CARE:
                return "dont_care";
            default:
                return std::to_string(op);
        }
    }

    static std::string StoreName(VkAttachmentStoreOp op)
    {
        switch (op)
        {
            case VK_ATTACHMENT_STORE_OP_STORE:
                return "store";
            case VK_ATTACHMENT_STORE_OP_DONT_CARE:
                return "dont_care";
            default:
                return std::to_string(op);
        }
    }
};

// Keeps the call bytes that it holds at each dynamic rendering begin and at each draw.
class RenderingBytesProbe : public VulkanConsumer
{
  public:
    void SetCurrentCallBytes(const CallBytes& call_bytes) override { current = call_bytes; }

    void Process_vkCmdBeginRendering(const ApiCallInfo&, args::CmdBeginRendering&) override
    {
        begins.emplace_back(current.parameter_buffer, current.parameter_buffer + current.buffer_size);
    }

    void Process_vkCmdDraw(const ApiCallInfo&, args::CmdDraw&) override { draw_call_ids.push_back(current.call_id); }

    CallBytes                         current;
    std::vector<std::vector<uint8_t>> begins;
    std::vector<format::ApiCallId>    draw_call_ids;
};

class Rig : public StageRig
{
  public:
    Rig()
    {
        Connect({ &stage_ });
        AddNext(&details);
    }

    DetailLog details;

  private:
    VulkanStageIsolateDrawCall stage_;
};

// The three stages in the order that --isolate-draw-calls needs.
class ChainRig : public StageRig
{
  public:
    ChainRig() { Connect({ &draw_stage_, &render_pass_stage_, &command_buffer_stage_ }); }

  private:
    VulkanStageIsolateDrawCall      draw_stage_;
    VulkanStageIsolateRenderPass    render_pass_stage_;
    VulkanStageIsolateCommandBuffer command_buffer_stage_;
};

// One way to begin and end dynamic rendering, with the names that CallLog prints for it.
struct RenderingCalls
{
    std::string       begin_name;
    format::ApiCallId begin_id;
    std::string       end_name;
    format::ApiCallId end_id;
};

const std::vector<RenderingCalls> kRenderingCalls = {
    { "BeginRendering", format::ApiCall_vkCmdBeginRendering, "EndRendering", format::ApiCall_vkCmdEndRendering },
    { "BeginRenderingKHR",
      format::ApiCall_vkCmdBeginRenderingKHR,
      "EndRenderingKHR",
      format::ApiCall_vkCmdEndRenderingKHR },
};

constexpr format::HandleId kColorView = 90;
constexpr format::HandleId kDepthView = 91;

// A VkRenderingAttachmentInfo with no resolve, cleared to zero.
void PutRenderingAttachment(
    Bytes& bytes, format::HandleId view, VkImageLayout layout, VkAttachmentLoadOp load, VkAttachmentStoreOp store)
{
    bytes.Put<uint32_t>(VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO)
        .Put<uint32_t>(kNullStructPointer) // pNext
        .Put<format::HandleId>(view)
        .Put<uint32_t>(layout)
        .Put<uint32_t>(VK_RESOLVE_MODE_NONE)
        .Put<format::HandleId>(format::kNullHandleId) // resolveImageView
        .Put<uint32_t>(VK_IMAGE_LAYOUT_UNDEFINED)     // resolveImageLayout
        .Put<uint32_t>(load)
        .Put<uint32_t>(store)
        .Put<uint32_t>(kArrayPointer) // clearValue.color.uint32
        .Put<uint64_t>(1)
        .Put<uint64_t>(4)
        .Put<uint32_t>(0)
        .Put<uint32_t>(0)
        .Put<uint32_t>(0)
        .Put<uint32_t>(0);
}

// A VkRenderingInfo with two color attachments and one depth attachment. Each clears and does not store, like an
// attachment that the app draws once. The second color attachment has no view, so the stage must leave its ops alone.
// The pNext, when asked for, is a VkMultisampledRenderToSingleSampledInfoEXT.
Bytes EncodeRendering(format::HandleId command_buffer, VkRenderingFlags flags = 0, bool with_pnext = false)
{
    Bytes bytes;
    bytes.Put<format::HandleId>(command_buffer)
        .Put<uint32_t>(kStructPointer) // pRenderingInfo
        .Put<uint64_t>(1)
        .Put<uint32_t>(VK_STRUCTURE_TYPE_RENDERING_INFO);
    if (with_pnext)
    {
        bytes.Put<uint32_t>(kStructPointer)
            .Put<uint64_t>(2)
            .Put<uint32_t>(VK_STRUCTURE_TYPE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_INFO_EXT)
            .Put<uint32_t>(kNullStructPointer)
            .Put<uint32_t>(VK_TRUE)
            .Put<uint32_t>(VK_SAMPLE_COUNT_4_BIT);
    }
    else
    {
        bytes.Put<uint32_t>(kNullStructPointer);
    }
    bytes.Put<uint32_t>(flags)
        .Put<int32_t>(0) // renderArea.offset
        .Put<int32_t>(0)
        .Put<uint32_t>(4) // renderArea.extent
        .Put<uint32_t>(4)
        .Put<uint32_t>(1) // layerCount
        .Put<uint32_t>(0) // viewMask
        .Put<uint32_t>(2) // colorAttachmentCount
        .Put<uint32_t>(kStructArray)
        .Put<uint64_t>(3)
        .Put<uint64_t>(2);
    for (const format::HandleId view : { kColorView, format::kNullHandleId })
    {
        PutRenderingAttachment(bytes,
                               view,
                               VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                               VK_ATTACHMENT_LOAD_OP_CLEAR,
                               VK_ATTACHMENT_STORE_OP_DONT_CARE);
    }
    bytes.Put<uint32_t>(kStructPointer).Put<uint64_t>(4); // pDepthAttachment
    PutRenderingAttachment(bytes,
                           kDepthView,
                           VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
                           VK_ATTACHMENT_LOAD_OP_CLEAR,
                           VK_ATTACHMENT_STORE_OP_DONT_CARE);
    bytes.Put<uint32_t>(kNullStructPointer); // pStencilAttachment
    return bytes;
}

void BeginRendering(StageRig& rig, format::HandleId command_buffer)
{
    rig.Send(format::ApiCall_vkCmdBeginRendering, EncodeRendering(command_buffer));
}

void EndRendering(StageRig& rig, format::HandleId command_buffer)
{
    rig.Send(format::ApiCall_vkCmdEndRendering, EncodeEndRenderPass(command_buffer));
}

// The render pass that EncodeBeginRenderPass and EncodeBeginRenderPass2 name.
constexpr format::HandleId kRenderPass = 70;

// A VkAttachmentDescription, or the members of a VkAttachmentDescription2 after its pNext. The attachment clears and
// does not store, like an attachment that the app draws once.
void PutAttachment(Bytes& bytes, VkFormat format, VkAttachmentLoadOp stencil_load, VkImageLayout final_layout)
{
    bytes
        .Put<uint32_t>(0) // flags
        .Put<uint32_t>(format)
        .Put<uint32_t>(VK_SAMPLE_COUNT_1_BIT)
        .Put<uint32_t>(VK_ATTACHMENT_LOAD_OP_CLEAR)
        .Put<uint32_t>(VK_ATTACHMENT_STORE_OP_DONT_CARE)
        .Put<uint32_t>(stencil_load)
        .Put<uint32_t>(VK_ATTACHMENT_STORE_OP_DONT_CARE) // stencilStoreOp
        .Put<uint32_t>(VK_IMAGE_LAYOUT_UNDEFINED)        // initialLayout
        .Put<uint32_t>(final_layout);
}

// A subpass that names no attachment. The stage reads only the number of subpasses.
void PutSubpass(Bytes& bytes, bool version2)
{
    if (version2)
    {
        bytes.Put<uint32_t>(VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_2).Put<uint32_t>(kNullStructPointer);
    }
    bytes
        .Put<uint32_t>(0) // flags
        .Put<uint32_t>(VK_PIPELINE_BIND_POINT_GRAPHICS);
    if (version2)
    {
        bytes.Put<uint32_t>(0); // viewMask
    }
    bytes
        .Put<uint32_t>(0) // inputAttachmentCount
        .Put<uint32_t>(kNullStructArray)
        .Put<uint32_t>(0) // colorAttachmentCount
        .Put<uint32_t>(kNullStructArray)
        .Put<uint32_t>(kNullStructArray)   // pResolveAttachments
        .Put<uint32_t>(kNullStructPointer) // pDepthStencilAttachment
        .Put<uint32_t>(0)                  // preserveAttachmentCount
        .Put<uint32_t>(kNullArray);
}

// The ways in which a render pass of EncodeCreateRenderPass may differ.
struct RenderPassOptions
{
    bool     version2      = false;
    uint32_t subpass_count = 1;
    VkResult result        = VK_SUCCESS;

    // A version 1 VkRenderPassMultiviewCreateInfo, with a view offset for the app's one dependency.
    bool multiview = false;
};

// A VkRenderPassCreateInfo, or a VkRenderPassCreateInfo2, with a color attachment that moves to the present layout and
// a depth/stencil attachment. The version 2 depth/stencil attachment gives its stencil aspect layouts of its own. The
// app's one dependency orders the color writes before the end of the render pass.
Bytes EncodeCreateRenderPass(format::HandleId render_pass, const RenderPassOptions& options = {})
{
    const bool version2 = options.version2;

    Bytes bytes;
    bytes.Put<format::HandleId>(kDevice)
        .Put<uint32_t>(kStructPointer) // pCreateInfo
        .Put<uint64_t>(1)
        .Put<uint32_t>(version2 ? VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO_2
                                : VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO);
    if (options.multiview)
    {
        bytes
            .Put<uint32_t>(kStructPointer) // pNext
            .Put<uint64_t>(7)
            .Put<uint32_t>(VK_STRUCTURE_TYPE_RENDER_PASS_MULTIVIEW_CREATE_INFO)
            .Put<uint32_t>(kNullStructPointer)
            .Put<uint32_t>(1); // subpassCount
        PutArray(bytes, std::vector<uint32_t>{ 0b11 });
        bytes.Put<uint32_t>(1); // dependencyCount
        PutArray(bytes, std::vector<int32_t>{ 0 });
        bytes
            .Put<uint32_t>(0) // correlationMaskCount
            .Put<uint32_t>(kNullArray);
    }
    else
    {
        bytes.Put<uint32_t>(kNullStructPointer); // pNext
    }
    bytes
        .Put<uint32_t>(0) // flags
        .Put<uint32_t>(2) // attachmentCount
        .Put<uint32_t>(kStructArray)
        .Put<uint64_t>(2)
        .Put<uint64_t>(2);
    if (version2)
    {
        bytes.Put<uint32_t>(VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2).Put<uint32_t>(kNullStructPointer);
    }
    PutAttachment(bytes, VK_FORMAT_B8G8R8A8_UNORM, VK_ATTACHMENT_LOAD_OP_DONT_CARE, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    if (version2)
    {
        bytes.Put<uint32_t>(VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2)
            .Put<uint32_t>(kStructPointer)
            .Put<uint64_t>(3)
            .Put<uint32_t>(VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_STENCIL_LAYOUT)
            .Put<uint32_t>(kNullStructPointer)
            .Put<uint32_t>(VK_IMAGE_LAYOUT_UNDEFINED)
            .Put<uint32_t>(VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL);
    }
    PutAttachment(bytes,
                  VK_FORMAT_D24_UNORM_S8_UINT,
                  VK_ATTACHMENT_LOAD_OP_CLEAR,
                  VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);

    const uint32_t subpass_count = options.subpass_count;
    bytes.Put<uint32_t>(subpass_count).Put<uint32_t>(kStructArray).Put<uint64_t>(4).Put<uint64_t>(subpass_count);
    for (uint32_t i = 0; i < subpass_count; ++i)
    {
        PutSubpass(bytes, version2);
    }

    bytes
        .Put<uint32_t>(1) // dependencyCount
        .Put<uint32_t>(kStructArray)
        .Put<uint64_t>(5)
        .Put<uint64_t>(1);
    if (version2)
    {
        bytes.Put<uint32_t>(VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2).Put<uint32_t>(kNullStructPointer);
    }
    bytes
        .Put<uint32_t>(0)                   // srcSubpass
        .Put<uint32_t>(VK_SUBPASS_EXTERNAL) // dstSubpass
        .Put<uint32_t>(VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT)
        .Put<uint32_t>(VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT)
        .Put<uint32_t>(VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT)
        .Put<uint32_t>(0)  // dstAccessMask
        .Put<uint32_t>(0); // dependencyFlags
    if (version2)
    {
        bytes
            .Put<int32_t>(0)  // viewOffset
            .Put<uint32_t>(0) // correlatedViewMaskCount
            .Put<uint32_t>(kNullArray);
    }

    bytes
        .Put<uint32_t>(kNullStructPointer) // pAllocator
        .Put<uint32_t>(kHandlePointer)     // pRenderPass
        .Put<uint64_t>(6)
        .Put<format::HandleId>(render_pass)
        .Put<int32_t>(options.result);
    return bytes;
}

void CreateRenderPass(StageRig& rig)
{
    rig.Send(format::ApiCall_vkCreateRenderPass, EncodeCreateRenderPass(kRenderPass));
}

// The ops and layouts that DetailLog prints for the attachments of EncodeCreateRenderPass, as the app made them and
// as each clone changes them.
const std::string kAppAttachments   = " attachment clear/dont_care dont_care/dont_care undefined>present"
                                      " attachment clear/dont_care clear/dont_care undefined>depth_stencil";
const std::string kStoreAttachments = " attachment clear/store dont_care/store undefined>present"
                                      " attachment clear/store clear/store undefined>depth_stencil";
const std::string kLoadAttachments  = " attachment load/store load/store present>present"
                                      " attachment load/store load/store depth_stencil>depth_stencil";

const std::string kAppDependency = " dependency 0>external stages " +
                                   std::to_string(VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT) + " " +
                                   std::to_string(VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT) + " access " +
                                   std::to_string(VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT) + " 0";

// The split dependency covers the same stores and loads as the barrier of a dynamic rendering split. It also covers
// input attachment reads, because it replaces the implicit dependency from outside the render pass.
const std::string kSplitDependency =
    " dependency external>0 stages " +
    std::to_string(VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT) + " " +
    std::to_string(VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
                   VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT) +
    " access " + std::to_string(VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT) +
    " " +
    std::to_string(VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                   VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
                   VK_ACCESS_INPUT_ATTACHMENT_READ_BIT);

const std::string kFirstPart = " flags 0 color clear/store color clear/dont_care depth clear/store";
const std::string kLaterPart = " flags 0 color load/store color clear/dont_care depth load/store";

Bytes EncodeBeginQuery(format::HandleId command_buffer)
{
    Bytes bytes;
    bytes.Put<format::HandleId>(command_buffer)
        .Put<format::HandleId>(60) // queryPool
        .Put<uint32_t>(0)          // query
        .Put<uint32_t>(0);         // flags
    return bytes;
}

Bytes EncodeEndQuery(format::HandleId command_buffer)
{
    return Bytes().Put<format::HandleId>(command_buffer).Put<format::HandleId>(60).Put<uint32_t>(0);
}

Bytes EncodeBeginConditionalRendering(format::HandleId command_buffer)
{
    Bytes bytes;
    bytes.Put<format::HandleId>(command_buffer)
        .Put<uint32_t>(kStructPointer) // pConditionalRenderingBegin
        .Put<uint64_t>(1)
        .Put<uint32_t>(VK_STRUCTURE_TYPE_CONDITIONAL_RENDERING_BEGIN_INFO_EXT)
        .Put<uint32_t>(kNullStructPointer)
        .Put<format::HandleId>(61) // buffer
        .Put<uint64_t>(0)          // offset
        .Put<uint32_t>(0);         // flags
    return bytes;
}

// Also the bytes of vkCmdEndConditionalRenderingEXT.
Bytes EncodeCommandBufferOnly(format::HandleId command_buffer)
{
    return Bytes().Put<format::HandleId>(command_buffer);
}

// Also the bytes of vkCmdEndTransformFeedbackEXT. No counter buffers.
Bytes EncodeTransformFeedback(format::HandleId command_buffer)
{
    Bytes bytes;
    bytes.Put<format::HandleId>(command_buffer)
        .Put<uint32_t>(0) // firstCounterBuffer
        .Put<uint32_t>(0) // counterBufferCount
        .Put<uint32_t>(kNullArray)
        .Put<uint32_t>(kNullArray);
    return bytes;
}

// One way to open and close a scope inside an instance, with the names that CallLog prints for it.
struct ScopeCalls
{
    std::string       begin_name;
    format::ApiCallId begin_id;
    Bytes (*encode_begin)(format::HandleId);
    std::string       end_name;
    format::ApiCallId end_id;
    Bytes (*encode_end)(format::HandleId);
};

const std::vector<ScopeCalls> kScopeCalls = {
    { "BeginQuery",
      format::ApiCall_vkCmdBeginQuery,
      EncodeBeginQuery,
      "EndQuery",
      format::ApiCall_vkCmdEndQuery,
      EncodeEndQuery },
    { "BeginConditionalRenderingEXT",
      format::ApiCall_vkCmdBeginConditionalRenderingEXT,
      EncodeBeginConditionalRendering,
      "EndConditionalRenderingEXT",
      format::ApiCall_vkCmdEndConditionalRenderingEXT,
      EncodeCommandBufferOnly },
    { "BeginTransformFeedbackEXT",
      format::ApiCall_vkCmdBeginTransformFeedbackEXT,
      EncodeTransformFeedback,
      "EndTransformFeedbackEXT",
      format::ApiCall_vkCmdEndTransformFeedbackEXT,
      EncodeTransformFeedback },
};

// No color attachment locations.
Bytes EncodeSetRenderingAttachmentLocations(format::HandleId command_buffer)
{
    Bytes bytes;
    bytes.Put<format::HandleId>(command_buffer)
        .Put<uint32_t>(kStructPointer) // pLocationInfo
        .Put<uint64_t>(1)
        .Put<uint32_t>(VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_LOCATION_INFO)
        .Put<uint32_t>(kNullStructPointer)
        .Put<uint32_t>(0) // colorAttachmentCount
        .Put<uint32_t>(kNullArray);
    return bytes;
}

// Executes secondary command buffer 20.
Bytes EncodeExecuteCommands(format::HandleId command_buffer)
{
    Bytes bytes;
    bytes.Put<format::HandleId>(command_buffer).Put<uint32_t>(1);
    PutArray(bytes, std::vector<format::HandleId>{ 20 });
    return bytes;
}

} // namespace

TEST_CASE("Draw stage keeps an instance with one draw whole and makes it store", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    BeginRendering(rig, 10);
    rig.Draw(10);
    EndRendering(rig, 10);
    rig.End(10);

    // The stage cannot know at the begin whether more draws follow, so even a single part stores.
    CHECK(rig.log.lines == Lines{
                               "Allocate 1 2 primary 10",
                               "Begin 10 flags 0",
                               "BeginRendering 10",
                               "Draw 10",
                               "EndRendering 10",
                               "End 10",
                           });
    CHECK(rig.details.lines == Lines{ "BeginRendering" + kFirstPart });
}

TEST_CASE("Draw stage gives each draw an instance of its own", "[stage][isolate_draw]")
{
    for (const RenderingCalls& calls : kRenderingCalls)
    {
        INFO(calls.begin_name);

        Rig rig;
        rig.Allocate({ 10 });
        rig.Begin(10);
        rig.Send(calls.begin_id, EncodeRendering(10));
        rig.Draw(10);
        rig.Draw(10);
        rig.Draw(10);
        rig.Send(calls.end_id, EncodeEndRenderPass(10));
        rig.End(10);

        // Each split ends the instance the way that it began. No instance follows the last draw.
        CHECK(rig.log.lines == Lines{
                                   "Allocate 1 2 primary 10",
                                   "Begin 10 flags 0",
                                   calls.begin_name + " 10",
                                   "Draw 10",
                                   calls.end_name + " 10",
                                   "PipelineBarrier 10",
                                   calls.begin_name + " 10",
                                   "Draw 10",
                                   calls.end_name + " 10",
                                   "PipelineBarrier 10",
                                   calls.begin_name + " 10",
                                   "Draw 10",
                                   calls.end_name + " 10",
                                   "End 10",
                               });

        const std::string barrier = rig.details.lines[1];
        CHECK(rig.details.lines == Lines{
                                       calls.begin_name + kFirstPart,
                                       barrier,
                                       calls.begin_name + kLaterPart,
                                       barrier,
                                       calls.begin_name + kLaterPart,
                                   });
    }
}

TEST_CASE("Draw stage sends the commands between two draws with the second draw", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    BeginRendering(rig, 10);
    rig.Draw(10);
    rig.SetViewport(10);
    rig.Draw(10);
    EndRendering(rig, 10);
    rig.End(10);

    // The viewport serves the second draw, so it opens the second part.
    CHECK(rig.log.lines == Lines{
                               "Allocate 1 2 primary 10",
                               "Begin 10 flags 0",
                               "BeginRendering 10",
                               "Draw 10",
                               "EndRendering 10",
                               "PipelineBarrier 10",
                               "BeginRendering 10",
                               "SetViewport 10 640x480 320x240",
                               "Draw 10",
                               "EndRendering 10",
                               "End 10",
                           });
}

TEST_CASE("Draw stage orders the stores of a part before the loads of the next part", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    BeginRendering(rig, 10);
    rig.Draw(10);
    rig.Draw(10);

    // The stores run in color output and late fragment tests. The loads run in color output and early fragment
    // tests, and the draw after them reads and writes in all three stages.
    const VkPipelineStageFlags store_stages =
        VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
    const VkPipelineStageFlags load_stages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                                             VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
                                             VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
    const VkAccessFlags store_access =
        VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    const VkAccessFlags load_access = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                                      VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
                                      VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

    REQUIRE(rig.details.lines.size() == 3);
    CHECK(rig.details.lines[1] == "PipelineBarrier stages " + std::to_string(store_stages) + " " +
                                      std::to_string(load_stages) + " flags 0 memory " + std::to_string(store_access) +
                                      " " + std::to_string(load_access) + " buffers 0 images 0");
}

TEST_CASE("Draw stage begins each part with the flags and pNext of the app's begin", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    rig.Send(format::ApiCall_vkCmdBeginRendering,
             EncodeRendering(10, VK_RENDERING_ENABLE_LEGACY_DITHERING_BIT_EXT, true));
    rig.Draw(10);
    rig.Draw(10);

    // The stage decodes the app's whole begin again, so nothing but the ops changes.
    const std::string flags_and_pnext =
        " flags " + std::to_string(VK_RENDERING_ENABLE_LEGACY_DITHERING_BIT_EXT) + " pNext " +
        std::to_string(VK_STRUCTURE_TYPE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_INFO_EXT);

    REQUIRE(rig.details.lines.size() == 3);
    CHECK(rig.details.lines[0] ==
          "BeginRendering" + flags_and_pnext + " color clear/store color clear/dont_care depth clear/store");
    CHECK(rig.details.lines[2] ==
          "BeginRendering" + flags_and_pnext + " color load/store color clear/dont_care depth load/store");
}

TEST_CASE("Draw stage keeps its own copy of the bytes of the app's begin", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);

    // The file processor reuses its buffer for the next block, so the bytes change after the call returns.
    Bytes begin = EncodeRendering(10);
    rig.Send(format::ApiCall_vkCmdBeginRendering, begin);
    std::fill(begin.data.begin(), begin.data.end(), uint8_t{ 0xAB });

    rig.Draw(10);
    rig.Draw(10);

    REQUIRE(rig.details.lines.size() == 3);
    CHECK(rig.details.lines[2] == "BeginRendering" + kLaterPart);
}

TEST_CASE("Draw stage gives the next stage the bytes of the copy, then the bytes of the app call",
          "[stage][isolate_draw]")
{
    RenderingBytesProbe probe;

    Rig rig;
    rig.AddNext(&probe);
    rig.Allocate({ 10 });
    rig.Begin(10);
    const Bytes begin = EncodeRendering(10);
    rig.Send(format::ApiCall_vkCmdBeginRendering, begin);
    rig.Draw(10);
    rig.Draw(10);

    // A next stage that keeps the bytes of the begin sees the app's begin both times.
    REQUIRE(probe.begins.size() == 2);
    CHECK(probe.begins[0] == begin.data);
    CHECK(probe.begins[1] == begin.data);

    // The second draw performs the split, and the next stage must see its bytes again when it gets the draw.
    CHECK(probe.draw_call_ids ==
          std::vector<format::ApiCallId>{ format::ApiCall_vkCmdDraw, format::ApiCall_vkCmdDraw });
}

TEST_CASE("Draw stage does not split draws outside dynamic rendering of a primary", "[stage][isolate_draw]")
{
    Rig rig;

    SECTION("legacy render pass")
    {
        rig.Allocate({ 10 });
        rig.Begin(10);
        rig.BeginRenderPass(10);
        rig.Draw(10);
        rig.Draw(10);
        rig.EndRenderPass(10);

        CHECK(rig.log.lines == Lines{
                                   "Allocate 1 2 primary 10",
                                   "Begin 10 flags 0",
                                   "BeginRenderPass 10",
                                   "Draw 10",
                                   "Draw 10",
                                   "EndRenderPass 10",
                               });
    }

    SECTION("secondary command buffer")
    {
        // The render pass stage splits only primaries, so a split here would isolate nothing.
        rig.Allocate({ 11 }, VK_COMMAND_BUFFER_LEVEL_SECONDARY);
        BeginRendering(rig, 11);
        rig.Draw(11);
        rig.Draw(11);
        EndRendering(rig, 11);

        CHECK(rig.log.lines == Lines{
                                   "Allocate 1 2 secondary 11",
                                   "BeginRendering 11",
                                   "Draw 11",
                                   "Draw 11",
                                   "EndRendering 11",
                               });
        CHECK(rig.details.lines ==
              Lines{ "BeginRendering flags 0 color clear/dont_care color clear/dont_care depth clear/dont_care" });
    }
}

TEST_CASE("Draw stage does not split before the first draw of the next instance", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    BeginRendering(rig, 10);
    rig.Draw(10);
    EndRendering(rig, 10);
    BeginRendering(rig, 10);
    rig.Draw(10);
    EndRendering(rig, 10);
    rig.End(10);

    // The last draw of the first instance leaves a mark. A split at the next draw would form a part with no draw.
    CHECK(rig.log.lines == Lines{
                               "Allocate 1 2 primary 10",
                               "Begin 10 flags 0",
                               "BeginRendering 10",
                               "Draw 10",
                               "EndRendering 10",
                               "BeginRendering 10",
                               "Draw 10",
                               "EndRendering 10",
                               "End 10",
                           });
}

TEST_CASE("Draw stage does not split after the instance ends", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    BeginRendering(rig, 10);
    rig.Draw(10);
    EndRendering(rig, 10);
    rig.CopyBuffer(10);
    rig.BeginRenderPass(10);
    rig.Draw(10);
    rig.Draw(10);
    rig.EndRenderPass(10);
    rig.End(10);

    // A split here would end a dynamic rendering instance that is already closed.
    CHECK(rig.log.lines == Lines{
                               "Allocate 1 2 primary 10",
                               "Begin 10 flags 0",
                               "BeginRendering 10",
                               "Draw 10",
                               "EndRendering 10",
                               "CopyBuffer 10",
                               "BeginRenderPass 10",
                               "Draw 10",
                               "Draw 10",
                               "EndRenderPass 10",
                               "End 10",
                           });
}

TEST_CASE("Draw stage starts each recording outside an instance", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    BeginRendering(rig, 10);
    rig.Draw(10);

    // The app resets the command buffer inside the instance and records it again without one.
    rig.ResetCommandBuffer(10);
    rig.log.lines.clear();
    rig.Begin(10);
    rig.Draw(10);
    rig.Draw(10);

    CHECK(rig.log.lines == Lines{ "Begin 10 flags 0", "Draw 10", "Draw 10" });
}

TEST_CASE("Isolate stages give each draw of dynamic rendering a submit, and each barrier one too",
          "[stage][isolate_draw][chain]")
{
    ChainRig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    BeginRendering(rig, 10);
    rig.Draw(10);
    rig.Draw(10);
    EndRendering(rig, 10);
    rig.End(10);

    // The render pass stage counts the barrier as work, so the barrier gets a part between the two draws.
    CHECK(rig.log.lines == Lines{
                               "Allocate 1 2 primary 10",
                               "Begin 10 flags 0",
                               "BeginRendering 10",
                               "Draw 10",
                               "EndRendering 10",
                               "End 10",
                               "Allocate 1 2 primary S1",
                               "Begin S1 flags 0",
                               "PipelineBarrier S1",
                               "End S1",
                               "Allocate 1 2 primary S2",
                               "Begin S2 flags 0",
                               "BeginRendering S2",
                               "Draw S2",
                               "EndRendering S2",
                               "End S2",
                           });

    CHECK(rig.SubmitLines({ { .command_buffers = { 10 } } }) ==
          Lines{ "Submit [10] count 1", "Submit [S1] count 1", "Submit [S2] count 1" });
}

// Render passes

TEST_CASE("Draw stage makes a store clone and a load clone of a render pass with one subpass", "[stage][isolate_draw]")
{
    Rig rig;
    CreateRenderPass(rig);

    // The app's render pass comes first. Render passes are compatible only with equal dependencies, so all three get
    // the split dependency.
    CHECK(rig.details.lines == Lines{
                                   "CreateRenderPass 70" + kAppAttachments + kAppDependency + kSplitDependency,
                                   "CreateRenderPass R1" + kStoreAttachments + kAppDependency + kSplitDependency,
                                   "CreateRenderPass R2" + kLoadAttachments + kAppDependency + kSplitDependency,
                               });
}

TEST_CASE("Draw stage clones a version 2 render pass with the layouts of its stencil aspect", "[stage][isolate_draw]")
{
    const auto [name, call_id] =
        GENERATE(std::pair{ std::string("CreateRenderPass2"), format::ApiCall_vkCreateRenderPass2 },
                 std::pair{ std::string("CreateRenderPass2KHR"), format::ApiCall_vkCreateRenderPass2KHR });
    INFO(name);

    Rig rig;
    rig.Send(call_id, EncodeCreateRenderPass(kRenderPass, { .version2 = true }));

    // The load clone starts the stencil aspect in its final layout too.
    CHECK(rig.details.lines ==
          Lines{
              name + " 70" + kAppAttachments + " stencil undefined>stencil" + kAppDependency + kSplitDependency,
              name + " R1" + kStoreAttachments + " stencil undefined>stencil" + kAppDependency + kSplitDependency,
              name + " R2" + kLoadAttachments + " stencil stencil>stencil" + kAppDependency + kSplitDependency,
          });
}

TEST_CASE("Draw stage does not clone a render pass with two subpasses or one that the capture failed to create",
          "[stage][isolate_draw]")
{
    Rig rig;

    SECTION("two subpasses")
    {
        rig.Send(format::ApiCall_vkCreateRenderPass, EncodeCreateRenderPass(kRenderPass, { .subpass_count = 2 }));
    }

    SECTION("failed")
    {
        rig.Send(format::ApiCall_vkCreateRenderPass,
                 EncodeCreateRenderPass(kRenderPass, { .result = VK_ERROR_OUT_OF_HOST_MEMORY }));
    }

    // No instance begins a clone, so the app's render pass keeps its own dependencies.
    REQUIRE(rig.details.lines.size() == 1);
    CHECK(rig.details.lines[0].rfind("CreateRenderPass 70 ", 0) == 0);
    CHECK(rig.details.lines[0].find(" dependency external>0") == std::string::npos);
}

TEST_CASE("Draw stage destroys the clones with the render pass", "[stage][isolate_draw]")
{
    Rig rig;
    CreateRenderPass(rig);
    rig.details.lines.clear();
    rig.Send(
        format::ApiCall_vkDestroyRenderPass,
        Bytes().Put<format::HandleId>(kDevice).Put<format::HandleId>(kRenderPass).Put<uint32_t>(kNullStructPointer));

    CHECK(rig.details.lines == Lines{ "DestroyRenderPass 70", "DestroyRenderPass R1", "DestroyRenderPass R2" });
}

TEST_CASE("Draw stage gives each draw of a render pass an instance of its own", "[stage][isolate_draw]")
{
    for (const RenderPassCalls& calls : kRenderPassCalls)
    {
        if (calls.begin_name.rfind("BeginRenderPass", 0) != 0)
        {
            continue;
        }
        INFO(calls.begin_name);

        Rig rig;
        CreateRenderPass(rig);
        rig.Allocate({ 10 });
        rig.Begin(10);
        rig.Send(calls.begin_id, calls.encode_begin(10));
        rig.Draw(10);
        rig.Draw(10);
        rig.Draw(10);
        rig.Send(calls.end_id, calls.encode_end(10));
        rig.End(10);

        // The load clone orders each part after the one before it, so no barrier sits between them.
        CHECK(rig.log.lines == Lines{
                                   "Allocate 1 2 primary 10",
                                   "Begin 10 flags 0",
                                   calls.begin_name + " 10",
                                   "Draw 10",
                                   calls.end_name + " 10",
                                   calls.begin_name + " 10",
                                   "Draw 10",
                                   calls.end_name + " 10",
                                   calls.begin_name + " 10",
                                   "Draw 10",
                                   calls.end_name + " 10",
                                   "End 10",
                               });

        rig.details.lines.erase(rig.details.lines.begin(), rig.details.lines.begin() + 3);
        CHECK(rig.details.lines == Lines{
                                       calls.begin_name + " R1",
                                       calls.begin_name + " R2",
                                       calls.begin_name + " R2",
                                   });
    }
}

TEST_CASE("Isolate stages give each draw of a render pass a submit", "[stage][isolate_draw][chain]")
{
    ChainRig rig;
    CreateRenderPass(rig);
    rig.Allocate({ 10 });
    rig.Begin(10);
    rig.BeginRenderPass(10);
    rig.Draw(10);
    rig.Draw(10);
    rig.EndRenderPass(10);
    rig.End(10);

    // Without a barrier between the parts, each part holds one draw and nothing else.
    CHECK(rig.log.lines == Lines{
                               "Allocate 1 2 primary 10",
                               "Begin 10 flags 0",
                               "BeginRenderPass 10",
                               "Draw 10",
                               "EndRenderPass 10",
                               "End 10",
                               "Allocate 1 2 primary S1",
                               "Begin S1 flags 0",
                               "BeginRenderPass S1",
                               "Draw S1",
                               "EndRenderPass S1",
                               "End S1",
                           });

    CHECK(rig.SubmitLines({ { .command_buffers = { 10 } } }) == Lines{ "Submit [10] count 1", "Submit [S1] count 1" });
}

// Where the stage does not split

TEST_CASE("Draw stage holds a split back while a scope that began inside the instance is open", "[stage][isolate_draw]")
{
    for (const ScopeCalls& calls : kScopeCalls)
    {
        INFO(calls.begin_name);

        Rig rig;
        rig.Allocate({ 10 });
        rig.Begin(10);
        BeginRendering(rig, 10);
        rig.Draw(10);
        rig.Send(calls.begin_id, calls.encode_begin(10));
        rig.Draw(10);
        rig.Draw(10);
        rig.Send(calls.end_id, calls.encode_end(10));
        rig.Draw(10);
        EndRendering(rig, 10);

        // The scope opens the second part, its draws and its end stay there, and the first command after it splits.
        CHECK(rig.log.lines == Lines{
                                   "Allocate 1 2 primary 10",
                                   "Begin 10 flags 0",
                                   "BeginRendering 10",
                                   "Draw 10",
                                   "EndRendering 10",
                                   "PipelineBarrier 10",
                                   "BeginRendering 10",
                                   calls.begin_name + " 10",
                                   "Draw 10",
                                   "Draw 10",
                                   calls.end_name + " 10",
                                   "EndRendering 10",
                                   "PipelineBarrier 10",
                                   "BeginRendering 10",
                                   "Draw 10",
                                   "EndRendering 10",
                               });
    }
}

TEST_CASE("Draw stage splits inside a scope that began outside the instance", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    rig.Send(format::ApiCall_vkCmdBeginQuery, EncodeBeginQuery(10));
    BeginRendering(rig, 10);
    rig.Draw(10);
    rig.Draw(10);
    EndRendering(rig, 10);
    rig.Send(format::ApiCall_vkCmdEndQuery, EncodeEndQuery(10));

    // A query that began outside the instance ends outside it too, so the parts may split it.
    CHECK(rig.log.lines == Lines{
                               "Allocate 1 2 primary 10",
                               "Begin 10 flags 0",
                               "BeginQuery 10",
                               "BeginRendering 10",
                               "Draw 10",
                               "EndRendering 10",
                               "PipelineBarrier 10",
                               "BeginRendering 10",
                               "Draw 10",
                               "EndRendering 10",
                               "EndQuery 10",
                           });
}

TEST_CASE("Draw stage starts each instance with no open scope", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    BeginRendering(rig, 10);
    rig.Send(format::ApiCall_vkCmdBeginQuery, EncodeBeginQuery(10));
    rig.Draw(10);
    EndRendering(rig, 10);
    rig.log.lines.clear();
    BeginRendering(rig, 10);
    rig.Draw(10);
    rig.Draw(10);

    // The app broke a Vulkan rule when it left the query open, but that must not stop the splits of later instances.
    CHECK(rig.log.lines == Lines{
                               "BeginRendering 10",
                               "Draw 10",
                               "EndRendering 10",
                               "PipelineBarrier 10",
                               "BeginRendering 10",
                               "Draw 10",
                           });
}

TEST_CASE("Draw stage keeps a dynamic rendering instance that suspends or resumes whole", "[stage][isolate_draw]")
{
    const VkRenderingFlags flags = GENERATE(VK_RENDERING_SUSPENDING_BIT, VK_RENDERING_RESUMING_BIT);

    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    rig.Send(format::ApiCall_vkCmdBeginRendering, EncodeRendering(10, flags));
    rig.Draw(10);
    rig.Draw(10);
    EndRendering(rig, 10);

    // The begin passes through untouched, because no later part needs what it stores.
    CHECK(rig.log.lines == Lines{
                               "Allocate 1 2 primary 10",
                               "Begin 10 flags 0",
                               "BeginRendering 10",
                               "Draw 10",
                               "Draw 10",
                               "EndRendering 10",
                           });
    CHECK(rig.details.lines == Lines{ "BeginRendering flags " + std::to_string(flags) +
                                      " color clear/dont_care color clear/dont_care depth clear/dont_care" });
}

TEST_CASE("Draw stage stops splitting an instance that sets local read state", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    BeginRendering(rig, 10);
    rig.Draw(10);
    rig.Send(format::ApiCall_vkCmdSetRenderingAttachmentLocations, EncodeSetRenderingAttachmentLocations(10));
    rig.Draw(10);
    rig.Draw(10);
    EndRendering(rig, 10);

    // The state serves the draws after it, so it opens the second part, and those draws stay together.
    CHECK(rig.log.lines == Lines{
                               "Allocate 1 2 primary 10",
                               "Begin 10 flags 0",
                               "BeginRendering 10",
                               "Draw 10",
                               "EndRendering 10",
                               "PipelineBarrier 10",
                               "BeginRendering 10",
                               "SetRenderingAttachmentLocations 10",
                               "Draw 10",
                               "Draw 10",
                               "EndRendering 10",
                           });
}

TEST_CASE("Draw stage gives each vkCmdExecuteCommands of an instance a part of its own", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Allocate({ 10 });
    rig.Begin(10);
    rig.Send(format::ApiCall_vkCmdBeginRendering,
             EncodeRendering(10, VK_RENDERING_CONTENTS_SECONDARY_COMMAND_BUFFERS_BIT));
    rig.Send(format::ApiCall_vkCmdExecuteCommands, EncodeExecuteCommands(10));
    rig.Send(format::ApiCall_vkCmdExecuteCommands, EncodeExecuteCommands(10));
    EndRendering(rig, 10);

    CHECK(rig.log.lines == Lines{
                               "Allocate 1 2 primary 10",
                               "Begin 10 flags 0",
                               "BeginRendering 10",
                               "ExecuteCommands 10",
                               "EndRendering 10",
                               "PipelineBarrier 10",
                               "BeginRendering 10",
                               "ExecuteCommands 10",
                               "EndRendering 10",
                           });
}

TEST_CASE("Draw stage gives each render pass a view offset for the split dependency", "[stage][isolate_draw]")
{
    Rig rig;
    rig.Send(format::ApiCall_vkCreateRenderPass, EncodeCreateRenderPass(kRenderPass, { .multiview = true }));

    // The multiview info must list as many view offsets as the create info lists dependencies.
    CHECK(rig.details.lines ==
          Lines{
              "CreateRenderPass 70" + kAppAttachments + " view offsets 0 0" + kAppDependency + kSplitDependency,
              "CreateRenderPass R1" + kStoreAttachments + " view offsets 0 0" + kAppDependency + kSplitDependency,
              "CreateRenderPass R2" + kLoadAttachments + " view offsets 0 0" + kAppDependency + kSplitDependency,
          });
}
