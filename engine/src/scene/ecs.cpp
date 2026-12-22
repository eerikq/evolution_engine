#include "systems.h"

#include <evo/components.h>
#include <evo/core/print.h>
#include <evo/ecs.h>

bool ecs::CreateEntity(Registry* registry, Entity** entity) {
    if (registry == nullptr || entity == nullptr) {
        print::Error("Invalid CreateEntity() input");
        return false;
    }

    u32 id;
    // check for available reuse first
    if (registry->free_count > 0) {
        registry->free_count--;
        id = registry->free_id_list[registry->free_count];
    } else if (registry->entity_count < config::MAX_ENTITIES) {
        id = registry->entity_count;
        registry->entity_count++;
    } else {
        print::Error("Cannot create new entity, max entity cap reached!");
        *entity = nullptr;
        return false;
    }

    registry->entity[id].components = ComponentFlags::None;
    registry->entity[id].id = id;
    registry->entity[id].is_active = true;

    // TODO: figure out a better way of doing this
    registry->position[id] = {};
    registry->rotation[id] = {};
    registry->scale[id] = {};
    registry->camera[id] = {};

    *entity = &registry->entity[id];

    print::Debug("Created entity {} / {}", id, config::MAX_ENTITIES);
    return true;
}
void ecs::DestroyEntity(Registry* registry, Entity* entity) {
    if (registry == nullptr || entity == nullptr) {
        print::Error("Invalid DestroyEntity() input");
        return;
    }

    if (!entity->is_active) {
        print::Error("Cannot destroy an inactive entity");
        return;
    }

    entity->components = ComponentFlags::None;
    entity->is_active = false;

    registry->free_id_list[registry->free_count] = entity->id;
    registry->free_count++;
    registry->entity_count--;

    print::Debug("Destroyed entity {} / {}", entity->id, config::MAX_ENTITIES);
}
void ecs::ProcessEntities(Registry* registry, renderer::Renderer* renderer) {
    if (registry == nullptr) {
        print::Error("Invalid ProcessEntities() input");
        return;
    }

    if (registry->entity_count == 0) return;

    ecs::CameraSystem(registry, renderer);
    ecs::RenderSystem(registry, renderer);
}

void ecs::AddComponent(const ComponentFlags component, Entity* entity) {
    if (entity == nullptr) {
        print::Error("Invalid AddComponent() input");
        return;
    }

    entity->components |= component;
}
void ecs::RemoveComponent(const ComponentFlags component, Entity* entity) {
    if (entity == nullptr) {
        print::Error("Invalid RemoveComponent() input");
        return;
    }

    entity->components &= ~component;
}
bool ecs::HasComponent(const ComponentFlags component, const Entity* entity) {
    if (entity == nullptr) {
        print::Error("Invalid HasComponent() input");
        return false;
    }

    return (entity->components & component) == component;
}
