#pragma once
#include <volk.h>

namespace gfx {
    bool CreateFence(const VkDevice logical_device, VkFence* fence);
    void DestroyFence(const VkDevice logical_device, VkFence* fence);

    bool CreateSemaphore(const VkDevice logical_device, VkSemaphore* semaphore);
    void DestroySemaphore(const VkDevice logical_device, VkSemaphore* semaphore);
} // namespace gfx
