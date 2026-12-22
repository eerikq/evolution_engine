#include "sync.h"

#include <evo/core/print.h>
#include <evo/engine_config.h>

bool gfx::CreateFence(const VkDevice logical_device, VkFence* fence) {
    VkFenceCreateInfo fence_create_info {
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        .flags = VK_FENCE_CREATE_SIGNALED_BIT,
    };

    if (vkCreateFence(logical_device, &fence_create_info, nullptr, fence)) {
        print::Error("Failed creating fence");
        return false;
    }

    print::Debug("Created fence");
    return true;
}
void gfx::DestroyFence(const VkDevice logical_device, VkFence* fence) {
    vkDestroyFence(logical_device, *fence, nullptr);
    print::Debug("Destroyed fence");
}

bool gfx::CreateSemaphore(const VkDevice logical_device, VkSemaphore* semaphore) {
    VkSemaphoreCreateInfo semaphore_create_info {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    };

    if (vkCreateSemaphore(logical_device, &semaphore_create_info, nullptr, semaphore)) {
        print::Error("Failed creating semaphore");
        return false;
    }

    print::Debug("Created semaphore");
    return true;
}
void gfx::DestroySemaphore(const VkDevice logical_device, VkSemaphore* semaphore) {
    vkDestroySemaphore(logical_device, *semaphore, nullptr);
    print::Debug("Destroyed semaphore");
}
