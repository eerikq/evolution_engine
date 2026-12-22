#pragma once
#include <evo/ecs.h>
#include <evo/renderer.h>

namespace ecs {
    void CameraSystem(const Registry* registry, renderer::Renderer* renderer);
    void RenderSystem(const Registry* registry, renderer::Renderer* renderer);
} // namespace ecs
