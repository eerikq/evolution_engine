#include "vma.h"

#include <evo/core/print.h>

#define VMA_IMPLEMENTATION
#include <vk_mem_alloc.h>

bool gfx::CreateAllocator(
    const VkDevice logical_device, const VkPhysicalDevice physical_device, const VkInstance instance, VmaAllocator* allocator
) {
    VmaVulkanFunctions vulkan_functions = {
        .vkGetInstanceProcAddr = vkGetInstanceProcAddr,
        .vkGetDeviceProcAddr = vkGetDeviceProcAddr,
    };
    VmaAllocatorCreateInfo create_info = {
        .flags = VMA_ALLOCATOR_CREATE_EXT_MEMORY_BUDGET_BIT,
        .physicalDevice = physical_device,
        .device = logical_device,
        .pVulkanFunctions = &vulkan_functions,
        .instance = instance,
        .vulkanApiVersion = VK_API_VERSION_1_4,
    };

    if (vmaCreateAllocator(&create_info, allocator)) {
        print::Fatal("Failed to create Vulkan Memory Allocator");
        return false;
    }

    print::Info("Created Vulkan Memory Allocator");
    return true;
}

void gfx::DestroyAllocator(VmaAllocator* allocator) {
    vmaDestroyAllocator(*allocator);
    print::Debug("Destroyed Vulkan Memory Allocator");
}
