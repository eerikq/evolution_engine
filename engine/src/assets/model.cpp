#include <evo/assets/mesh.h>
#include <evo/core/math.h>
#include <evo/core/print.h>
#include <tiny_obj_loader.h>
#include <vector>

void assets::LoadObj(const char* path, Mesh* mesh) {
    if (path == nullptr || mesh == nullptr) {
        print::Error("Invalid LoadObj() input");
        return;
    }

    tinyobj::attrib_t attributes;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warnings, errors;

    if (!tinyobj::LoadObj(&attributes, &shapes, &materials, &warnings, &errors, path)) {
        print::Error("Failed to import .obj mesh. {}", errors);
        return;
    }

    usize total_indices = 0;
    for (usize i = 0; i < shapes.size(); i++) {
        total_indices += shapes[i].mesh.indices.size();
    }

    mesh->positions = new vec3[total_indices];
    mesh->normals = new vec3[total_indices];
    mesh->uvs = new vec2[total_indices];
    mesh->indices = new u32[total_indices];

    mesh->attributes_size += sizeof(mesh->positions[0]) * total_indices;
    mesh->attributes_size += sizeof(mesh->normals[0]) * total_indices;
    mesh->attributes_size += sizeof(mesh->uvs[0]) * total_indices;
    mesh->indices_size = sizeof(mesh->indices[0]) * total_indices;

    for (usize i = 0; i < shapes.size(); i++) {
        tinyobj::shape_t* shape = &shapes[i];
        tinyobj::mesh_t* current_mesh = &shape->mesh;

        for (int j = 0; j < current_mesh->indices.size(); j++) {
            vec3 position = {
                attributes.vertices[current_mesh->indices[j].vertex_index * 3],
                attributes.vertices[current_mesh->indices[j].vertex_index * 3 + 1],
                attributes.vertices[current_mesh->indices[j].vertex_index * 3 + 2],
            };
            vec3 normal = {
                attributes.normals[current_mesh->indices[j].normal_index * 3],
                attributes.normals[current_mesh->indices[j].normal_index * 3 + 1],
                attributes.normals[current_mesh->indices[j].normal_index * 3 + 2],
            };
            vec2 tex_coord = {
                attributes.texcoords[current_mesh->indices[j].texcoord_index * 2],
                1.0f - attributes.texcoords[current_mesh->indices[j].texcoord_index * 2 + 1],
            };

            /* deduplicaiton check ↓
                if (unique_vertices.count(vertex) == 0) {
                    unique_vertices[vertex] = static_cast<uint32_t>(vertex_buffer->size());
                    vertex_buffer->push_back(vertex);
                }

                index_buffer->push_back(unique_vertices[vertex]);
            */

            mesh->positions[mesh->vertex_count] = position;
            mesh->normals[mesh->vertex_count] = normal;
            mesh->uvs[mesh->vertex_count] = tex_coord;
            mesh->indices[mesh->index_count] = mesh->vertex_count;

            mesh->vertex_count++;
            mesh->index_count++;
        }
    }
}
void assets::FreeMesh(Mesh* mesh) {
    if (mesh == nullptr) return;

    delete[] mesh->positions;
    delete[] mesh->normals;
    delete[] mesh->uvs;
    delete[] mesh->indices;

    mesh->positions = nullptr;
    mesh->normals = nullptr;
    mesh->uvs = nullptr;
    mesh->indices = nullptr;
    mesh->vertex_count = 0;
    mesh->index_count = 0;
}
