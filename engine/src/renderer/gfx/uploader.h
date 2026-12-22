#pragma once
#include <vector>
#include <volk.h>
//
#include <vk_mem_alloc.h>

namespace gfx {
    struct MeshTransferBatch {
        VkBuffer src = nullptr;
        VkBuffer dst = nullptr;
        VkDeviceSize src_offset = 0;
        VkDeviceSize dst_offset = 0;
        VkDeviceSize size = 0;
    };

    struct ImageTransferBatch {
        VkBuffer src = nullptr;
        VkImage dst = nullptr;
        VkExtent3D image_extent = {};
        VkDeviceSize src_offset = 0;
    };

    struct Uploader {
        VmaAllocator allocator = nullptr;
        // these are currently pointers to another pool and buffer instead of owning a pool and buffer because
        // currently there is no need for a full uploader, but is something that will be implemented in the future
        VkCommandPool* command_pool = nullptr;
        VkCommandBuffer* command_buffer = nullptr;

        std::vector<gfx::MeshTransferBatch> mesh_transfer_queue = {};
        std::vector<gfx::ImageTransferBatch> image_transfer_queue = {};
    };

    bool CreateStagingBuffer(const gfx::Uploader* uploader, const void* data, const VkDeviceSize size, VkBuffer* buffer);

    void CmdCopyDataToBuffer(const Uploader* uploader, const MeshTransferBatch* transfer_info);
    void CmdCopyDataToTexture(const Uploader* uploader, const ImageTransferBatch* transfer_info);
} // namespace gfx
