#pragma once
#include <evo/core/math.h>
#include <evo/core/types.h>
#include <evo/engine_config.h>
#include <volk.h>

namespace gfx {
    struct SwapchainDesc {
        VkFormat desired_format = VK_FORMAT_UNDEFINED;
        VkColorSpaceKHR desired_color_space = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
        VkPresentModeKHR desired_present_mode = VK_PRESENT_MODE_IMMEDIATE_KHR;
    };

    struct Swapchain {
        VkImage images[config::MAX_SWAPCHAIN_IMAGES] = {};
        VkImageView image_views[config::MAX_SWAPCHAIN_IMAGES] = {nullptr};
        VkSemaphore render_finished_semaphores[config::MAX_SWAPCHAIN_IMAGES] = {nullptr};

        VkSwapchainKHR handle = nullptr;
        VkExtent2D extent = {0, 0};

        // surface_format contains VkFormat and VkColorSpaceKHR, which can be used together with present_mode to recreate
        // the swapchain without another desc. this makes recreating the swapchain cheaper due to not having to recalculate
        // everything from device capabilities, as well as having a valid old_swapchain handle which Vulkan can reuse.
        VkSurfaceFormatKHR surface_format = {};
        VkPresentModeKHR present_mode = VK_PRESENT_MODE_FIFO_KHR;
        VkSurfaceTransformFlagBitsKHR current_transform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;

        u32 image_count = 0;
    };

    bool CreateSwapchain(
        const VkDevice logical_device, const VkPhysicalDevice physical_device, const VkSurfaceKHR surface,
        const ivec2 new_resolution, const SwapchainDesc* desc, Swapchain* swapchain
    );
    void DestroySwapchain(const VkDevice logical_device, Swapchain* swapchain);

    bool RecreateSwapchain(
        const VkDevice logical_device, const VkSurfaceKHR surface, const ivec2 new_resolution, Swapchain* swapchain
    );

    bool GetSwapchainImages(const VkDevice logical_device, Swapchain* swapchain);
    bool CreateSwapchainImageViews(const VkDevice logical_device, Swapchain* swapchain);
    void DestroySwapchainImageViews(const VkDevice logical_device, Swapchain* swapchain);
} // namespace gfx
