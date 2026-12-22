#include "renderer/gfx/descriptor.h"

#include "renderer/gfx/device.h"
#include "renderer/gfx/pipeline.h"
#include "renderer/types/ubo.h"

#include <evo/core/print.h>
#include <evo/engine_config.h>

// shared descriptor functions
bool gfx::CreateDescriptorPool(const Device* device, Pipeline* pipeline) {
    // the pool contains the total amount of resources all descriptor sets are gonna be able to get
    VkDescriptorPoolSize pool_sizes[2] = {
        {
            .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
            .descriptorCount = config::FRAMES_IN_FLIGHT * config::MAX_CAMERAS,
            // one global descriptor set per frame. the sole instance of UBO gets memcpy'd into the descriptor set at the start
            // of each frame, and then can freely be updated in preparation for the next frame
        },
        {
            .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
            .descriptorCount = 3 + device->properties_maintenance_6.maxCombinedImageSamplerDescriptorCount,
        },
    };

    VkDescriptorPoolCreateInfo create_info = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = config::FRAMES_IN_FLIGHT * config::MAX_CAMERAS + 4,
        .poolSizeCount = 2,
        .pPoolSizes = pool_sizes,
    };

    if (vkCreateDescriptorPool(device->logical, &create_info, nullptr, &pipeline->descriptor_pool)) {
        print::Fatal("Failed to create descriptor pool");
        return false;
    }

    print::Info("Created descriptor pool");
    return true;
}
void gfx::DestroyDescriptorPool(const VkDevice logical_device, Pipeline* pipeline) {
    vkDestroyDescriptorPool(logical_device, pipeline->descriptor_pool, nullptr);
    print::Debug("Destroyed descriptor pool");
}

void gfx::FreeDescriptorSets(
    const VkDevice logical_device, const VkDescriptorPool descriptor_pool, VkDescriptorSet* descriptor_sets,
    const u32 descriptor_set_count
) {
    vkFreeDescriptorSets(logical_device, descriptor_pool, descriptor_set_count, descriptor_sets);
}
// changed from using a whole Pipeline ptr to a VkDescripotrSetLayout ptr so the call site can specity any set layout
// instead of handling this here, which is relevant since i now have multiple descriptor set layouts
void gfx::DestroyDescriptorSetLayout(const VkDevice logical_device, VkDescriptorSetLayout* descriptor_set_layout) {
    vkDestroyDescriptorSetLayout(logical_device, *descriptor_set_layout, nullptr);
    print::Debug("Destroyed descriptor set layout");
}

// frame descriptor set
bool gfx::CreateFrameDescriptorSetLayout(const VkDevice logical_device, Pipeline* pipeline) {
    VkDescriptorSetLayoutBinding ubo_layout_binding = {
        .binding = 0,
        .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        .pImmutableSamplers = nullptr,
    };

    VkDescriptorSetLayoutCreateInfo create_info = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .bindingCount = 1,
        .pBindings = &ubo_layout_binding,
    };

    if (vkCreateDescriptorSetLayout(logical_device, &create_info, nullptr, &pipeline->global_descriptor_set_layout)) {
        print::Error("Failed creating global descriptor set layout");
        return false;
    }

    print::Info("Created global descriptor set layout");
    return true;
}
bool gfx::AllocateFrameDescriptorSet(const VkDevice logical_device, const Pipeline* pipeline, VkDescriptorSet* descriptor) {
    VkDescriptorSetAllocateInfo alloc_info {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = pipeline->descriptor_pool,
        .descriptorSetCount = 1,
        .pSetLayouts = &pipeline->global_descriptor_set_layout,
    };

    if (vkAllocateDescriptorSets(logical_device, &alloc_info, descriptor)) {
        print::Fatal("Failed to allocate descriptor sets");
        return false;
    }

    print::Info("Allocated global descriptor sets");
    return true;
}
void gfx::UpdateFrameDescriptorSet(const VkDevice logical_device, const VkBuffer uniform_buffer, VkDescriptorSet* descriptor) {
    VkDescriptorBufferInfo buffer_info = {
        .buffer = uniform_buffer,
        .offset = 0,
        .range = sizeof(UniformBufferObject),
    };

    VkWriteDescriptorSet descriptor_write = {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = *descriptor,
        .dstBinding = 0,
        .dstArrayElement = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
        .pBufferInfo = &buffer_info,
    };

    vkUpdateDescriptorSets(logical_device, 1, &descriptor_write, 0, nullptr);
}

// material descriptor set
bool gfx::CreateMaterialDescriptorSetLayout(const VkDevice logical_device, Pipeline* pipeline) {
    VkDescriptorSetLayoutBinding sampler_layout_binding = {
        .binding = 0,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
        .pImmutableSamplers = nullptr,
    };

    VkDescriptorSetLayoutCreateInfo create_info = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .bindingCount = 1,
        .pBindings = &sampler_layout_binding,
    };

    if (vkCreateDescriptorSetLayout(logical_device, &create_info, nullptr, &pipeline->material_descriptor_set_layout)) {
        print::Fatal("Failed creating global descriptor set layout");
        return false;
    }

    print::Info("Created material descriptor set layout");
    return true;
}
bool gfx::AllocateMaterialDescriptorSet(const VkDevice logical_device, const Pipeline* pipeline, VkDescriptorSet* descriptor) {
    VkDescriptorSetAllocateInfo alloc_info {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = pipeline->descriptor_pool,
        .descriptorSetCount = 1,
        .pSetLayouts = &pipeline->material_descriptor_set_layout,
    };

    if (vkAllocateDescriptorSets(logical_device, &alloc_info, descriptor)) {
        print::Error("Failed to allocate material descriptor set");
        return false;
    }

    print::Info("Allocated material descriptor set");
    return true;
}
void gfx::UpdateMaterialDescriptorSet(
    const VkDevice logical_device, const VkSampler sampler, const VkImageView image_view, VkDescriptorSet* descriptor
) {
    VkDescriptorImageInfo image_info = {
        .sampler = sampler,
        .imageView = image_view,
        .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
    };

    VkWriteDescriptorSet descriptor_write = {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = *descriptor,
        .dstBinding = 0,
        .dstArrayElement = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = &image_info,
    };

    vkUpdateDescriptorSets(logical_device, 1, &descriptor_write, 0, nullptr);
}
