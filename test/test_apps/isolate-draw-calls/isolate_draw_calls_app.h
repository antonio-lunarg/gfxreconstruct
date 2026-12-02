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

#ifndef GFXRECON_TESTAPP_ISOLATE_DRAW_CALLS_H
#define GFXRECON_TESTAPP_ISOLATE_DRAW_CALLS_H

#include <vulkan/vulkan_core.h>
#include <vk_mem_alloc.h>

#include <test_app_base.h>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(test_app)
GFXRECON_BEGIN_NAMESPACE(isolate_draw_calls)

const size_t MAX_FRAMES_IN_FLIGHT = 2;

/**
 * App that records two render pass instances into one command buffer each frame, for gfxrecon-replay
 * --isolate-draw-calls to split. The first is a dynamic rendering instance and the second is an instance of a legacy
 * render pass with one subpass. Each instance holds three draws with state commands between them, clears its color
 * and depth attachments, and does not store depth.
 */
class App : public test::TestAppBase
{
    VkQueue graphics_queue_;
    VkQueue present_queue_;

    VmaAllocator allocator_;

    std::vector<VkImage>       depth_images_;
    std::vector<VmaAllocation> depth_image_allocations_;
    std::vector<VkImageView>   depth_image_views_;

    std::vector<VkFramebuffer> framebuffers_;

    VkRenderPass     render_pass_;
    VkPipelineLayout pipeline_layout_;

    // The dynamic rendering instance binds both pipelines, so a pipeline bind sits between two of its draws.
    VkPipeline dynamic_rendering_pipelines_[2];
    VkPipeline render_pass_pipeline_;

    VkCommandPool command_pools_[MAX_FRAMES_IN_FLIGHT];

    size_t current_frame_ = 0;

    test::Sync sync_;

    VkPhysicalDeviceDynamicRenderingFeatures dynamic_rendering_features_;

    void configure_instance_builder(test::InstanceBuilder& instance_builder, vkmock::TestConfig*) override;

    void configure_physical_device_selector(test::PhysicalDeviceSelector& phys_device_selector,
                                            vkmock::TestConfig*) override;

    void configure_device_builder(test::DeviceBuilder&        device_builder,
                                  test::PhysicalDevice const& physical_device,
                                  vkmock::TestConfig*) override;

    void       create_allocator();
    void       create_depth_buffers();
    void       create_render_pass();
    void       create_pipeline_layout();
    VkPipeline create_pipeline(VkRenderPass render_pass);
    void       create_framebuffers();
    void       destroy_swapchain_resources();
    void       recreate_swapchain();
    void       record(VkCommandBuffer command_buffer, uint32_t image_index);
    void       cleanup() override;
    bool       frame(const int frame_num) override;
    void       setup() override;
};

GFXRECON_END_NAMESPACE(isolate_draw_calls)
GFXRECON_END_NAMESPACE(test_app)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_TESTAPP_ISOLATE_DRAW_CALLS_H
