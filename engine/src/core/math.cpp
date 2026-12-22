#include "core/math_internal.h"

#include <evo/core/math.h>
#include <evo/core/types.h>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/quaternion_geometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

f32 math::ToRadians(f32 degrees) {
    return degrees * (math::Pi / 180.0f);
}
vec3 math::ToRadians(vec3 degrees) {
    return degrees * (math::Pi / 180.0f);
}
vec3 math::ToDegrees(vec3 radians) {
    return radians * (180.0f / math::Pi);
}
f32 math::ToDegrees(f32 radians) {
    return radians * (180.0f / math::Pi);
}

vec4 math::Normalize(vec4 vec) {
    return ToMath(glm::normalize(ToGlm(vec)));
}
vec3 math::Normalize(vec3 vec) {
    return ToMath(glm::normalize(ToGlm(vec)));
}
vec2 math::Normalize(vec2 vec) {
    return ToMath(glm::normalize(ToGlm(vec)));
}

vec4x4 math::Inverse(vec4x4 matrix) {
    return ToMath(glm::inverse(ToGlm(matrix)));
}

// model matrices
vec4x4 math::Translate(vec3 offset) {
    return ToMath(glm::translate(glm::mat4x4(1.0f), ToGlm(offset)));
}
vec4x4 math::Rotate(vec3 rotation) {
    return ToMath(glm::toMat4(glm::quat(ToGlm(rotation))));
}
vec4x4 math::Scale(vec3 scale) {
    return ToMath(glm::scale(glm::mat4x4(1.0f), ToGlm(scale)));
}

// view & projection matrices
vec4x4 math::LookAt(vec3 eye, vec3 center, vec3 up) {
    return ToMath(glm::lookAt(ToGlm(eye), ToGlm(center), ToGlm(up)));
}
vec4x4 math::Perspective(f32 vertical_fov, f32 aspect_ratio, f32 near_plane, f32 far_plane) {
    return ToMath(glm::perspective(ToRadians(vertical_fov), aspect_ratio, near_plane, far_plane));
}
vec4x4 math::Orthographic(f32 left, f32 right, f32 bottom, f32 top, f32 near_plane, f32 far_plane) {
    return ToMath(glm::ortho(left, right, bottom, top, near_plane, far_plane));
}
