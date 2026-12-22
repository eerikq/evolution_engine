#pragma once
#include <evo/core/math.h>
#include <evo/core/types.h>

namespace ecs {
    enum ComponentFlags : u32 {
        None = 0,
        Name = 1 << 0,
        Position = 1 << 1,
        Rotation = 1 << 2,
        Scale = 1 << 3,
        Mesh = 1 << 4,
        Camera = 1 << 5,
        CameraController = 1 << 6,
        All = u32_max,
    };

    // clang-format off
    inline constexpr ComponentFlags operator | (ComponentFlags a, ComponentFlags b) { return (ComponentFlags)((u32)a | (u32)b); }
    inline constexpr ComponentFlags operator & (ComponentFlags a, ComponentFlags b) { return (ComponentFlags)((u32)a & (u32)b); }
    inline constexpr ComponentFlags operator ~ (ComponentFlags a) { return (ComponentFlags)(~(u32)a); }

    inline constexpr ComponentFlags &operator |= (ComponentFlags &a, ComponentFlags b) {
        a = a | b;
        return a;
    }
    inline constexpr ComponentFlags &operator &= (ComponentFlags &a, ComponentFlags b) {
        a = a & b;
        return a;
    }
    // clang-format on

    struct NameComponent {
        inline constexpr static usize MAX_LENGTH = 64;
        char value[NameComponent::MAX_LENGTH] = "New Entity";
    };

    struct PositionComponent {
        vec3 position = {0.0f, 0.0f, 0.0f};
    };
    struct RotationComponent {
        vec3 rotation = {0.0f, 0.0f, 0.0f};
    };
    struct ScaleComponent {
        vec3 scale = {1.0f, 1.0f, 1.0f};
    };

    struct MeshComponent {
        u32 mesh_handle = 0;
        u32 image_handle = 0;
    };

    struct CameraComponent {
        inline constexpr static vec3 CAMERA_UP = {0.0f, 0.0f, 1.0f};
        vec3 clear_color = {0.2157f, 0.5490f, 1.0f};
        vec2 viewport_offset = {0.0f, 0.0f};
        vec2 viewport_extent = {1.0f, 1.0f};
        f32 near_plane = 0.1f;
        f32 far_plane = 100.0f;
        f32 fov = 80.0f;
        f32 orthographic_size = 2.0f;
        bool is_orthographic = false;
    };

    struct CameraControllerComponent {
        inline constexpr static f32 CAMERA_SPEED_MIN = 0.25f;
        inline constexpr static f32 CAMERA_SPEED_MAX = 32.0f;
        inline constexpr static f32 SENSITIVITY_MIN = 0.01f;
        inline constexpr static f32 SENSITIVITY_MAX = 1.0f;
        f32 camera_speed = 4.0f;
        f32 sensitivity = 0.125f;
    };
} // namespace ecs
