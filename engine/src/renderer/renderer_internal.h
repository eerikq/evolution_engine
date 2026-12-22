#pragma once
#include "renderer/gfx/device.h"
#include "renderer/gfx/draw.h"
#include "renderer/gfx/pipeline.h"
#include "renderer/gfx/resources.h"
#include "renderer/gfx/swapchain.h"
#include "renderer/gfx/uploader.h"

#include <evo/assets/image.h>
#include <evo/core/math.h>
#include <evo/core/types.h>
#include <evo/engine_config.h>
#include <evo/renderer.h>

namespace renderer {
    struct Renderer {
        // renderer
        VkInstance instance = nullptr;
        VkDebugUtilsMessengerEXT debug_messenger = nullptr;
        gfx::Device device;
        gfx::Pipeline pipeline;

        // presentation
        ivec2 output_resolution = {0, 0};  // resolution of the window (swapchain)
        ivec2 content_resolution = {0, 0}; // resolution of the area the RT is gonna get displayed in (e.g. editor viewport)
        f32 render_scale = 1.0f;

        ivec2 pending_output_resolution = {0, 0};
        ivec2 prending_content_resolution = {0, 0};
        bool was_output_resized = false;
        bool was_content_resized = false;

        VkSurfaceKHR surface = nullptr;
        gfx::Swapchain swapchain;

        // resources
        gfx::Uploader uploader;
        gfx::Resources resources;

        // frame data
        u32 current_frame_index = 0;
        u32 current_image_index = 0;

        gfx::Frame frames[config::FRAMES_IN_FLIGHT];
        gfx::GpuImage depth_image; // kind of in between resources and frame data? putting here since its core to drawing frames

        // scene
        u32 current_camera_index = 0;
        u32 render_camera_count = 0;
        u32 render_object_count = 0;
        bool is_imgui = false; // REALLY fucking ugly. TODO: find a better way as to not include this here

        RenderCamera render_cameras[config::MAX_CAMERAS];
        RenderObject render_objects[config::MAX_ENTITIES];

        // have a beautiful scene struct here which can contain the beast that is sun_direction
        vec2 sun_direction = {2.0f, 0.0f}; // 1: yaw. 2: pitch.
        // have a beautiful scene struct here which can contain the beast that is sun_direction
    };
} // namespace renderer
