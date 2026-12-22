#pragma once
#include <vector>
#include <volk.h>
//
#include <vk_mem_alloc.h>

namespace gfx {
    struct BufferDesc {
        VkDeviceSize size = 0;
        VkBufferUsageFlags buffer_flags = 0;
        VmaAllocationCreateFlags allocation_flags = 0;
    };

    struct Buffer {
        VkBuffer handle = nullptr;
        VmaAllocation allocation = nullptr;
        void* mapped_data = nullptr;
        VkDeviceSize size = 0;
    };

    struct GpuImageDesc {
        VkExtent3D extent = {};
        VkFormat format = {};
        VkImageUsageFlags usage = 0;
    };

    struct GpuImage {
        VkImage handle = nullptr;
        VkImageView view = nullptr;
        VmaAllocation allocation = nullptr;
    };

    struct Resources {
        VkSampler default_sampler = nullptr;

        std::vector<gfx::Buffer> mesh_vertex_buffer = {};
        std::vector<gfx::Buffer> mesh_index_buffer = {};
        std::vector<gfx::Buffer> staging_buffer_deletion_queue = {};

        std::vector<gfx::GpuImage> images = {};
        std::vector<VkDescriptorSet> material_descriptor_sets = {};
    };

    bool CreateSampler(const VkDevice logical_device, const VkPhysicalDeviceProperties2* device_properties, VkSampler* sampler);
    void DestroySampler(const VkDevice logical_device, VkSampler* sampler);

    bool CreateBuffer(const VmaAllocator allocator, const BufferDesc* desc, Buffer* buffer);
    void DestroyBuffer(const VmaAllocator allocator, Buffer* buffer);

    bool CreateGpuImage(const VmaAllocator allocator, const GpuImageDesc* desc, GpuImage* image);
    void DestroyGpuImage(const VkDevice logical_device, const VmaAllocator allocator, GpuImage* image);

    bool CreateGpuImageView(
        const VkDevice logical_device, const VkFormat image_format, const VkImageAspectFlags aspect_flags, GpuImage* image
    );
    void DestroyGpuImageView(const VkDevice logical_device, GpuImage* image);
} // namespace gfx
