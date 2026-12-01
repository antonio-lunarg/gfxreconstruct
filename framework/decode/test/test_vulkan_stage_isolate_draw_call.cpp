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

using namespace stage_test;

namespace
{

// Prints what CallLog leaves out: the flags, pNext and attachment ops of each dynamic rendering begin, and the masks
// of each pipeline barrier.
class RenderingDetails : public VulkanConsumer
{
  public:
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

    RenderingDetails details;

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

const std::string kFirstPart = " flags 0 color clear/store color clear/dont_care depth clear/store";
const std::string kLaterPart = " flags 0 color load/store color clear/dont_care depth load/store";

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
