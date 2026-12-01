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

#ifndef GFXRECON_DECODE_VULKAN_STAGE_ISOLATE_DRAW_CALL_H
#define GFXRECON_DECODE_VULKAN_STAGE_ISOLATE_DRAW_CALL_H

#include "generated/generated_vulkan_stage_command_buffer.h"

#include <span>
#include <unordered_map>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

/// This stage ends the render pass instance after each draw and begins it again, so each draw runs in an instance of
/// its own. All instances stay in the app's command buffer, and VulkanStageIsolateRenderPass then puts each one in a
/// command buffer of its own. The stage splits dynamic rendering instances, and instances of render passes with one
/// subpass, in primary command buffers.
class VulkanStageIsolateDrawCall : public VulkanStageCommandBuffer
{
  public:
    // Command buffers

    void Process_vkAllocateCommandBuffers(const ApiCallInfo& call_info, args::AllocateCommandBuffers& args) override;
    void Process_vkFreeCommandBuffers(const ApiCallInfo& call_info, args::FreeCommandBuffers& args) override;
    void Process_vkDestroyCommandPool(const ApiCallInfo& call_info, args::DestroyCommandPool& args) override;
    void Process_vkBeginCommandBuffer(const ApiCallInfo& call_info, args::BeginCommandBuffer& args) override;

    // OnCommand performs a pending split, so a command between two draws goes with the second draw.
    void OnCommand(const ApiCallInfo& call_info, format::HandleId& command_buffer_id) override;

    // OnDraw performs a pending split and then marks a new one, which the next command inside the instance performs.
    void OnDraw(const ApiCallInfo& call_info, format::HandleId& command_buffer_id) override;

    // Render passes

    // A begin can name a clone only after the clone exists, so each create override also creates the two clones of
    // a render pass with one subpass.
    void Process_vkCreateRenderPass(const ApiCallInfo& call_info, args::CreateRenderPass& args) override;
    void Process_vkCreateRenderPass2(const ApiCallInfo& call_info, args::CreateRenderPass2& args) override;
    void Process_vkCreateRenderPass2KHR(const ApiCallInfo& call_info, args::CreateRenderPass2KHR& args) override;
    void Process_vkDestroyRenderPass(const ApiCallInfo& call_info, args::DestroyRenderPass& args) override;

    void Process_vkCmdBeginRenderPass(const ApiCallInfo& call_info, args::CmdBeginRenderPass& args) override;
    void Process_vkCmdBeginRenderPass2(const ApiCallInfo& call_info, args::CmdBeginRenderPass2& args) override;
    void Process_vkCmdBeginRenderPass2KHR(const ApiCallInfo& call_info, args::CmdBeginRenderPass2KHR& args) override;
    void Process_vkCmdEndRenderPass(const ApiCallInfo& call_info, args::CmdEndRenderPass& args) override;
    void Process_vkCmdEndRenderPass2(const ApiCallInfo& call_info, args::CmdEndRenderPass2& args) override;
    void Process_vkCmdEndRenderPass2KHR(const ApiCallInfo& call_info, args::CmdEndRenderPass2KHR& args) override;

    // Dynamic rendering

    void Process_vkCmdBeginRendering(const ApiCallInfo& call_info, args::CmdBeginRendering& args) override;
    void Process_vkCmdBeginRenderingKHR(const ApiCallInfo& call_info, args::CmdBeginRenderingKHR& args) override;
    void Process_vkCmdEndRendering(const ApiCallInfo& call_info, args::CmdEndRendering& args) override;
    void Process_vkCmdEndRenderingKHR(const ApiCallInfo& call_info, args::CmdEndRenderingKHR& args) override;
    void Process_vkCmdEndRendering2EXT(const ApiCallInfo& call_info, args::CmdEndRendering2EXT& args) override;
    void Process_vkCmdEndRendering2KHR(const ApiCallInfo& call_info, args::CmdEndRendering2KHR& args) override;

  private:
    /// An Instance holds what the stage knows about the render pass instance of one primary command buffer.
    struct Instance
    {
        format::HandleId pool_id = format::kNullHandleId;

        // Whether an instance that the stage can split is open. Draws outside one are not split.
        bool active = false;

        // A draw marks a split, and the next command inside the instance performs it. A closed instance ignores the
        // mark, so no empty instance follows the last draw. Each begin clears it.
        bool split_pending = false;

        // A copy of the app's begin, which each later part sends again. The decoded args die at the end of the
        // block, so the stage keeps the bytes.
        format::ApiCallId    begin_call_id = format::ApiCallId::ApiCall_Unknown;
        std::vector<uint8_t> begin_bytes;
    };

    /// The clones of an app render pass with one subpass. The first part of an instance begins the store clone, and
    /// each later part begins the load clone.
    struct RenderPassClones
    {
        format::HandleId store_id = format::kNullHandleId;
        format::HandleId load_id  = format::kNullHandleId;
    };

    // CopyEditor decodes a copy of an app call and lets its overrides edit the fresh args before they forward them
    // through the stage. It sits outside the chain and sees only copies, so the stage's own Process_vk* methods see
    // only app calls.
    class CopyEditor : public VulkanConsumer
    {
      public:
        explicit CopyEditor(VulkanStageIsolateDrawCall& stage) : stage_(stage) {}

        // Send decodes the bytes into this consumer. Call it only from a Process_vk* method of the stage, for the
        // same reason as Emit.
        void Send(format::ApiCallId call_id, const ApiCallInfo& call_info, std::span<const uint8_t> bytes);

        // The next consumers get the bytes of the copy while they process it, because a next stage may keep them.
        void SetCurrentCallBytes(const CallBytes& call_bytes) override;

      protected:
        VulkanStageIsolateDrawCall& stage_;
    };

    // Each part after the first must start from what the part before it stored. So Rebegin sends the app's saved
    // begin again with every attachment loaded and stored, through the load clone of a render pass or through the ops
    // of dynamic rendering.
    class Rebegin : public CopyEditor
    {
      public:
        using CopyEditor::CopyEditor;

        void Process_vkCmdBeginRenderPass(const ApiCallInfo& call_info, args::CmdBeginRenderPass& args) override;
        void Process_vkCmdBeginRenderPass2(const ApiCallInfo& call_info, args::CmdBeginRenderPass2& args) override;
        void Process_vkCmdBeginRenderPass2KHR(const ApiCallInfo&            call_info,
                                              args::CmdBeginRenderPass2KHR& args) override;
        void Process_vkCmdBeginRendering(const ApiCallInfo& call_info, args::CmdBeginRendering& args) override;
        void Process_vkCmdBeginRenderingKHR(const ApiCallInfo& call_info, args::CmdBeginRenderingKHR& args) override;

      private:
        template <typename ArgsT>
        void ProcessBeginRenderPass(const ApiCallInfo& call_info, ArgsT& args);
    };

    // A render pass keeps its load and store ops in the VkRenderPass, so a begin cannot change them. Each part of an
    // instance therefore begins a render pass with other ops. CloneRenderPass makes those render passes from a copy
    // of the app's create call, because the copy keeps everything else as the app made it, and render pass
    // compatibility with the app's pipelines and framebuffers needs that.
    class CloneRenderPass : public CopyEditor
    {
      public:
        using CopyEditor::CopyEditor;

        // The decoder passes only the copy to the override, so the stage sets these members before each call to Send.
        format::HandleId clone_id = format::kNullHandleId;

        // True for the load clone, which every part after the first begins. It loads what the part before stored, and
        // depends on that part. False for the store clone, which only the first part begins, so it keeps the app's
        // load ops.
        bool load = false;

        void Process_vkCreateRenderPass(const ApiCallInfo& call_info, args::CreateRenderPass& args) override;
        void Process_vkCreateRenderPass2(const ApiCallInfo& call_info, args::CreateRenderPass2& args) override;
        void Process_vkCreateRenderPass2KHR(const ApiCallInfo& call_info, args::CreateRenderPass2KHR& args) override;

      private:
        template <typename ArgsT>
        void ProcessCreateRenderPass(const ApiCallInfo& call_info, ArgsT& args);
    };

    template <typename ArgsT>
    void ProcessCreateRenderPass(const ApiCallInfo& call_info, ArgsT& args);

    // The first part begins the store clone, because each later part loads what it stores.
    template <typename ArgsT>
    void ProcessBeginRenderPass(const ApiCallInfo& call_info, ArgsT& args);

    // The first part stores its attachments, because the stage cannot know yet whether more draws follow.
    template <typename ArgsT>
    void ProcessBeginRendering(const ApiCallInfo& call_info, ArgsT& args);

    // ProcessEnd closes the instance, so the split that the last draw marked never happens.
    template <typename ArgsT>
    void ProcessEnd(const ApiCallInfo& call_info, ArgsT& args);

    // Call Open only from the Process_vk* method of the app's begin, because Open saves the bytes of the current call.
    void Open(Instance& instance);

    // Returns the instance of a tracked command buffer, and nullptr for a command buffer that the stage does not
    // track, such as a secondary.
    Instance* FindInstance(format::HandleId command_buffer_id);

    // Returns the instance of a tracked command buffer while it is open, and nullptr otherwise.
    Instance* FindActiveInstance(format::HandleId command_buffer_id);

    // Returns the clones of an app render pass, and nullptr for a render pass that the stage did not clone.
    const RenderPassClones* FindClones(format::HandleId render_pass_id) const;

    // Split ends the instance and begins it again, so the command that follows starts a part of its own.
    void Split(format::HandleId command_buffer_id, Instance& instance, const ApiCallInfo& call_info);

    // Synthetic ids set the top bit. Capture ids count up from 1 and never reach it, so the two never collide.
    static constexpr format::HandleId kSyntheticBit = 1ull << 63;

    format::HandleId next_synthetic_id_ = 0;

    // The map holds the instance of each primary command buffer of the app, keyed by the app's id.
    std::unordered_map<format::HandleId, Instance> command_buffer_to_instance_map_;

    // The map holds the clones of each app render pass with one subpass, keyed by the app's id.
    std::unordered_map<format::HandleId, RenderPassClones> render_pass_to_clones_map_;

    Rebegin         rebegin_{ *this };
    CloneRenderPass clone_{ *this };
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_STAGE_ISOLATE_DRAW_CALL_H
