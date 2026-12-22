#include "renderer/gfx/draw.h"

#include "renderer/gfx/command.h"
#include "renderer/gfx/pipeline.h"
#include "renderer/gfx/swapchain.h"
#include "renderer/renderer_internal.h"
#include "renderer/types/push_consts.h"
#include "renderer/types/ubo.h"

#include <cstring>
#include <evo/core/math.h>
#include <evo/core/print.h>
#include <evo/core/types.h>
#include <evo/platform.h>
#include <evo/renderer.h>
#include <math.h>

static void UpdateUBO(gfx::Frame* frame, renderer::Renderer* renderer) {
    vec3 sun_direction = {
        .x = (f32)(cos(math::ToRadians(renderer->sun_direction.x)) * cos(math::ToRadians(renderer->sun_direction.y))),
        .y = (f32)(sin(math::ToRadians(renderer->sun_direction.x)) * cos(math::ToRadians(renderer->sun_direction.y))),
        .z = (f32)(sin(math::ToRadians(renderer->sun_direction.y))),
    };

    for (usize i = 0; i < renderer->render_camera_count; ++i) {
        UniformBufferObject ubo = {
            .view = renderer->render_cameras[i].view_matrix,
            .proj = renderer->render_cameras[i].proj_matrix,
            .sun_direction = math::Normalize(sun_direction),
            .shininess = 0.01,
        };

        memcpy(frame->uniform_buffer[i].mapped_data, &ubo, sizeof(UniformBufferObject));
    }
}

bool gfx::BeginFrame(renderer::Renderer* renderer, Frame* frame) {
    // check that the GPU isn't doing anything as to not interrupt it
    if (vkWaitForFences(renderer->device.logical, 1, &frame->in_flight_fence, true, UINT64_MAX)) {
        print::Error("Failed waiting for fence");
        return false;
    }

    UpdateUBO(frame, renderer);

    // acquire the next swapchain image that can be drawn to
    VkAcquireNextImageInfoKHR image_acquisition_info = {
        .sType = VK_STRUCTURE_TYPE_ACQUIRE_NEXT_IMAGE_INFO_KHR,
        .swapchain = renderer->swapchain.handle,
        .timeout = UINT64_MAX,
        .semaphore = frame->present_complete_semaphore,
        .fence = nullptr,
        .deviceMask = 1,
    };
    VkResult image_acquisition_result = vkAcquireNextImage2KHR(
        renderer->device.logical, &image_acquisition_info, &renderer->current_image_index
    );

    if (image_acquisition_result == VK_ERROR_OUT_OF_DATE_KHR || renderer->was_output_resized) {
        gfx::RecreateSwapchain(
            renderer->device.logical, renderer->surface, renderer->prending_content_resolution, &renderer->swapchain
        );

        return false;
    }

    vkResetFences(renderer->device.logical, 1, &frame->in_flight_fence);
    vkResetCommandPool(renderer->device.logical, frame->command_pool, 0);

    VkCommandBufferBeginInfo command_buffer_info = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
    };
    vkBeginCommandBuffer(frame->command_buffer, &command_buffer_info);

    // transition swapchain image to be writable
    gfx::ImageTransitionDesc transition_swapchain_to_color = {
        .old_layout = VK_IMAGE_LAYOUT_UNDEFINED,
        .new_layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        .src_stage_mask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
        .dst_stage_mask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
        .src_access_mask = 0,
        .dst_access_mask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
        .aspect_flags = VK_IMAGE_ASPECT_COLOR_BIT,
    };
    gfx::CmdTransitionImageLayout(
        frame->command_buffer, renderer->swapchain.images[renderer->current_image_index], &transition_swapchain_to_color
    );

    // transition render target image to be writable
    gfx::ImageTransitionDesc transition_rt_to_color = {
        .old_layout = VK_IMAGE_LAYOUT_UNDEFINED,
        .new_layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        .src_stage_mask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
        .dst_stage_mask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
        .src_access_mask = 0,
        .dst_access_mask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
        .aspect_flags = VK_IMAGE_ASPECT_COLOR_BIT,
    };
    gfx::CmdTransitionImageLayout(frame->command_buffer, frame->render_target.image.handle, &transition_rt_to_color);

    // transition depth to be writable
    gfx::ImageTransitionDesc transition_to_depth = {
        .old_layout = VK_IMAGE_LAYOUT_UNDEFINED,
        .new_layout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
        .src_stage_mask = VK_PIPELINE_STAGE_2_NONE,
        .dst_stage_mask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
        .src_access_mask = 0,
        .dst_access_mask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
        .aspect_flags = VK_IMAGE_ASPECT_DEPTH_BIT,
    };
    gfx::CmdTransitionImageLayout(frame->command_buffer, renderer->depth_image.handle, &transition_to_depth);

    return true;
};

void gfx::BeginRendering(renderer::Renderer* renderer, Frame* frame) {
    VkClearValue color_clear_value = {
        renderer->render_cameras[renderer->current_camera_index].clear_color.x,
        renderer->render_cameras[renderer->current_camera_index].clear_color.y,
        renderer->render_cameras[renderer->current_camera_index].clear_color.z, 1.0f
    };

    VkClearValue depth_clear_value = {1.0f, 0};

    VkRenderingAttachmentInfo color_attachment_info = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
        .imageView = renderer->is_imgui ? renderer->swapchain.image_views[renderer->current_image_index]
                                        : frame->render_target.image.view,
        .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
        .clearValue = renderer->is_imgui ? VkClearValue {0.0f, 0.0f, 0.0f, 1.0f} : color_clear_value
    };
    VkRenderingAttachmentInfo depth_attachment_info = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
        .imageView = renderer->depth_image.view,
        .imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
        .storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
        .clearValue = depth_clear_value
    };

    VkRenderingInfo rendering_info = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
        .renderArea =
            {
                .offset =
                    {
                        (i32)(renderer->render_cameras[renderer->current_camera_index].viewport_rect.offset.x *
                              renderer->swapchain.extent.width),
                        (i32)(renderer->render_cameras[renderer->current_camera_index].viewport_rect.offset.y *
                              renderer->swapchain.extent.height),
                    },
                .extent =
                    {
                        (u32)(renderer->render_cameras[renderer->current_camera_index].viewport_rect.extent.x *
                              renderer->swapchain.extent.width),
                        (u32)(renderer->render_cameras[renderer->current_camera_index].viewport_rect.extent.y *
                              renderer->swapchain.extent.height),
                    },
            },
        .layerCount = 1,
        .colorAttachmentCount = 1,
        .pColorAttachments = &color_attachment_info,
        .pDepthAttachment = &depth_attachment_info,
    };
    if (renderer->is_imgui) {
        rendering_info.renderArea.offset = {0, 0};
        rendering_info.renderArea.extent = renderer->swapchain.extent;
    }

    vkCmdBeginRendering(frame->command_buffer, &rendering_info);
};

void gfx::DrawScene(renderer::Renderer* renderer, Frame* frame) {
    renderer::RenderCamera* current_camera = &renderer->render_cameras[renderer->current_camera_index];

    vkCmdBindPipeline(frame->command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, renderer->pipeline.handle);

    VkViewport viewport = {
        .x = 0,
        .y = 0,
        .width = (f32)renderer->swapchain.extent.width,
        .height = (f32)renderer->swapchain.extent.height,
        .minDepth = 0.0f,
        .maxDepth = 1.0f,
    };
    VkRect2D offset = {{0, 0}, {renderer->swapchain.extent}};

    vkCmdSetViewport(frame->command_buffer, 0, 1, &viewport);
    vkCmdSetScissor(frame->command_buffer, 0, 1, &offset);
    vkCmdSetCullMode(frame->command_buffer, VK_CULL_MODE_BACK_BIT);
    vkCmdSetFrontFace(frame->command_buffer, VK_FRONT_FACE_COUNTER_CLOCKWISE);

    vkCmdBindDescriptorSets(
        frame->command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, renderer->pipeline.layout, 0, 1,
        &frame->descriptor[renderer->current_camera_index], 0, nullptr
    );

    for (usize i = 0; i < renderer->render_object_count; ++i) {
        renderer::RenderObject* render_object = &renderer->render_objects[i];
        VkDeviceSize device_size = 0;

        VkPushConstantsInfo push_constants_info = {
            .sType = VK_STRUCTURE_TYPE_PUSH_CONSTANTS_INFO,
            .layout = renderer->pipeline.layout,
            .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
            .offset = 0,
            .size = sizeof(PushConsts),
            .pValues = &render_object->model_matrix,
        };
        vkCmdPushConstants2(frame->command_buffer, &push_constants_info);

        // mesh
        vkCmdBindVertexBuffers(
            frame->command_buffer, 0, 1, &renderer->resources.mesh_vertex_buffer[render_object->mesh.id].handle, &device_size
        );
        vkCmdBindIndexBuffer(
            frame->command_buffer, renderer->resources.mesh_index_buffer[render_object->mesh.id].handle, 0, VK_INDEX_TYPE_UINT32
        );

        // material
        vkCmdBindDescriptorSets(
            frame->command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, renderer->pipeline.layout, 1, 1,
            &renderer->resources.material_descriptor_sets[render_object->material.id], 0, nullptr
        );

        vkCmdDrawIndexed(
            frame->command_buffer, renderer->resources.mesh_index_buffer[render_object->mesh.id].size / sizeof(u32), 1, 0, 0, 0
        );
    }
};

void gfx::StopRendering(renderer::Renderer* renderer, Frame* frame) {
    vkCmdEndRendering(frame->command_buffer);
}

void gfx::EndFrame(renderer::Renderer* renderer, Frame* frame) {
    // clear render objects
    memset(renderer->render_objects, 0, sizeof(renderer->render_objects[0]) * renderer->render_object_count);
    renderer->render_object_count = 0;

    // transition render target to be read from in imgui
    gfx::ImageTransitionDesc transition_rt_to_readonly = {
        .old_layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        .new_layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
        .src_stage_mask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
        .dst_stage_mask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
        .src_access_mask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
        .dst_access_mask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT,
        .aspect_flags = VK_IMAGE_ASPECT_COLOR_BIT,
    };
    gfx::CmdTransitionImageLayout(frame->command_buffer, frame->render_target.image.handle, &transition_rt_to_readonly);

    // transition swapchain image to present
    gfx::ImageTransitionDesc transition_to_present = {
        .old_layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        .new_layout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
        .src_stage_mask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
        .dst_stage_mask = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT,
        .src_access_mask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
        .dst_access_mask = 0,
        .aspect_flags = VK_IMAGE_ASPECT_COLOR_BIT,
    };
    gfx::CmdTransitionImageLayout(
        frame->command_buffer, renderer->swapchain.images[renderer->current_image_index], &transition_to_present
    );

    vkEndCommandBuffer(frame->command_buffer);

    VkPipelineStageFlags wait_destionation_stage_mask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    VkSubmitInfo submit_info = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &frame->present_complete_semaphore, // wait for the previous frame to complete presenting this frame
        .pWaitDstStageMask = &wait_destionation_stage_mask,
        .commandBufferCount = 1,
        .pCommandBuffers = &frame->command_buffer, // submit the right command buffer for this frame
        .signalSemaphoreCount = 1,
        .pSignalSemaphores = &renderer->swapchain.render_finished_semaphores[renderer->current_image_index]
        // signal that this frame is done rendering ↑↑↑
    };
    vkQueueSubmit(
        renderer->device.graphics_queue, 1, &submit_info, frame->in_flight_fence
    ); // the fence becomes signaled once the queue is submitted

    VkPresentInfoKHR present_info = {
        .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &renderer->swapchain.render_finished_semaphores[renderer->current_image_index],
        .swapchainCount = 1,
        .pSwapchains = &renderer->swapchain.handle,
        .pImageIndices = &renderer->current_image_index
    };
    VkResult queue_present_result = vkQueuePresentKHR(renderer->device.graphics_queue, &present_info);
    switch (queue_present_result) {
        case VK_SUCCESS: break;
        case VK_SUBOPTIMAL_KHR: print::Warn("vkQueuePresentKHR returned VK_SUBOPTIMAL_KHR!"); break;
        default: break; // an unexpected result is returned!
    }

    renderer->current_frame_index = (renderer->current_frame_index + 1) % config::FRAMES_IN_FLIGHT;
};
