#include "renderer/gfx/descriptor.h"
#include "renderer/gfx/resources.h"
#include "renderer/gfx/uploader.h"
#include "renderer/renderer_internal.h"
#include "renderer/types/vertex.h"

#include <cassert>
#include <cstring>
#include <evo/assets.h>
#include <evo/assets/image.h>
#include <evo/core/print.h>
#include <evo/renderer.h>

static std::vector<Vertex> ConvertModelToVertexArray(assets::Mesh* mesh) {
    std::vector<Vertex> vertex_array;
    vertex_array.reserve(mesh->index_count);

    for (usize i = 0; i < mesh->index_count; i++) {
        vertex_array.emplace_back(
            Vertex {
                .pos = {mesh->positions[i].x, mesh->positions[i].y, mesh->positions[i].z},
                .normal = {mesh->normals[i].x, mesh->normals[i].y, mesh->normals[i].z},
                .texCoord = {mesh->uvs[i].x, mesh->uvs[i].y},
            }
        );
    }

    return vertex_array;
}

bool renderer::LoadMeshAsset(const char* path, renderer::Renderer* renderer, MeshHandle* handle) {
    gfx::MeshTransferBatch vertex_transfer = {};
    gfx::MeshTransferBatch index_transfer = {};

    gfx::BufferDesc buffer_desc = {};

    // ------------------ import model ------------------
    assets::Mesh mesh;
    assets::LoadObj(path, &mesh);
    std::vector<Vertex> vertex_array = ConvertModelToVertexArray(&mesh);

    vertex_transfer.size = mesh.attributes_size;
    index_transfer.size = mesh.indices_size;

    print::Debug("Attributes Size: {}", mesh.attributes_size);
    print::Debug("Indices Size (mesh): {}", mesh.indices_size);

    // ------------------ create & allocate src buffers ------------------
    buffer_desc.allocation_flags = VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
    buffer_desc.buffer_flags = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;

    buffer_desc.size = vertex_transfer.size;
    gfx::Buffer* vertex_staging_buffer = &renderer->resources.staging_buffer_deletion_queue.emplace_back();
    gfx::CreateBuffer(renderer->uploader.allocator, &buffer_desc, vertex_staging_buffer);
    vertex_transfer.src = vertex_staging_buffer->handle;

    memcpy(vertex_staging_buffer->mapped_data, vertex_array.data(), vertex_transfer.size);

    buffer_desc.size = index_transfer.size;
    gfx::Buffer* index_staging_buffer = &renderer->resources.staging_buffer_deletion_queue.emplace_back();
    gfx::CreateBuffer(renderer->uploader.allocator, &buffer_desc, index_staging_buffer);
    index_transfer.src = index_staging_buffer->handle;

    memcpy(index_staging_buffer->mapped_data, mesh.indices, sizeof(mesh.indices[0]) * mesh.index_count);

    // ------------------ create dst buffers (resources) ------------------
    buffer_desc.allocation_flags = 0;

    buffer_desc.buffer_flags = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    buffer_desc.size = vertex_transfer.size;
    gfx::Buffer* vertex_buffer = &renderer->resources.mesh_vertex_buffer.emplace_back();
    gfx::CreateBuffer(renderer->uploader.allocator, &buffer_desc, vertex_buffer);
    vertex_transfer.dst = vertex_buffer->handle;

    buffer_desc.buffer_flags = VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    buffer_desc.size = index_transfer.size;
    gfx::Buffer* index_buffer = &renderer->resources.mesh_index_buffer.emplace_back();
    gfx::CreateBuffer(renderer->uploader.allocator, &buffer_desc, index_buffer);
    index_transfer.dst = index_buffer->handle;

    // ------------------ submit the transfer operation ------------------
    renderer->uploader.mesh_transfer_queue.push_back(vertex_transfer);
    renderer->uploader.mesh_transfer_queue.push_back(index_transfer);
    assets::FreeMesh(&mesh);

    handle->id = renderer->resources.mesh_vertex_buffer.size() - 1;
    return true;
}

bool renderer::LoadImageAsset(const char* path, renderer::Renderer* renderer, ImageHandle* handle) {
    gfx::ImageTransferBatch image_transfer = {};

    // ------------------ import image ------------------
    assets::Image image;
    assets::LoadImage(path, &image);

    image_transfer.image_extent = {image.width, image.height, 1};

    // ------------------ create & allocate src buffers ------------------
    gfx::BufferDesc buffer_desc = {
        .size = image.size,
        .buffer_flags = VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        .allocation_flags = VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT,
    };
    gfx::Buffer* image_staging_buffer = &renderer->resources.staging_buffer_deletion_queue.emplace_back();
    gfx::CreateBuffer(renderer->uploader.allocator, &buffer_desc, image_staging_buffer);
    image_transfer.src = image_staging_buffer->handle;

    memcpy(image_staging_buffer->mapped_data, image.data, image.size);

    // ------------------ create dst buffers (resources) ------------------
    gfx::GpuImageDesc gpu_image_desc = {
        .extent = {image_transfer.image_extent.width, image_transfer.image_extent.height, 1},
        .format = VK_FORMAT_R8G8B8A8_SRGB,
        .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
    };
    gfx::GpuImage* gpu_image = &renderer->resources.images.emplace_back();
    gfx::CreateGpuImage(renderer->uploader.allocator, &gpu_image_desc, gpu_image);
    image_transfer.dst = gpu_image->handle;

    // ------------------ submit the transfer operation ------------------
    renderer->uploader.image_transfer_queue.push_back(image_transfer);
    assets::FreeImage(&image);

    // ------------------ allocate descriptors ------------------
    gfx::CreateGpuImageView(renderer->device.logical, gpu_image_desc.format, VK_IMAGE_ASPECT_COLOR_BIT, gpu_image);

    VkDescriptorSet* descriptor = &renderer->resources.material_descriptor_sets.emplace_back();
    gfx::AllocateMaterialDescriptorSet(renderer->device.logical, &renderer->pipeline, descriptor);
    gfx::UpdateMaterialDescriptorSet(
        renderer->device.logical, renderer->resources.default_sampler, gpu_image->view, descriptor
    );

    handle->id = renderer->resources.images.size() - 1;
    return true;
}

void renderer::ProcessAssetTransferQueue(renderer::Renderer* renderer) {
    // terrible solution, this should be set once inside renderer initialization, when the rest of the uploader gets created
    // with its own proper command pool and buffer based on the transfer queue
    if (renderer->uploader.command_pool == nullptr) {
        renderer->uploader.command_pool = &renderer->frames[0].command_pool;
        renderer->uploader.command_buffer = &renderer->frames[0].command_buffer;
    }

    usize mesh_transfer_queue_size = renderer->uploader.mesh_transfer_queue.size();
    usize image_transfer_queue_size = renderer->uploader.image_transfer_queue.size();
    usize staging_buffer_deletion_queue_size = renderer->resources.staging_buffer_deletion_queue.size();
    usize total_jobs = mesh_transfer_queue_size + image_transfer_queue_size + staging_buffer_deletion_queue_size;
    if (total_jobs <= 0) return;
    print::Info("Processsing asset transfer queue. Total jobs: {}", total_jobs);
    print::Debug(
        "{} mesh submissions, {} image submissions, {} staging buffers to cleanup", mesh_transfer_queue_size,
        image_transfer_queue_size, staging_buffer_deletion_queue_size
    );

    // ------------------ prepare the command pool ------------------
    vkResetCommandPool(renderer->device.logical, renderer->frames[0].command_pool, 0);
    VkCommandBufferBeginInfo command_buffer_info = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    vkBeginCommandBuffer(renderer->frames[0].command_buffer, &command_buffer_info);

    // mesh transfers
    for (usize i = 0; i < mesh_transfer_queue_size; i++) {
        gfx::MeshTransferBatch* mesh_transfer_batch = &renderer->uploader.mesh_transfer_queue[i];
        assert(mesh_transfer_batch != nullptr);

        gfx::CmdCopyDataToBuffer(&renderer->uploader, mesh_transfer_batch);
    }

    // image transfers
    for (usize i = 0; i < image_transfer_queue_size; i++) {
        gfx::ImageTransferBatch* image_transfer_batch = &renderer->uploader.image_transfer_queue[i];
        assert(image_transfer_batch != nullptr);
        gfx::CmdCopyDataToTexture(&renderer->uploader, image_transfer_batch);
    }

    // ------------------ reset the command pool ------------------
    vkEndCommandBuffer(renderer->frames[0].command_buffer);
    VkSubmitInfo submit = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .commandBufferCount = 1,
        .pCommandBuffers = &renderer->frames[0].command_buffer,
    };
    vkQueueSubmit(renderer->device.graphics_queue, 1, &submit, nullptr);
    vkQueueWaitIdle(renderer->device.graphics_queue); // wait until submission is 100% complete
    vkResetCommandPool(renderer->device.logical, renderer->frames[0].command_pool, 0);

    // ------------------ clean up the temp buffers ------------------
    for (usize i = 0; i < staging_buffer_deletion_queue_size; i++) {
        gfx::DestroyBuffer(renderer->uploader.allocator, &renderer->resources.staging_buffer_deletion_queue[i]);
    }

    renderer->uploader.mesh_transfer_queue.clear();
    renderer->uploader.image_transfer_queue.clear();
    renderer->resources.staging_buffer_deletion_queue.clear();
}
