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
/// command buffer of its own. The stage splits dynamic rendering instances of primary command buffers.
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

        // Whether a dynamic rendering instance is open. Draws outside one are not split.
        bool active = false;

        // A draw marks a split, and the next command inside the instance performs it. A closed instance ignores the
        // mark, so no empty instance follows the last draw. Each begin clears it.
        bool split_pending = false;

        // A copy of the app's begin, which each later part sends again. The decoded args die at the end of the
        // block, so the stage keeps the bytes.
        format::ApiCallId    begin_call_id = format::ApiCallId::ApiCall_Unknown;
        std::vector<uint8_t> begin_bytes;
    };

    // Rebegin decodes the saved begin of an instance and sends it on with every attachment loaded and stored. It sits
    // outside the chain and sees only copies, so the stage's own Process_vk* methods see only app calls.
    class Rebegin : public VulkanConsumer
    {
      public:
        explicit Rebegin(VulkanStageIsolateDrawCall& stage) : stage_(stage) {}

        // Send decodes the bytes into this consumer, which forwards the edited call through the stage. Call it only
        // from a Process_vk* method of the stage, for the same reason as Emit.
        void Send(format::ApiCallId call_id, const ApiCallInfo& call_info, std::span<const uint8_t> bytes);

        // The next consumers get the bytes of the copy while they process it, because a next stage may keep them.
        void SetCurrentCallBytes(const CallBytes& call_bytes) override;

        void Process_vkCmdBeginRendering(const ApiCallInfo& call_info, args::CmdBeginRendering& args) override;
        void Process_vkCmdBeginRenderingKHR(const ApiCallInfo& call_info, args::CmdBeginRenderingKHR& args) override;

      private:
        VulkanStageIsolateDrawCall& stage_;
    };

    // ProcessBeginRendering saves the app's begin and makes the first part store its attachments.
    template <typename ArgsT>
    void ProcessBeginRendering(const ApiCallInfo& call_info, ArgsT& args);

    // ProcessEndRendering closes the instance.
    template <typename ArgsT>
    void ProcessEndRendering(const ApiCallInfo& call_info, ArgsT& args);

    // Returns the instance of a tracked command buffer, and nullptr for a command buffer that the stage does not
    // track, such as a secondary.
    Instance* FindInstance(format::HandleId command_buffer_id);

    // Returns the instance of a tracked command buffer while it is open, and nullptr otherwise.
    Instance* FindActiveInstance(format::HandleId command_buffer_id);

    // Split ends the instance and begins it again, so the command that follows starts a part of its own.
    void Split(format::HandleId command_buffer_id, Instance& instance, const ApiCallInfo& call_info);

    // The map holds the instance of each primary command buffer of the app, keyed by the app's id.
    std::unordered_map<format::HandleId, Instance> command_buffer_to_instance_map_;

    Rebegin rebegin_{ *this };
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_STAGE_ISOLATE_DRAW_CALL_H
