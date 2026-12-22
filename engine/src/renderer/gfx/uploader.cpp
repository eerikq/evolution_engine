#include "uploader.h"

#include "renderer/gfx/command.h"

#include <evo/core/print.h>

bool gfx::CreateStagingBuffer(const gfx::Uploader* uploader, const void* data, const VkDeviceSize size, VkBuffer* buffer) {
    VmaAllocationInfo allocation_info;
    VmaAllocation allocation;

    VmaAllocationCreateInfo allocation_create_info = {
        .flags = VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT,
        .usage = VMA_MEMORY_USAGE_AUTO,
    };
    VkBufferCreateInfo create_info = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = size,
        .usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    };

    if (vmaCreateBuffer(uploader->allocator, &create_info, &allocation_create_info, buffer, &allocation, &allocation_info)) {
        print::Error("Failed to create a staging buffer or allocate the memory for it");
        return false;
    }
    if (vmaCopyMemoryToAllocation(uploader->allocator, data, allocation, 0, size)) {
        print::Error("Failed to copy memory to staging buffer");
        return false;
    }

    // vmaFreeMemory(uploader->allocator, allocation);
    // staging buffer should be freed after the transfer has occured

    return true;
}

void gfx::CmdCopyDataToBuffer(const Uploader* uploader, const MeshTransferBatch* transfer_info) {
    VkBufferCopy copy_info = {
        .srcOffset = transfer_info->src_offset,
        .dstOffset = transfer_info->dst_offset,
        .size = transfer_info->size,
    };
    vkCmdCopyBuffer(*uploader->command_buffer, transfer_info->src, transfer_info->dst, 1, &copy_info);
}

void gfx::CmdCopyDataToTexture(const Uploader* uploader, const ImageTransferBatch* transfer_info) {
    gfx::ImageTransitionDesc transition_to_dst_transfer = {
        .old_layout = VK_IMAGE_LAYOUT_UNDEFINED,
        .new_layout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
        .src_stage_mask = VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT,
        .dst_stage_mask = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
        .src_access_mask = 0,
        .dst_access_mask = VK_ACCESS_2_TRANSFER_WRITE_BIT,
        .aspect_flags = VK_IMAGE_ASPECT_COLOR_BIT,
    };
    gfx::CmdTransitionImageLayout(*uploader->command_buffer, transfer_info->dst, &transition_to_dst_transfer);

    VkBufferImageCopy region {
        .bufferOffset = transfer_info->src_offset,
        .bufferRowLength = 0,
        .bufferImageHeight = 0,
        .imageSubresource =
            {
                .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                .mipLevel = 0,
                .baseArrayLayer = 0,
                .layerCount = 1,
            },
        .imageOffset = {0, 0, 0},
        .imageExtent = transfer_info->image_extent
    };
    vkCmdCopyBufferToImage(
        *uploader->command_buffer, transfer_info->src, transfer_info->dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region
    );

    gfx::ImageTransitionDesc transition_to_read_only = {
        .old_layout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
        .new_layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
        .src_stage_mask = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
        .dst_stage_mask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT,
        .src_access_mask = VK_ACCESS_2_TRANSFER_WRITE_BIT,
        .dst_access_mask = VK_ACCESS_2_SHADER_READ_BIT,
        .aspect_flags = VK_IMAGE_ASPECT_COLOR_BIT,
    };
    gfx::CmdTransitionImageLayout(*uploader->command_buffer, transfer_info->dst, &transition_to_read_only);
}
