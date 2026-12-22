#include "platform/window_sdl3_vulkan.h"
#include "renderer/gfx/command.h"
#include "renderer/gfx/descriptor.h"
#include "renderer/gfx/draw.h"
#include "renderer/gfx/instance.h"
#include "renderer/gfx/resources.h"
#include "renderer/gfx/swapchain.h"
#include "renderer/gfx/sync.h"
#include "renderer/gfx/uploader.h"
#include "renderer/gfx/vma.h"
#include "renderer/renderer_internal.h"
#include "renderer/types/ubo.h"

#include <evo/assets.h>
#include <evo/core.h>
#include <evo/engine_config.h>
#include <evo/platform.h>
#include <evo/renderer.h>

// at this point "platform::Window* window" is only needed to get surface... thats it
bool renderer::Create(const platform::Window* window, const RendererDesc* desc, Renderer** renderer_handle) {
    if (renderer_handle == nullptr) return false;

    Renderer* renderer = new Renderer();

    volkInitialize();

    uint32_t window_extension_count;
    const char* const* window_extensions = platform::GetWindowInstanceExtensions(&window_extension_count);
    gfx::InstanceDesc instance_desc = {
        .app_name = "evolution_engine",
        .engine_name = "evolution_engine",
        .application_version = VK_MAKE_API_VERSION(0, 0, 0, 1),
        .engine_version = VK_MAKE_API_VERSION(0, 0, 0, 1),
        .vulkan_api_version = VK_API_VERSION_1_4,
        .validation_layers_count = 1,
        .validation_layers = desc->required_validation_layers[0], // not really the best solution either, should revisit later
        .extensions_count = window_extension_count,
        .extensions = window_extensions,
    };
    gfx::CreateInstance(&instance_desc, &renderer->instance);

    volkLoadInstance(renderer->instance);
    if (config::VALIDATION_LAYERS_ENABLED) {
        gfx::CreateDebugMessenger(renderer->instance, &renderer->debug_messenger);
    }

    platform::CreateSurface(window, renderer->instance, &renderer->surface);

    gfx::DeviceDesc device_desc = {
        .device_extensions_count = 1,
        .device_extensions = desc->required_device_extensions[0],
    };
    gfx::PickPhysicalDevice(&renderer->device, &device_desc, renderer->instance);
    gfx::CreateLogicalDevice(&renderer->device, &device_desc, renderer->surface);
    volkLoadDevice(renderer->device.logical);
    gfx::GetLogicalQueue(&renderer->device, &renderer->device.queue_family_index);

    gfx::CreateAllocator(
        renderer->device.logical, renderer->device.physical, renderer->instance, &renderer->uploader.allocator
    );

    gfx::SwapchainDesc swapchain_desc = {
        .desired_format = VK_FORMAT_R8G8B8A8_SRGB,
        .desired_color_space = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,
        .desired_present_mode = VK_PRESENT_MODE_MAILBOX_KHR,
    };
    gfx::CreateSwapchain(
        renderer->device.logical, renderer->device.physical, renderer->surface, {config::DEFAULT_WIDTH, config::DEFAULT_HEIGHT},
        &swapchain_desc, &renderer->swapchain
    );
    gfx::GetSwapchainImages(renderer->device.logical, &renderer->swapchain);
    gfx::CreateSwapchainImageViews(renderer->device.logical, &renderer->swapchain);
    renderer->output_resolution = {(i32)renderer->swapchain.extent.width, (i32)renderer->swapchain.extent.height};

    gfx::CreateFrameDescriptorSetLayout(renderer->device.logical, &renderer->pipeline);
    gfx::CreateMaterialDescriptorSetLayout(renderer->device.logical, &renderer->pipeline);
    gfx::CreateDescriptorPool(&renderer->device, &renderer->pipeline);

    gfx::CreatePipelineLayout(renderer->device.logical, &renderer->pipeline);
    gfx::CreateGraphicsPipeline(
        renderer->device.logical, renderer->device.depth_format, VK_FORMAT_R16G16B16A16_SFLOAT, &renderer->pipeline
    );

    gfx::GpuImageDesc depth_texture_desc = {
        .extent = {renderer->swapchain.extent.width, renderer->swapchain.extent.height, 1},
        .format = renderer->device.depth_format,
        .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
    };
    gfx::CreateGpuImage(renderer->uploader.allocator, &depth_texture_desc, &renderer->depth_image);
    gfx::CreateGpuImageView(
        renderer->device.logical, depth_texture_desc.format, VK_IMAGE_ASPECT_DEPTH_BIT, &renderer->depth_image
    );

    gfx::BufferDesc uniform_buffer_desc = {
        .size = sizeof(UniformBufferObject),
        .buffer_flags = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
        .allocation_flags = VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT,
    };

    gfx::GpuImageDesc color_texture_desc = {
        .extent = {renderer->swapchain.extent.width, renderer->swapchain.extent.height, 1},
        .format = VK_FORMAT_R16G16B16A16_SFLOAT,
        .usage = VK_IMAGE_USAGE_SAMPLED_BIT,
    };

    for (int i = 0; i < config::FRAMES_IN_FLIGHT; i++) {
        for (usize j = 0; j < config::MAX_CAMERAS; ++j) {
            gfx::CreateBuffer(renderer->uploader.allocator, &uniform_buffer_desc, &renderer->frames[i].uniform_buffer[j]);
            gfx::AllocateFrameDescriptorSet(renderer->device.logical, &renderer->pipeline, &renderer->frames[i].descriptor[j]);
            gfx::UpdateFrameDescriptorSet(
                renderer->device.logical, renderer->frames[i].uniform_buffer[j].handle, &renderer->frames[i].descriptor[j]
            );
        }

        gfx::RenderTarget* rt = &renderer->frames[i].render_target;
        rt->extent = {renderer->swapchain.extent.width, renderer->swapchain.extent.height};
        rt->format = VK_FORMAT_R16G16B16A16_SFLOAT;
        rt->usage = VK_IMAGE_USAGE_SAMPLED_BIT;
        rt->mip_levels = 1; // default value

        gfx::CreateGpuImage(renderer->uploader.allocator, &color_texture_desc, &rt->image);
        gfx::CreateGpuImageView(renderer->device.logical, VK_FORMAT_R16G16B16A16_SFLOAT, VK_IMAGE_ASPECT_COLOR_BIT, &rt->image);

        gfx::CreateCommandPool(&renderer->device, &renderer->frames[i]);
        gfx::AllocateCommandBuffer(renderer->device.logical, &renderer->frames[i]);

        gfx::CreateFence(renderer->device.logical, &renderer->frames[i].in_flight_fence);
        gfx::CreateSemaphore(renderer->device.logical, &renderer->frames[i].present_complete_semaphore);
    }
    for (int i = 0; i < renderer->swapchain.image_count; i++) {
        gfx::CreateSemaphore(renderer->device.logical, &renderer->swapchain.render_finished_semaphores[i]);
    }

    gfx::CreateSampler(renderer->device.logical, &renderer->device.device_properties, &renderer->resources.default_sampler);
    renderer->content_resolution = {(i32)renderer->swapchain.extent.width, (i32)renderer->swapchain.extent.height};

    *renderer_handle = renderer;
    return true;
}
void renderer::Destroy(platform::Window* window, Renderer** renderer_handle) {
    Renderer* renderer = *renderer_handle;

    vkDeviceWaitIdle(renderer->device.logical);

    gfx::DestroySampler(renderer->device.logical, &renderer->resources.default_sampler);

    for (int i = 0; i < renderer->swapchain.image_count; i++) {
        gfx::DestroySemaphore(renderer->device.logical, &renderer->swapchain.render_finished_semaphores[i]);
    }
    for (int i = 0; i < config::FRAMES_IN_FLIGHT; i++) {
        gfx::DestroyFence(renderer->device.logical, &renderer->frames[i].in_flight_fence);
        gfx::DestroySemaphore(renderer->device.logical, &renderer->frames[i].present_complete_semaphore);

        gfx::FreeCommandBuffer(renderer->device.logical, &renderer->frames[i]);
        gfx::DestroyCommandPool(renderer->device.logical, &renderer->frames[i]);

        gfx::DestroyGpuImage(renderer->device.logical, renderer->uploader.allocator, &renderer->frames->render_target.image);

        for (usize j = 0; j < config::MAX_CAMERAS; ++j) {
            gfx::FreeDescriptorSets(
                renderer->device.logical, renderer->pipeline.descriptor_pool, &renderer->frames[i].descriptor[j]
            );
            gfx::DestroyBuffer(renderer->uploader.allocator, &renderer->frames[i].uniform_buffer[j]);
        }
    }

    gfx::DestroyGpuImage(renderer->device.logical, renderer->uploader.allocator, &renderer->depth_image);

    gfx::FreeDescriptorSets(
        renderer->device.logical, renderer->pipeline.descriptor_pool, renderer->resources.material_descriptor_sets.data(),
        renderer->resources.material_descriptor_sets.size()
    );

    gfx::DestroyGraphicsPipeline(renderer->device.logical, &renderer->pipeline);
    gfx::DestroyPipelineLayout(renderer->device.logical, &renderer->pipeline);

    gfx::DestroyDescriptorPool(renderer->device.logical, &renderer->pipeline);
    gfx::DestroyDescriptorSetLayout(renderer->device.logical, &renderer->pipeline.material_descriptor_set_layout);
    gfx::DestroyDescriptorSetLayout(renderer->device.logical, &renderer->pipeline.global_descriptor_set_layout);

    gfx::DestroySwapchainImageViews(renderer->device.logical, &renderer->swapchain);
    gfx::DestroySwapchain(renderer->device.logical, &renderer->swapchain);

    gfx::DestroyAllocator(&renderer->uploader.allocator);

    gfx::DestroyLogicalDevice(&renderer->device);
    platform::DestroySurface(window, renderer->instance, &renderer->surface);

    if (config::VALIDATION_LAYERS_ENABLED) gfx::DestroyDebugMessenger(renderer->instance, &renderer->debug_messenger);
    gfx::DestroyInstance(&renderer->instance);

    delete renderer;
    *renderer_handle = nullptr;
}

void renderer::DrawFrame(Renderer* renderer) {
    gfx::Frame* frame = &renderer->frames[renderer->current_frame_index];

    // begin with the swapchain images
    if (!gfx::BeginFrame(renderer, frame)) return;

    // render to the frame render target
    for (usize i = 0; i < renderer->render_camera_count; ++i) {
        renderer->current_camera_index = i;

        gfx::BeginRendering(renderer, frame);
        gfx::DrawScene(renderer, frame);
        gfx::StopRendering(renderer, frame);
    }

    // some magic happens? (to use the render target in imgui, probably some bullshit in renderer_imgui.cpp)

    renderer->is_imgui = true;
    gfx::BeginRendering(renderer, frame);
    imgui::Render(renderer);
    gfx::StopRendering(renderer, frame);
    renderer->is_imgui = false;

    gfx::EndFrame(renderer, frame);
}
bool renderer::ResizeOutput(const ivec2 new_resolution, Renderer* renderer) {
    vkDeviceWaitIdle(renderer->device.logical);

    gfx::RecreateSwapchain(renderer->device.logical, renderer->surface, new_resolution, &renderer->swapchain);

    // recreate depth texture
    gfx::DestroyGpuImage(renderer->device.logical, renderer->uploader.allocator, &renderer->depth_image);

    gfx::GpuImageDesc depth_texture_desc = {
        .extent = {renderer->swapchain.extent.width, renderer->swapchain.extent.height, 1},
        .format = renderer->device.depth_format,
        .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
    };
    gfx::CreateGpuImage(renderer->uploader.allocator, &depth_texture_desc, &renderer->depth_image);
    gfx::CreateGpuImageView(
        renderer->device.logical, depth_texture_desc.format, VK_IMAGE_ASPECT_DEPTH_BIT, &renderer->depth_image
    );

    print::Info("Resized renderer");
    return true;
}
bool renderer::ResizeContent(const ivec2 new_resolution, Renderer* renderer) {
    for (int i = 0; i < config::FRAMES_IN_FLIGHT; i++) {
        gfx::DestroyGpuImage(renderer->device.logical, renderer->uploader.allocator, &renderer->frames[i].render_target.image);
    }

    gfx::GpuImageDesc color_texture_desc = {
        .extent = {renderer->swapchain.extent.width, renderer->swapchain.extent.height, 1},
        .format = VK_FORMAT_R16G16B16A16_SFLOAT,
        .usage = VK_IMAGE_USAGE_SAMPLED_BIT,
    };

    for (int i = 0; i < config::FRAMES_IN_FLIGHT; i++) {
        gfx::RenderTarget* rt = &renderer->frames[i].render_target;
        rt->extent = {renderer->swapchain.extent.width, renderer->swapchain.extent.height};
        rt->format = VK_FORMAT_R16G16B16A16_SFLOAT;
        rt->usage = VK_IMAGE_USAGE_SAMPLED_BIT;
        rt->mip_levels = 1; // default value

        gfx::CreateGpuImage(renderer->uploader.allocator, &color_texture_desc, &rt->image);
        gfx::CreateGpuImageView(renderer->device.logical, VK_FORMAT_R16G16B16A16_SFLOAT, VK_IMAGE_ASPECT_COLOR_BIT, &rt->image);

        gfx::CreateCommandPool(&renderer->device, &renderer->frames[i]);
        gfx::AllocateCommandBuffer(renderer->device.logical, &renderer->frames[i]);

        gfx::CreateFence(renderer->device.logical, &renderer->frames[i].in_flight_fence);
        gfx::CreateSemaphore(renderer->device.logical, &renderer->frames[i].present_complete_semaphore);
    }

    // destroy RT
    // create RT

    renderer->content_resolution = new_resolution;

    return true;
}

ivec2 renderer::GetOutputResolution(const Renderer* renderer) {
    return renderer->output_resolution;
}
ivec2 renderer::GetContentResolution(const Renderer* renderer) {
    return renderer->content_resolution;
}
ivec2 renderer::GetInternalResolution(const Renderer* renderer) {
    return (ivec2)(renderer->content_resolution * renderer->render_scale);
}
