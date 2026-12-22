#include "platform/window_sdl3_vulkan.h"

#include <SDL3/SDL_init.h>
#include <evo/core/print.h>
#include <evo/engine_config.h>
#include <evo/platform.h>

bool platform::Init(const WindowDesc* description) {
    SDL_SetAppMetadata(description->app_name, description->app_version, description->app_identifier);

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        print::Error("Failed to initialize SDL: {}", SDL_GetError());
        return false;
    }

    print::Debug("Initialized SDL");
    return true;
}

void platform::Quit() {
    SDL_Quit();
}

bool platform::CreateWindow(Window* window, const WindowDesc* description) {
    window->window = SDL_CreateWindow(
        description->app_name, config::DEFAULT_WIDTH, config::DEFAULT_HEIGHT, SDL_WINDOW_RESIZABLE | SDL_WINDOW_VULKAN
    );

    if (!window->window) {
        print::Error("Failed to create window: {}", SDL_GetError());
        return false;
    }

    SDL_GetWindowSizeInPixels(window->window, &window->resolution.y, &window->resolution.y);

    print::Debug("Created SDL window with dimensions {}x{}", window->resolution.y, window->resolution.y);
    return true;
}

void platform::ResizeWindow(Window* window) {
    SDL_GetWindowSizeInPixels(window->window, &window->resolution.y, &window->resolution.y);

    print::Debug("Resized Window. New dimensions: {}x{}", window->resolution.y, window->resolution.y);
}

void platform::DestroyWindow(Window* window) {
    SDL_DestroyWindow(window->window);
    print::Debug("Destroyed SDL window");
}

// ------------------ sdl3_vulkan ------------------

bool platform::CreateSurface(const Window* window, const VkInstance instance, VkSurfaceKHR* surface) {
    if (!SDL_Vulkan_CreateSurface(window->window, instance, nullptr, surface)) {
        print::Error("Failed to create a Vulkan surface: {}", SDL_GetError());
        return false;
    }

    print::Info("Created window surface");
    return true;
}

void platform::DestroySurface(Window* window, const VkInstance instance, VkSurfaceKHR* surface) {
    SDL_Vulkan_DestroySurface(instance, *surface, nullptr);
    *surface = nullptr;
    print::Debug("Destroyed window surface");
}

const char* const* platform::GetWindowInstanceExtensions(uint32_t* count) {
    return SDL_Vulkan_GetInstanceExtensions(count);
}
