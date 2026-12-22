#include <evo/core/math.h>
#include <evo/core/types.h>

struct UniformBufferObject {
    vec4x4 view;
    vec4x4 proj;

    vec3 sun_direction = {0.0f, 0.0f, 0.0f};
    f32 ambient_intensity = 1.0f;
    vec3 sun_color = {1.0f, 1.0f, 1.0f};
    f32 sun_intensity = 1.0f;
    vec3 camera_position = {0.0f, 0.0f, 0.0f};
    f32 shininess = 0.5f;
};
