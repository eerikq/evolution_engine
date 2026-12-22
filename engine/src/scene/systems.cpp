#include "systems.h"

#include <cmath>
#include <evo/components.h>
#include <evo/core/math.h>
#include <evo/core/print.h>
#include <evo/ecs.h>
#include <evo/engine_config.h>
#include <evo/renderer.h>

void ecs::RenderSystem(const Registry* registry, renderer::Renderer* renderer) {
    renderer::RenderObject render_objects[config::MAX_ENTITIES] = {};
    u32 render_objects_count = 0;

    for (usize i = 0; i < registry->entity_count; i++) {
        const Entity* entity = &registry->entity[i];

        if (!entity->is_active) continue;
        if (!HasComponent(ComponentFlags::Mesh, entity)) continue;
        // if (!HasComponent(ComponentFlags::Position, entity)) continue;
        // if (!HasComponent(ComponentFlags::Rotation, entity)) continue;
        // if (!HasComponent(ComponentFlags::Scale, entity)) continue;

        render_objects[render_objects_count].mesh.id = registry->mesh_renderer[entity->id].mesh_handle;
        render_objects[render_objects_count].material.id = registry->mesh_renderer[entity->id].image_handle;
        render_objects[render_objects_count].model_matrix *= math::Translate(registry->position[entity->id].position);
        render_objects[render_objects_count].model_matrix *= math::Rotate(registry->rotation[entity->id].rotation);
        render_objects[render_objects_count].model_matrix *= math::Scale(registry->scale[entity->id].scale);

        render_objects_count++;
    }

    renderer::SubmitRenderObjects(render_objects, render_objects_count, renderer);
}

void ecs::CameraSystem(const Registry* registry, renderer::Renderer* renderer) {
    renderer::RenderCamera render_objects[config::MAX_CAMERAS] = {};
    u32 render_cameras_count = 0;

    for (usize i = 0; i < registry->entity_count; i++) {
        const Entity* entity = &registry->entity[i];

        if (!entity->is_active) continue;
        if (!HasComponent(ComponentFlags::Camera, entity)) continue;
        if (!HasComponent(ComponentFlags::Position, entity)) continue;
        if (!HasComponent(ComponentFlags::Rotation, entity)) continue;

        ivec2 viewport_size = renderer::GetContentResolution(renderer);
        f32 aspect_ratio = (f32)viewport_size.x / (f32)viewport_size.y;
        f32 ortho_size = registry->camera->orthographic_size;

        float yaw = registry->rotation[entity->id].rotation.x;
        float pitch = registry->rotation[entity->id].rotation.y;
        vec3 position = registry->position[entity->id].position;

        vec3 look_direction = {
            .x = (f32)(cos(yaw) * cos(pitch)),
            .y = (f32)(sin(yaw) * cos(pitch)),
            .z = (f32)(sin(pitch)),
        };

        render_objects[render_cameras_count].view_matrix = math::LookAt(
            position, look_direction + position, CameraComponent::CAMERA_UP
        );

        if (registry->camera[entity->id].is_orthographic) {
            render_objects[render_cameras_count].proj_matrix = math::Orthographic(
                -(ortho_size * aspect_ratio), (ortho_size * aspect_ratio), -ortho_size, ortho_size,
                registry->camera[entity->id].near_plane, registry->camera[entity->id].far_plane
            );
        } else {
            render_objects[render_cameras_count].proj_matrix = math::Perspective(
                registry->camera[entity->id].fov, aspect_ratio, registry->camera[entity->id].near_plane,
                registry->camera[entity->id].far_plane
            );
        }
        render_objects[render_cameras_count].proj_matrix[1].y *= -1;

        render_objects[render_cameras_count].clear_color = registry->camera[entity->id].clear_color;
        render_objects[render_cameras_count].viewport_rect.extent = registry->camera[entity->id].viewport_extent;
        render_objects[render_cameras_count].viewport_rect.offset = registry->camera[entity->id].viewport_offset;
        // calculate the scissor and viewport values later, for now only render area trimming trimming is used
        /*
        render_objects[render_cameras_count].viewport_rect.scissor_extent = registry->camera[entity->id].scissor_extent;
        render_objects[render_cameras_count].viewport_rect.scissor_offset = registry->camera[entity->id].scissor_offset;
        render_objects[render_cameras_count].viewport_rect.render_area_extent = registry->camera[entity->id].render_area_extent;
        render_objects[render_cameras_count].viewport_rect.render_area_offset = registry->camera[entity->id].render_area_offset;
        */

        render_cameras_count++;
    }

    renderer::SubmitRenderCameras(render_objects, render_cameras_count, renderer);
}
