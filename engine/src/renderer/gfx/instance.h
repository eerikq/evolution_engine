#pragma once
#include <evo/core/types.h>
#include <volk.h>

namespace gfx {
    struct InstanceDesc {
        const char* app_name = "";
        const char* engine_name = "";
        u32 application_version = 0;
        u32 engine_version = 0;
        u32 vulkan_api_version = 0;

        u32 validation_layers_count = 0;
        const char* validation_layers = "";

        u32 extensions_count = 0;
        const char* const* extensions;
    };

    bool CreateInstance(const InstanceDesc* desc, VkInstance* instance);
    void DestroyInstance(VkInstance* instance);

    bool CreateDebugMessenger(const VkInstance instance, VkDebugUtilsMessengerEXT* debug_messenger);
    void DestroyDebugMessenger(const VkInstance instance, VkDebugUtilsMessengerEXT* debug_messenger);
} // namespace gfx
