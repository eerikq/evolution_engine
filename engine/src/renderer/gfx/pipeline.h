#pragma once
#include <volk.h>

namespace gfx {
    struct Pipeline {
        VkPipeline handle;
        VkPipelineLayout layout;

        VkDescriptorPool descriptor_pool;
        VkDescriptorSetLayout global_descriptor_set_layout;
        VkDescriptorSetLayout material_descriptor_set_layout;
    };

    bool CreatePipelineLayout(const VkDevice logical_device, Pipeline* pipeline);
    void DestroyPipelineLayout(const VkDevice logical_device, Pipeline* pipeline);

    bool CreateGraphicsPipeline(
        const VkDevice logical_device, const VkFormat depth_format, const VkFormat surface_format, Pipeline* pipeline
    );
    void DestroyGraphicsPipeline(const VkDevice logical_device, Pipeline* pipeline);
} // namespace gfx
