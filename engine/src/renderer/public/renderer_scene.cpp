#include "renderer/renderer_internal.h"

#include <evo/core/types.h>
#include <evo/engine_config.h>
#include <evo/renderer.h>

void renderer::SubmitRenderObjects(const RenderObject* render_objects, const u32 render_objects_count, Renderer* renderer) {
    for (usize i = 0; i < render_objects_count; ++i) {
        renderer->render_object_count = render_objects_count;
        renderer->render_objects[i] = render_objects[i];
    }
}

void renderer::SubmitRenderCameras(const RenderCamera* render_cameras, const u32 render_camera_count, Renderer* renderer) {
    for (usize i = 0; i < config::MAX_CAMERAS; ++i) {
        renderer->render_camera_count = render_camera_count;
        renderer->render_cameras[i] = render_cameras[i];
    }
}
