#pragma once
#include <evo/core/types.h>

// need to put these comments here until i figure out why the fuck clang-format is tweaking
// clang-format off
// ------------------ vec4 ------------------
struct vec4 {
    union { f32 x = 0.0f; f32 r; };
    union { f32 y = 0.0f; f32 g; };
    union { f32 z = 0.0f; f32 b; };
    union { f32 w = 0.0f; f32 a; };
};

constexpr vec4 operator + (vec4 a, vec4 b) { return { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }; }
constexpr vec4 operator - (vec4 a, vec4 b) { return { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }; }
constexpr vec4 operator * (vec4 a, vec4 b) { return { a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w }; }
constexpr vec4 operator * (f32 a, vec4 b) { return { a * b.x, a * b.y, a * b.z, a * b.w }; }
constexpr vec4 operator * (vec4 a, f32 b) { return { a.x * b, a.y * b, a.z * b, a.w * b }; }
constexpr vec4 operator / (vec4 a, vec4 b) { return { a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w }; }
constexpr vec4 operator / (vec4 a, f32 b) { return { a.x / b, a.y / b, a.z / b, a.w / b }; }
constexpr vec4 operator - (vec4 a) { return { -a.x, -a.y, -a.z, -a.w }; }

constexpr vec4 &operator += (vec4 &a, vec4 b) { return a = a + b; }
constexpr vec4 &operator -= (vec4 &a, vec4 b) { return a = a - b; }
constexpr vec4 &operator *= (vec4 &a, vec4 b) { return a = a * b; }
constexpr vec4 &operator *= (vec4 &a, f32 b) { return a = a * b; }
constexpr vec4 &operator /= (vec4 &a, vec4 b) { return a = a / b; }
constexpr vec4 &operator /= (vec4 &a, f32 b) { return a = a / b; }

constexpr bool operator == (vec4 a, vec4 b) { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; }
constexpr bool operator != (vec4 a, vec4 b) { return !(a == b); }

// ------------------ vec3 ------------------
struct vec3 {
    union { f32 x = 0.0f; f32 r; };
    union { f32 y = 0.0f; f32 g; };
    union { f32 z = 0.0f; f32 b; };
};

constexpr vec3 operator + (vec3 a, vec3 b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
constexpr vec3 operator - (vec3 a, vec3 b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
constexpr vec3 operator * (vec3 a, vec3 b) { return { a.x * b.x, a.y * b.y, a.z * b.z }; }
constexpr vec3 operator * (f32 a, vec3 b) { return { a * b.x, a * b.y, a * b.z  }; }
constexpr vec3 operator * (vec3 a, f32 b) { return { a.x * b, a.y * b, a.z * b }; }
constexpr vec3 operator / (vec3 a, vec3 b) { return { a.x / b.x, a.y / b.y, a.z / b.z }; }
constexpr vec3 operator / (vec3 a, f32 b) { return { a.x / b, a.y / b, a.z / b }; }
constexpr vec3 operator - (vec3 a) { return { -a.x, -a.y, -a.z }; }

constexpr vec3 &operator += (vec3 &a, vec3 b) { return a = a + b; }
constexpr vec3 &operator -= (vec3 &a, vec3 b) { return a = a - b; }
constexpr vec3 &operator *= (vec3 &a, vec3 b) { return a = a * b; }
constexpr vec3 &operator *= (vec3 &a, f32 b) { return a = a * b; }
constexpr vec3 &operator /= (vec3 &a, vec3 b) { return a = a / b; }
constexpr vec3 &operator /= (vec3 &a, f32 b) { return a = a / b; }

constexpr bool operator == (vec3 a, vec3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
constexpr bool operator != (vec3 a, vec3 b) { return !(a == b); }

// ------------------ vec2 ------------------
struct vec2 {
    union { f32 x = 0.0f; f32 u; };
    union { f32 y = 0.0f; f32 v; };
};

constexpr vec2 operator + (vec2 a, vec2 b) { return { a.x + b.x, a.y + b.y }; }
constexpr vec2 operator - (vec2 a, vec2 b) { return { a.x - b.x, a.y - b.y }; }
constexpr vec2 operator * (vec2 a, vec2 b) { return { a.x * b.x, a.y * b.y }; }
constexpr vec2 operator * (f32 a, vec2 b) { return { a * b.x, a * b.y }; }
constexpr vec2 operator * (vec2 a, f32 b) { return { a.x * b, a.y * b }; }
constexpr vec2 operator / (vec2 a, vec2 b) { return { a.x / b.x, a.y / b.y }; }
constexpr vec2 operator / (vec2 a, f32 b) { return { a.x / b, a.y / b }; }
constexpr vec2 operator - (vec2 a) { return { -a.x, -a.y }; }

constexpr vec2 &operator += (vec2 &a, vec2 b) { return a = a + b; }
constexpr vec2 &operator -= (vec2 &a, vec2 b) { return a = a - b; }
constexpr vec2 &operator *= (vec2 &a, vec2 b) { return a = a * b; }
constexpr vec2 &operator *= (vec2 &a, f32 b) { return a = a * b; }
constexpr vec2 &operator /= (vec2 &a, vec2 b) { return a = a / b; }
constexpr vec2 &operator /= (vec2 &a, f32 b) { return a = a / b; }

constexpr bool operator == (vec2 a, vec2 b) { return a.x == b.x && a.y == b.y; }
constexpr bool operator != (vec2 a, vec2 b) { return !(a == b); }

// ------------------ ivec4 ------------------
struct ivec4 {
    union { i32 x = 0; i32 r; };
    union { i32 y = 0; i32 g; };
    union { i32 z = 0; i32 b; };
    union { i32 w = 0; i32 a; };
};

constexpr ivec4 operator + (ivec4 a, ivec4 b) { return { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }; }
constexpr ivec4 operator - (ivec4 a, ivec4 b) { return { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }; }
constexpr ivec4 operator * (ivec4 a, ivec4 b) { return { a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w }; }
constexpr ivec4 operator * (i32 a, ivec4 b) { return { a * b.x, a * b.y, a * b.z, a * b.w }; }
constexpr ivec4 operator * (ivec4 a, i32 b) { return { a.x * b, a.y * b, a.z * b, a.w * b }; }
constexpr ivec4 operator / (ivec4 a, ivec4 b) { return { a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w }; }
constexpr ivec4 operator / (ivec4 a, i32 b) { return { a.x / b, a.y / b, a.z / b, a.w / b }; }
constexpr ivec4 operator - (ivec4 a) { return { -a.x, -a.y, -a.z, -a.w }; }

constexpr ivec4 &operator += (ivec4 &a, ivec4 b) { return a = a + b; }
constexpr ivec4 &operator -= (ivec4 &a, ivec4 b) { return a = a - b; }
constexpr ivec4 &operator *= (ivec4 &a, ivec4 b) { return a = a * b; }
constexpr ivec4 &operator *= (ivec4 &a, i32 b) { return a = a * b; }
constexpr ivec4 &operator /= (ivec4 &a, ivec4 b) { return a = a / b; }
constexpr ivec4 &operator /= (ivec4 &a, i32 b) { return a = a / b; }

constexpr bool operator == (ivec4 a, ivec4 b) { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; }
constexpr bool operator != (ivec4 a, ivec4 b) { return !(a == b); }

// ------------------ ivec3 ------------------
struct ivec3 {
    union { i32 x = 0; i32 r; };
    union { i32 y = 0; i32 g; };
    union { i32 z = 0; i32 b; };
};

constexpr ivec3 operator + (ivec3 a, ivec3 b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
constexpr ivec3 operator - (ivec3 a, ivec3 b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
constexpr ivec3 operator * (ivec3 a, ivec3 b) { return { a.x * b.x, a.y * b.y, a.z * b.z }; }
constexpr ivec3 operator * (i32 a, ivec3 b) { return { a * b.x, a * b.y, a * b.z  }; }
constexpr ivec3 operator * (ivec3 a, i32 b) { return { a.x * b, a.y * b, a.z * b }; }
constexpr ivec3 operator / (ivec3 a, ivec3 b) { return { a.x / b.x, a.y / b.y, a.z / b.z }; }
constexpr ivec3 operator / (ivec3 a, i32 b) { return { a.x / b, a.y / b, a.z / b }; }
constexpr ivec3 operator - (ivec3 a) { return { -a.x, -a.y, -a.z }; }

constexpr ivec3 &operator += (ivec3 &a, ivec3 b) { return a = a + b; }
constexpr ivec3 &operator -= (ivec3 &a, ivec3 b) { return a = a - b; }
constexpr ivec3 &operator *= (ivec3 &a, ivec3 b) { return a = a * b; }
constexpr ivec3 &operator *= (ivec3 &a, i32 b) { return a = a * b; }
constexpr ivec3 &operator /= (ivec3 &a, ivec3 b) { return a = a / b; }
constexpr ivec3 &operator /= (ivec3 &a, i32 b) { return a = a / b; }

constexpr bool operator == (ivec3 a, ivec3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
constexpr bool operator != (ivec3 a, ivec3 b) { return !(a == b); }

// ------------------ ivec2 ------------------
struct ivec2 {
    union { i32 x = 0; i32 u; };
    union { i32 y = 0; i32 v; };
};

constexpr ivec2 operator + (ivec2 a, ivec2 b) { return { a.x + b.x, a.y + b.y }; }
constexpr ivec2 operator - (ivec2 a, ivec2 b) { return { a.x - b.x, a.y - b.y }; }
constexpr ivec2 operator * (ivec2 a, ivec2 b) { return { a.x * b.x, a.y * b.y }; }
constexpr ivec2 operator * (i32 a, ivec2 b) { return { a * b.x, a * b.y }; }
constexpr ivec2 operator * (ivec2 a, i32 b) { return { a.x * b, a.y * b }; }
constexpr ivec2 operator / (ivec2 a, ivec2 b) { return { a.x / b.x, a.y / b.y }; }
constexpr ivec2 operator / (ivec2 a, i32 b) { return { a.x / b, a.y / b }; }
constexpr ivec2 operator - (ivec2 a) { return { -a.x, -a.y }; }

constexpr ivec2 &operator += (ivec2 &a, ivec2 b) { return a = a + b; }
constexpr ivec2 &operator -= (ivec2 &a, ivec2 b) { return a = a - b; }
constexpr ivec2 &operator *= (ivec2 &a, ivec2 b) { return a = a * b; }
constexpr ivec2 &operator *= (ivec2 &a, i32 b) { return a = a * b; }
constexpr ivec2 &operator /= (ivec2 &a, ivec2 b) { return a = a / b; }
constexpr ivec2 &operator /= (ivec2 &a, i32 b) { return a = a / b; }

constexpr bool operator == (ivec2 a, ivec2 b) { return a.x == b.x && a.y == b.y; }
constexpr bool operator != (ivec2 a, ivec2 b) { return !(a == b); }

// ------------------ vec4x4 ------------------
struct vec4x4 {
    vec4 columns[4] = {
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f},
    };

    constexpr vec4 &operator [] (u32 column) { return { columns[column] }; }
};
constexpr vec4 operator * (vec4x4 &a, vec4 b) { return { a[0] * b.x + a[1] * b.y + a[2] * b.z + a[3] * b.w}; }
constexpr vec4x4 operator * (vec4x4 &a, vec4x4 b) {
    vec4x4 m;

    for(usize i = 0; i < 4; ++i) {
        m[i] = a * b[i];
    }

    return m;
}

constexpr vec4x4 &operator *= (vec4x4 &a, vec4x4 b) { return a = a * b; }
// clang-format on

// ------------------ functions ------------------
namespace math {
    inline constexpr f32 Pi = 3.1415927410125732421875f;

    f32 ToRadians(f32 degrees);
    vec3 ToRadians(vec3 degrees);
    f32 ToDegrees(f32 radians);
    vec3 ToDegrees(vec3 radians);

    vec4 Normalize(vec4 vec);
    vec3 Normalize(vec3 vec);
    vec2 Normalize(vec2 vec);

    vec4x4 Inverse(vec4x4 matrix);

    // model matrices
    vec4x4 Translate(vec3 offset);
    vec4x4 Rotate(vec3 rotation);
    vec4x4 Scale(vec3 scale);

    // view & projection matrices
    vec4x4 LookAt(vec3 eye, vec3 center, vec3 up);
    vec4x4 Perspective(f32 vertical_fov, f32 aspect_ratio, f32 near_plane, f32 far_plane);
    vec4x4 Orthographic(f32 left, f32 right, f32 bottom, f32 top, f32 near_plane, f32 far_plane);

} // namespace math
