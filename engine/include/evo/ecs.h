#pragma once
#include <evo/components.h>
#include <evo/engine_config.h>
#include <evo/renderer.h>

namespace ecs {
    struct Entity {
        ComponentFlags components = ComponentFlags::None;
        u32 id = 0;
        bool is_active = false;
    };

    struct Registry {
        // component pools
        NameComponent name[config::MAX_ENTITIES] = {};
        PositionComponent position[config::MAX_ENTITIES] = {};
        RotationComponent rotation[config::MAX_ENTITIES] = {};
        ScaleComponent scale[config::MAX_ENTITIES] = {};
        MeshComponent mesh_renderer[config::MAX_ENTITIES] = {};
        CameraComponent camera[config::MAX_ENTITIES] = {};
        CameraControllerComponent camera_controller[config::MAX_ENTITIES] = {};
        // entities
        Entity entity[config::MAX_ENTITIES] = {};
        u32 free_id_list[config::MAX_ENTITIES] {};
        u32 entity_count = 0;
        u32 free_count = 0;
    };

    bool CreateEntity(Registry* registry, Entity** entity);
    void DestroyEntity(Registry* registry, Entity* entity);
    void ProcessEntities(Registry* registry, renderer::Renderer* renderer);

    void AddComponent(const ComponentFlags component, Entity* entity);
    void RemoveComponent(const ComponentFlags component, Entity* entity);
    bool HasComponent(const ComponentFlags component, const Entity* entity);
} // namespace ecs
