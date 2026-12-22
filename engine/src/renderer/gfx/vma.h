#pragma once
#include <volk.h>
//
#include <vk_mem_alloc.h>

namespace gfx {
    bool CreateAllocator(
        const VkDevice logical_device, const VkPhysicalDevice physical_device, const VkInstance instance,
        VmaAllocator* allocator
    );
    void DestroyAllocator(VmaAllocator* allocator);
} // namespace gfx
