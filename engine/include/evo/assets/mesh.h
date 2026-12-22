#pragma once
#include <evo/core/math.h>
#include <evo/core/types.h>

namespace assets {
    struct Mesh {
        vec3* positions = nullptr;
        vec3* normals = nullptr;
        vec2* uvs = nullptr;
        u32* indices = nullptr;
        usize attributes_size = 0;
        usize indices_size = 0;
        u32 vertex_count = 0;
        u32 index_count = 0;
        // comes later with gltf:
        // vec4* colors
        // vec4* tangents
        // f32*  skinning_weights
        // u32*  bone_indices
    };

    void LoadObj(const char* path, Mesh* mesh);
    void FreeMesh(Mesh* mesh);
} // namespace assets
