#pragma once
#include <evo/core/types.h>
#include <volk.h>

namespace gfx {
    struct DeviceDesc {
        u32 device_extensions_count = 0;
        const char* device_extensions = "";

        u32 desired_depth_formats_count = 3;
        VkFormat desired_depth_formats[3] = {
            VK_FORMAT_D32_SFLOAT,
            VK_FORMAT_D32_SFLOAT_S8_UINT,
            VK_FORMAT_D24_UNORM_S8_UINT,
        };
        VkImageTiling desired_depth_tiling = VK_IMAGE_TILING_OPTIMAL;
        VkFormatFeatureFlags desired_depth_features = 0;
    };

    struct Device {
        VkPhysicalDevice physical = nullptr;
        VkDevice logical = nullptr;
        VkQueue graphics_queue = nullptr;
        u32 queue_family_index = 0;

        VkFormat depth_format = VK_FORMAT_UNDEFINED;

        VkPhysicalDeviceExtendedDynamicStateFeaturesEXT features_dynamic = {
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT,
        };
        VkPhysicalDeviceVulkan13Features features_vulkan_13 = {
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
            .pNext = &features_dynamic,
        };
        VkPhysicalDeviceVulkan11Features features_vulkan_11 = {
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES,
            .pNext = &features_vulkan_13,
        };
        VkPhysicalDeviceFeatures2 device_features = {
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
            .pNext = &features_vulkan_11,
        };

        VkPhysicalDeviceMaintenance6Properties properties_maintenance_6 = {
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_6_PROPERTIES,
        };
        VkPhysicalDeviceProperties2 device_properties = {
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2,
            .pNext = &properties_maintenance_6,
        };
    };

    bool PickPhysicalDevice(Device* device, const DeviceDesc* desc, const VkInstance instance);
    bool CreateLogicalDevice(Device* device, const DeviceDesc* desc, const VkSurfaceKHR surface);
    void DestroyLogicalDevice(Device* device);

    void GetLogicalQueue(Device* device, const u32* queue_index);
} // namespace gfx
