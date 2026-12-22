#pragma once
#include <evo/core/types.h>
#include <volk.h>

namespace gfx {
    struct Pipeline;
    struct Device;

    // shared descriptor functions
    bool CreateDescriptorPool(const Device* device, Pipeline* pipeline);
    void DestroyDescriptorPool(const VkDevice logical_device, Pipeline* pipeline);

    void FreeDescriptorSets(
        const VkDevice logical_device, const VkDescriptorPool descriptor_pool, VkDescriptorSet* descriptors,
        const u32 descriptor_count = 1
    );
    void DestroyDescriptorSetLayout(const VkDevice logical_device, VkDescriptorSetLayout* descriptor_set_layout);

    // frame descriptor set
    bool CreateFrameDescriptorSetLayout(const VkDevice logical_device, Pipeline* pipeline);
    bool AllocateFrameDescriptorSet(const VkDevice logical_device, const Pipeline* pipeline, VkDescriptorSet* descriptor);
    void UpdateFrameDescriptorSet(const VkDevice logical_device, const VkBuffer uniform_buffer, VkDescriptorSet* descriptor);

    // material descriptor set
    bool CreateMaterialDescriptorSetLayout(const VkDevice logical_device, Pipeline* pipeline);
    bool AllocateMaterialDescriptorSet(const VkDevice logical_device, const Pipeline* pipeline, VkDescriptorSet* descriptor);
    void UpdateMaterialDescriptorSet(
        const VkDevice logical_device, const VkSampler sampler, const VkImageView image_view, VkDescriptorSet* descriptor
    );
} // namespace gfx
