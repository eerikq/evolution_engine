#include "renderer/gfx/resources.h"

#include <evo/core/print.h>

bool gfx::CreateBuffer(const VmaAllocator allocator, const BufferDesc* desc, Buffer* buffer) {
    VkBufferCreateInfo buffer_create_info = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = desc->size,
        .usage = desc->buffer_flags,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    };
    VmaAllocationCreateInfo allocation_create_info = {
        .flags = desc->allocation_flags,
        .usage = VMA_MEMORY_USAGE_AUTO,
    };

    VmaAllocationInfo allocation_info;
    if (vmaCreateBuffer(
            allocator, &buffer_create_info, &allocation_create_info, &buffer->handle, &buffer->allocation, &allocation_info
        )) {
        print::Error("Failed to create buffer");
        return false;
    }

    buffer->mapped_data = allocation_info.pMappedData;
    buffer->size = desc->size;

    print::Debug("Created buffer");
    return true;
}
void gfx::DestroyBuffer(const VmaAllocator allocator, Buffer* buffer) {
    vmaDestroyBuffer(allocator, buffer->handle, buffer->allocation);

    buffer->handle = nullptr;
    buffer->mapped_data = nullptr;
    buffer->allocation = nullptr;
    buffer->size = 0;
}

bool gfx::CreateGpuImage(const VmaAllocator allocator, const GpuImageDesc* desc, GpuImage* image) {
    VkImageCreateInfo create_info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = desc->format,
        .extent = desc->extent,
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = desc->usage,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
    };

    VmaAllocationCreateInfo allocation_info = {
        .flags = 0,
        .usage = VMA_MEMORY_USAGE_AUTO,
    };

    if (vmaCreateImage(allocator, &create_info, &allocation_info, &image->handle, &image->allocation, nullptr)) {
        print::Error("Failed to create texture");
        return false;
    }

    print::Debug("Created texture");
    return true;
}
void gfx::DestroyGpuImage(const VkDevice logical_device, const VmaAllocator allocator, GpuImage* texture) {
    if (texture->view != nullptr) {
        vkDestroyImageView(logical_device, texture->view, nullptr);
        texture->view = nullptr;
    }

    vmaDestroyImage(allocator, texture->handle, texture->allocation);
    texture->handle = nullptr;
    texture->allocation = nullptr;
}

bool gfx::CreateGpuImageView(
    const VkDevice logical_device, const VkFormat texture_format, const VkImageAspectFlags aspect_flags, GpuImage* texture
) {
    VkImageViewCreateInfo view_create_info {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = texture->handle,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = texture_format,
        .components =
            {
                .r = VK_COMPONENT_SWIZZLE_IDENTITY,
                .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                .a = VK_COMPONENT_SWIZZLE_IDENTITY,
            },
        .subresourceRange = {
            .aspectMask = aspect_flags,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1,
        },
    };

    if (vkCreateImageView(logical_device, &view_create_info, nullptr, &texture->view)) {
        print::Error("Failed to create texture view");
        return false;
    }

    print::Debug("Created texture view");
    return true;
}
void gfx::DestroyGpuImageView(const VkDevice logical_device, GpuImage* texture) {
    vkDestroyImageView(logical_device, texture->view, nullptr);
}

bool gfx::CreateSampler(
    const VkDevice logical_device, const VkPhysicalDeviceProperties2* device_properties, VkSampler* sampler
) {
    VkSamplerCreateInfo create_info = {
        .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
        .magFilter = VK_FILTER_LINEAR,
        .minFilter = VK_FILTER_LINEAR,
        .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR,
        .addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .mipLodBias = 0.0f,
        .anisotropyEnable = true,
        .maxAnisotropy = device_properties->properties.limits.maxSamplerAnisotropy,
        .compareEnable = false,
        .compareOp = VK_COMPARE_OP_ALWAYS,
        .minLod = 0.0f,
        .maxLod = 0.0f,
        .borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK,
        .unnormalizedCoordinates = false,
    };

    if (vkCreateSampler(logical_device, &create_info, nullptr, sampler)) {
        print::Error("Failed creating sampler");
        return false;
    }

    print::Debug("Created sampler");
    return true;
}
void gfx::DestroySampler(const VkDevice logical_device, VkSampler* sampler) {
    vkDestroySampler(logical_device, *sampler, nullptr);
    print::Debug("Destroyed sampler");
}
