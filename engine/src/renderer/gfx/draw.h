#pragma once
#include "renderer/gfx/resources.h"

#include <evo/core/types.h>
#include <evo/engine_config.h>
#include <volk.h>

namespace platform {
    struct Window;
}
namespace renderer {
    struct Renderer;
} // namespace renderer

namespace gfx {
    struct RenderTarget {
        GpuImage image = {}; // buffers + count

        // the extent can be different from the swapchain! mostly here for later when adding FSR and a "render scale" setting
        VkExtent2D extent = {0, 0};
        VkFormat format = VK_FORMAT_UNDEFINED;
        VkImageUsageFlags usage = 0;
        u32 mip_levels = 1;

        VkClearValue clear_value = {0.0f, 0.0f, 0.0f, 1.0f};
        bool does_clear = true;
    };

    struct Frame {
        VkCommandPool command_pool = nullptr;
        VkCommandBuffer command_buffer = nullptr;

        VkSemaphore present_complete_semaphore = nullptr;
        VkFence in_flight_fence = nullptr;

        RenderTarget render_target = {};

        gfx::Buffer uniform_buffer[config::MAX_CAMERAS];
        VkDescriptorSet descriptor[config::MAX_CAMERAS]; // descriptor gets bound to the uniform buffer's data
    };

    // sending renderer into these is no bueno. gfx should now know that renderer exists
    bool BeginFrame(renderer::Renderer* renderer, Frame* frame);
    void BeginRendering(renderer::Renderer* renderer, Frame* frame);
    void DrawScene(renderer::Renderer* renderer, Frame* frame);
    void StopRendering(renderer::Renderer* renderer, Frame* frame);
    void EndFrame(renderer::Renderer* renderer, Frame* frame);

}; // namespace gfx

/*
    // eternal reminder of what was
    void drawFrame(
        int* frame_index,
        const VkDevice logical_device,
        const VkFence* in_flight_fences,
        const uint32_t in_flight_fences_count,
        const VkSemaphore* present_complete_semaphores,
        const VkSemaphore* render_finished_semaphores,
        const VkSwapchainKHR swapchain,
        const VkQueue graphics_queue,
        const VkCommandBuffer* command_buffers,
        const VkImage* swapchain_images,
        const VkImageView* swapchain_image_views,
        const VkImage* depth_image,
        const VkImageView* depth_image_view,
        const VkPipeline graphics_pipeline,
        const VkPipelineLayout pipeline_layout,
        const VkDescriptorSet* descriptor_sets,
        const VkExtent2D swapchain_extent,
        const VkBuffer* vertex_buffer,
        const VkBuffer* index_buffer,
        void** uniform_buffers_mapped,
        const uint32_t index_buffer_size,
        const ShaderVariables shader_variables
    );
*/
