#include "renderer/gfx/instance.h"

#include <cstring>
#include <evo/core/print.h>
#include <evo/engine_config.h>
#include <vector>

static bool ValidateInstanceLayers(const u32 layers_count, const char* const* layers_names) {
    u32 layer_property_count = 0;
    vkEnumerateInstanceLayerProperties(&layer_property_count, nullptr);

    std::vector<VkLayerProperties> layer_properties(layer_property_count);
    vkEnumerateInstanceLayerProperties(&layer_property_count, layer_properties.data());

    for (u32 i = 0; i < layers_count; i++) {
        bool found_layer = false;

        for (u32 j = 0; j < layer_property_count; j++) {
            found_layer = strcmp(layers_names[i], layer_properties[j].layerName) == 0;
            if (found_layer) break;
        }

        if (!found_layer) {
            print::Fatal("Required layer not supported: {}", layers_names[i]);
            return false;
        }
    }

    return true;
}

static bool ValidateInstanceExtensions(const u32 extensions_count, const char* const* extensions_names) {
    u32 extension_property_count = 0;
    vkEnumerateInstanceExtensionProperties(nullptr, &extension_property_count, nullptr);

    std::vector<VkExtensionProperties> extension_properties(extension_property_count);
    vkEnumerateInstanceExtensionProperties(nullptr, &extension_property_count, extension_properties.data());

    for (u32 i = 0; i < extensions_count; i++) {
        bool found_extension = false;

        for (u32 j = 0; j < extension_property_count; j++) {
            found_extension = strcmp(extensions_names[i], extension_properties[j].extensionName) == 0;
            if (found_extension) break;
        }

        if (!found_extension) {
            print::Fatal("Required extension not supported: {}", extensions_names[i]);
            return false;
        }
    }

    return true;
}

bool gfx::CreateInstance(const InstanceDesc* desc, VkInstance* instance) {
    VkApplicationInfo app_info {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName = desc->app_name,
        .applicationVersion = desc->application_version,
        .pEngineName = desc->engine_name,
        .engineVersion = desc->engine_version,
        .apiVersion = desc->vulkan_api_version,
    };

    // instance (validation) layers
    u32 validation_layers_count = config::VALIDATION_LAYERS_ENABLED ? desc->validation_layers_count : 0;
    const char* const* validation_layers_names = config::VALIDATION_LAYERS_ENABLED ? &desc->validation_layers : nullptr;

    if (!ValidateInstanceLayers(validation_layers_count, validation_layers_names)) return false;

    std::vector extensions(desc->extensions, desc->extensions + desc->extensions_count);
    if (config::VALIDATION_LAYERS_ENABLED) extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    // append "VK_EXT_DEBUG_UTILS_EXTENSION_NAME" to the end of extensions to enable validation
    // layers

    if (!ValidateInstanceExtensions((u32)extensions.size(), extensions.data())) return false;

    VkInstanceCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &app_info,
        .enabledLayerCount = validation_layers_count,
        .ppEnabledLayerNames = validation_layers_names,
        .enabledExtensionCount = (u32)extensions.size(),
        .ppEnabledExtensionNames = extensions.data(),
    };

    if (vkCreateInstance(&create_info, nullptr, instance)) {
        print::Fatal("Failed to create Vulkan instance");
        return false;
    }

    print::Info("Created Vulkan instance. Validation layers {}", config::VALIDATION_LAYERS_ENABLED ? "Enabled" : "Disabled");
    return true;
}

void gfx::DestroyInstance(VkInstance* instance) {
    vkDestroyInstance(*instance, nullptr);
    print::Debug("Destroyed Vulkan instance");
}

static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
    VkDebugUtilsMessageSeverityFlagBitsEXT severity, VkDebugUtilsMessageTypeFlagsEXT type,
    const VkDebugUtilsMessengerCallbackDataEXT* p_callback_data, void* p_user_data
) {
    print::Warn("{}", p_callback_data->pMessage);
    return VK_FALSE;
}

bool gfx::CreateDebugMessenger(const VkInstance instance, VkDebugUtilsMessengerEXT* debug_messenger) {
    VkDebugUtilsMessageSeverityFlagsEXT severity_flags = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                                                         VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    VkDebugUtilsMessageTypeFlagsEXT message_type_flags = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                                                         VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT |
                                                         VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT;
    VkDebugUtilsMessengerCreateInfoEXT create_info {
        .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
        .messageSeverity = severity_flags,
        .messageType = message_type_flags,
        .pfnUserCallback = &debugCallback,
    };

    if (vkCreateDebugUtilsMessengerEXT(instance, &create_info, nullptr, debug_messenger)) {
        print::Error("Failed to create Vulkan debug messenger");
        return false;
    }

    print::Debug("Created Vulkan debug messenger");
    return true;
}

void gfx::DestroyDebugMessenger(const VkInstance instance, VkDebugUtilsMessengerEXT* debug_messenger) {
    vkDestroyDebugUtilsMessengerEXT(instance, *debug_messenger, nullptr);
    print::Debug("Destroyed Vulkan debug messenger");
}
