#include "renderer/gfx/command.h"

#include "renderer/gfx/device.h"
#include "renderer/gfx/draw.h"

#include <evo/core/print.h>
#include <evo/engine_config.h>

bool gfx::CreateCommandPool(const Device* device, Frame* frame) {
    VkCommandPoolCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT,
        .queueFamilyIndex = device->queue_family_index,
    };

    if (vkCreateCommandPool(device->logical, &create_info, nullptr, &frame->command_pool)) {
        print::Fatal("Failed to create command pool");
        return false;
    }

    print::Info("Created command pool");
    return true;
}

void gfx::DestroyCommandPool(const VkDevice logical_device, Frame* frame) {
    vkDestroyCommandPool(logical_device, frame->command_pool, nullptr);
    frame->command_pool = nullptr;

    print::Debug("Destroyed command pool");
}

bool gfx::AllocateCommandBuffer(const VkDevice logical_device, Frame* frame) {
    VkCommandBufferAllocateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = (frame->command_pool),
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };

    if (vkAllocateCommandBuffers(logical_device, &create_info, &frame->command_buffer)) {
        print::Fatal("Failed to allocate command buffer");
        return false;
    }

    print::Info("Allocated command buffer");
    return true;
}

void gfx::FreeCommandBuffer(const VkDevice logical_device, Frame* frame) {
    for (int i = 0; i < config::FRAMES_IN_FLIGHT; i++) {
        vkFreeCommandBuffers(logical_device, frame->command_pool, 1, &frame->command_buffer);
        frame->command_buffer = nullptr;
    }

    print::Debug("Freed command buffers");
}

void gfx::CmdTransitionImageLayout(const VkCommandBuffer command_buffer, const VkImage image, const ImageTransitionDesc* desc) {
    VkImageMemoryBarrier2 barrier = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
        .srcStageMask = desc->src_stage_mask,
        .srcAccessMask = desc->src_access_mask,
        .dstStageMask = desc->dst_stage_mask,
        .dstAccessMask = desc->dst_access_mask,
        .oldLayout = desc->old_layout,
        .newLayout = desc->new_layout,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = image,
        .subresourceRange = {
            .aspectMask = desc->aspect_flags,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1,
        }
    };
    VkDependencyInfo dependency_info = {
        .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
        .dependencyFlags = {},
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers = &barrier,
    };

    vkCmdPipelineBarrier2(command_buffer, &dependency_info);
}
