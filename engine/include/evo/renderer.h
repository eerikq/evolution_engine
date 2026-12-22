#pragma once
#include <evo/core/math.h>
#include <evo/core/time.h>
#include <evo/core/types.h>

namespace platform {
    struct Window;
} // namespace platform

namespace ecs {
    struct Registry;
} // namespace ecs

namespace renderer {
    // these can probably be removed. there isnt really a reason to keep these editable by the place that creates the renderer
    struct RendererDesc {
        const char* required_validation_layers[1] = {};
        const char* required_device_extensions[1] = {};
    };

    struct Renderer;

    // runtime
    bool Create(const platform::Window* window, const RendererDesc* desc, Renderer** renderer_handle);
    void Destroy(platform::Window* window, Renderer** renderer_handle);

    void DrawFrame(Renderer* renderer);
    bool ResizeOutput(const ivec2 new_resolution, Renderer* renderer);
    bool ResizeContent(const ivec2 new_resolution, Renderer* renderer);

    ivec2 GetOutputResolution(const Renderer* renderer);
    ivec2 GetContentResolution(const Renderer* renderer);
    ivec2 GetInternalResolution(const Renderer* renderer);

    // assets
    struct MeshHandle {
        u32 id = u32_max;
    };
    struct ImageHandle {
        u32 id = u32_max;
    };

    bool LoadMeshAsset(const char* path, Renderer* renderer, MeshHandle* handle);
    bool LoadImageAsset(const char* path, Renderer* renderer, ImageHandle* handle);
    void ProcessAssetTransferQueue(Renderer* renderer);

    // scene
    struct RenderObject {
        MeshHandle mesh = {};
        ImageHandle material = {};
        vec4x4 model_matrix = {};
    };

    struct ViewportRect {
        vec2 offset = {0.0f, 0.0f};
        vec2 extent = {1.0f, 1.0f};
    };
    struct RenderCamera {
        ViewportRect viewport_rect = {};
        vec4x4 view_matrix = {};
        vec4x4 proj_matrix = {};
        vec3 clear_color = {};
    };

    void SubmitRenderObjects(const RenderObject* render_objects, const u32 render_object_count, Renderer* renderer);
    void SubmitRenderCameras(const RenderCamera* render_cameras, const u32 render_camera_count, Renderer* renderer);

    // definitely shouldnt be here
    namespace imgui {
        bool CreateContext(const platform::Window* window, const Renderer* renderer);
        void DestroyContext();

        void Process(const core::Time* time, ecs::Registry* registry, Renderer* renderer);
        void Render(Renderer* renderer);
    } // namespace imgui
}; // namespace renderer
