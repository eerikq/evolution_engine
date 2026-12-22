#pragma once
#include <volk.h>

namespace gfx {
    struct Frame;
    struct Device;

    bool CreateCommandPool(const Device* device, Frame* frame);
    void DestroyCommandPool(const VkDevice logical_device, Frame* frame);

    bool AllocateCommandBuffer(const VkDevice logical_device, Frame* frame);
    void FreeCommandBuffer(const VkDevice logical_device, Frame* frame);

    struct ImageTransitionDesc {
        VkImageLayout old_layout;
        VkImageLayout new_layout;
        VkPipelineStageFlags2 src_stage_mask;
        VkPipelineStageFlags2 dst_stage_mask;
        VkAccessFlags2 src_access_mask;
        VkAccessFlags2 dst_access_mask;
        VkImageAspectFlags aspect_flags;
    };

    void CmdTransitionImageLayout(const VkCommandBuffer command_buffer, const VkImage image, const ImageTransitionDesc* desc);
} // namespace gfx
