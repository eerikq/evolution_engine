#pragma once
#include <evo/core/math.h>

struct SDL_Window;

namespace platform {
    struct WindowDesc {
        const char* app_name = "";
        const char* app_identifier = "";
        const char* app_version = "";
    };

    struct Window {
        SDL_Window* window = nullptr;
        ivec2 resolution = {0, 0};
        bool was_resized = false;
        bool should_close = false;
        // 6 bytes padding
    };

    bool Init(const WindowDesc* desc);
    void Quit();

    bool CreateWindow(Window* window, const WindowDesc* desc);
    void ResizeWindow(Window* window);
    void DestroyWindow(Window* window);
} // namespace platform
