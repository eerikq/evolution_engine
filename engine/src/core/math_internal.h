#pragma once
#include <evo/core/math.h>
#include <glm/ext/matrix_transform.hpp>
#include <glm/glm.hpp>

// clang-format off
// --------------------------- vec types ---------------------------
inline constexpr glm::vec2 ToGlm(vec2 vec) { return {vec.x, vec.y}; };
inline constexpr glm::vec3 ToGlm(vec3 vec) { return {vec.x, vec.y, vec.z}; };
inline constexpr glm::vec4 ToGlm(vec4 vec) { return {vec.x, vec.y, vec.z, vec.w}; };

inline constexpr vec2 ToMath(glm::vec2 vec) { return {vec.x, vec.y}; };
inline constexpr vec3 ToMath(glm::vec3 vec) { return {vec.x, vec.y, vec.z}; };
inline constexpr vec4 ToMath(glm::vec4 vec) { return {vec.x, vec.y, vec.z, vec.w}; };

// --------------------------- ivec types ---------------------------
inline constexpr glm::ivec2 ToGlm(ivec2 vec) { return {vec.x, vec.y}; };
inline constexpr glm::ivec3 ToGlm(ivec3 vec) { return {vec.x, vec.y, vec.z}; };
inline constexpr glm::ivec4 ToGlm(ivec4 vec) { return {vec.x, vec.y, vec.z, vec.w}; };

inline constexpr ivec2 ToMath(glm::ivec2 vec) { return {vec.x, vec.y}; };
inline constexpr ivec3 ToMath(glm::ivec3 vec) { return {vec.x, vec.y, vec.z}; };
inline constexpr ivec4 ToMath(glm::ivec4 vec) { return {vec.x, vec.y, vec.z, vec.w}; };
// --------------------------- matrix types ---------------------------
inline constexpr glm::mat4x4 ToGlm(vec4x4 matrix) { return { ToGlm(matrix[0]), ToGlm(matrix[1]), ToGlm(matrix[2]), ToGlm(matrix[3]) }; };

inline constexpr vec4x4 ToMath(glm::mat4x4 matrix) { return { ToMath(matrix[0]), ToMath(matrix[1]), ToMath(matrix[2]), ToMath(matrix[3]) }; }
// clang-format on
