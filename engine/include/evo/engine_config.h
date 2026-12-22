#pragma once
#include <evo/core/types.h>

namespace config {
    // platform
    inline constexpr u32 DEFAULT_WIDTH = 1920;
    inline constexpr u32 DEFAULT_HEIGHT = 1080;

    // renderer
#ifdef EVO_DEBUG
    inline constexpr bool VALIDATION_LAYERS_ENABLED = true;
#else
    inline constexpr bool VALIDATION_LAYERS_ENABLED = false;
#endif
    inline constexpr u8 MAX_SWAPCHAIN_IMAGES = 8;
    inline constexpr u8 FRAMES_IN_FLIGHT = 2;

    // scene
    inline constexpr u32 MAX_ENTITIES = 256;
    inline constexpr u32 MAX_CAMERAS = 4;
} // namespace config
