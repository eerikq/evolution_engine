#include "swapchain.h"

#include <evo/core/print.h>
#include <evo/engine_config.h>
#include <evo/platform.h>
#include <vector>

inline constexpr static u32 ChooseMinImageCount(const VkSurfaceCapabilitiesKHR* capabilities) {
    u32 minImageCount = std::max<u32>(capabilities->minImageCount + 1, capabilities->minImageCount);

    if ((0 < capabilities->maxImageCount) && (capabilities->maxImageCount < minImageCount)) {
        minImageCount = capabilities->maxImageCount;
    }

    return minImageCount;
}
inline constexpr static VkExtent2D ChooseExtent(const VkSurfaceCapabilitiesKHR* capabilities, const ivec2 extent) {
    if (capabilities->currentExtent.width != u32_max) {
        return capabilities->currentExtent;
    }

    return {
        std::clamp((u32)extent.x, capabilities->minImageExtent.width, capabilities->maxImageExtent.width),
        std::clamp((u32)extent.y, capabilities->minImageExtent.height, capabilities->maxImageExtent.height)
    };
}
static VkSurfaceFormatKHR ChooseSurfaceFormat(
    const VkSurfaceFormatKHR* available_formats, const u32 available_formats_count, const VkFormat desired_format,
    const VkColorSpaceKHR desired_color_space
) {
    for (u32 i = 0; i < available_formats_count; i++) {
        if (available_formats[i].format == desired_format && available_formats[i].colorSpace == desired_color_space) {
            return available_formats[i];
        }
    }

    return available_formats[0];
}
static VkPresentModeKHR ChooseSwapPresentMode(
    const VkPresentModeKHR* available_present_modes, const u32 available_present_modes_count,
    const VkPresentModeKHR desired_present_mode
) {
    for (u32 i = 0; i < available_present_modes_count; i++) {
        if (available_present_modes[i] == desired_present_mode) {
            return desired_present_mode;
        }
    }

    // fallback to FIFO since its guranteed to be supported on anything that can run Vulkan
    return VK_PRESENT_MODE_FIFO_KHR;
}

bool gfx::CreateSwapchain(
    const VkDevice logical_device, const VkPhysicalDevice physical_device, const VkSurfaceKHR surface,
    const ivec2 new_resolution, const SwapchainDesc* desc, Swapchain* swapchain
) {
    // swapchain min image count & extent
    VkSurfaceCapabilitiesKHR surface_capabilities {};
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physical_device, surface, &surface_capabilities);

    u32 min_image_count = ChooseMinImageCount(&surface_capabilities);
    VkExtent2D extent = ChooseExtent(&surface_capabilities, new_resolution);

    // swapchain surface format
    u32 surface_formats_count = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device, surface, &surface_formats_count, nullptr);
    std::vector<VkSurfaceFormatKHR> surface_formats(surface_formats_count);
    vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device, surface, &surface_formats_count, surface_formats.data());

    VkSurfaceFormatKHR surface_format = ChooseSurfaceFormat(
        surface_formats.data(), surface_formats.size(), desc->desired_format, desc->desired_color_space
    );

    // swapchain present mode
    u32 present_modes_count = 0;
    vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, surface, &present_modes_count, nullptr);
    std::vector<VkPresentModeKHR> present_modes(present_modes_count);
    vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, surface, &present_modes_count, present_modes.data());

    VkPresentModeKHR present_mode = ChooseSwapPresentMode(
        present_modes.data(), present_modes.size(), desc->desired_present_mode
    );

    VkSwapchainCreateInfoKHR swapchain_create_info = {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .surface = surface,
        .minImageCount = min_image_count,
        .imageFormat = surface_format.format,
        .imageColorSpace = surface_format.colorSpace,
        .imageExtent = extent,
        .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
        .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .preTransform = surface_capabilities.currentTransform,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode = present_mode,
        .clipped = VK_TRUE
    };

    if (vkCreateSwapchainKHR(logical_device, &swapchain_create_info, nullptr, &swapchain->handle)) {
        print::Fatal("Failed creating swapchain");
        return false;
    }

    swapchain->extent = extent;
    swapchain->surface_format = surface_format;
    swapchain->present_mode = present_mode;
    swapchain->current_transform = surface_capabilities.currentTransform;

    print::Info("Created swapchain");
    return true;
}

/*
    gfx::DestroySwapchainImageViews(renderer->device.logical, &renderer->swapchain);
    gfx::DestroySwapchain(renderer->device.logical, &renderer->swapchain);

    gfx::RecreateSwapchain(renderer->device.logical, renderer->surface, new_resolution, &renderer->swapchain);
    gfx::GetSwapchainImages(renderer->device.logical, &renderer->swapchain);
    gfx::CreateSwapchainImageViews(renderer->device.logical, &renderer->swapchain);
*/

bool gfx::RecreateSwapchain(
    const VkDevice logical_device, const VkSurfaceKHR surface, const ivec2 new_resolution, Swapchain* swapchain
) {
    gfx::DestroySwapchain(logical_device, swapchain);

    swapchain->extent = {(u32)new_resolution.x, (u32)new_resolution.y};

    VkSwapchainCreateInfoKHR swapchain_create_info = {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .surface = surface,
        .minImageCount = swapchain->image_count,
        .imageFormat = swapchain->surface_format.format,
        .imageColorSpace = swapchain->surface_format.colorSpace,
        .imageExtent = swapchain->extent,
        .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
        .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .preTransform = swapchain->current_transform,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode = swapchain->present_mode,
        .clipped = VK_TRUE,
        .oldSwapchain = swapchain->handle,
    };

    if (vkCreateSwapchainKHR(logical_device, &swapchain_create_info, nullptr, &swapchain->handle)) {
        print::Fatal("Failed recreating swapchain");
        return false;
    }

    if (!gfx::GetSwapchainImages(logical_device, swapchain)) {
        return false;
    }
    if (!gfx::CreateSwapchainImageViews(logical_device, swapchain)) {
        return false;
    }

    print::Info("Recreated swapchain");
    return true;
}
void gfx::DestroySwapchain(const VkDevice logical_device, Swapchain* swapchain) {
    gfx::DestroySwapchainImageViews(logical_device, swapchain);

    // swapchain images are held within the swapchain object, meaning they dont need to be manually deleted
    vkDestroySwapchainKHR(logical_device, swapchain->handle, nullptr);
    swapchain->handle = nullptr;
}

bool gfx::GetSwapchainImages(const VkDevice logical_device, Swapchain* swapchain) {
    if (vkGetSwapchainImagesKHR(logical_device, swapchain->handle, &swapchain->image_count, nullptr)) {
        print::Fatal("Failed to query swapchain image count");
        return false;
    }

    if (swapchain->image_count > config::MAX_SWAPCHAIN_IMAGES) {
        print::Fatal(
            "Swapchain image count ({}) exceeds config::MAX_SWAPCHAIN_IMAGES ({})", swapchain->image_count,
            config::MAX_SWAPCHAIN_IMAGES
        );
        return false;
    }

    if (vkGetSwapchainImagesKHR(logical_device, swapchain->handle, &swapchain->image_count, swapchain->images)) {
        print::Fatal("Failed to retrieve images from the swapchain");
        return false;
    }

    print::Info("Retrieved {} images from the swapchain", swapchain->image_count);
    return true;
}
bool gfx::CreateSwapchainImageViews(const VkDevice logical_device, Swapchain* swapchain) {
    VkImageViewCreateInfo image_view_create_info {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = swapchain->surface_format.format,
        .components =
            {
                .r = VK_COMPONENT_SWIZZLE_IDENTITY,
                .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                .a = VK_COMPONENT_SWIZZLE_IDENTITY,
            },
        .subresourceRange = {
            .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1,
        },
    };

    for (u32 i = 0; i < swapchain->image_count; i++) {
        image_view_create_info.image = swapchain->images[i];
        if (vkCreateImageView(logical_device, &image_view_create_info, nullptr, &(swapchain->image_views[i]))) {
            print::Fatal("Failed to create image view {}/{}", i + 1, swapchain->image_count);
            return false;
        }
    }

    print::Debug("Created swapchain image views");
    return true;
}
void gfx::DestroySwapchainImageViews(const VkDevice logical_device, Swapchain* swapchain) {
    for (u32 i = 0; i < swapchain->image_count; i++) {
        vkDestroyImageView(logical_device, swapchain->image_views[i], nullptr);
        swapchain->image_views[i] = nullptr;
    }
}
