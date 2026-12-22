#include "evo/components.h"
#include "evo/core/print.h"
#include "evo/ecs.h"
#include "evo/renderer.h"
#include "renderer/renderer_internal.h"

#include <cstdio>
#include <cstring>
#include <evo/engine.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <imgui_impl_vulkan.h>
#include <volk.h>

// bold and italic fonts dont work yet, need to find a nimbus sans bold and italic in .ttf format (converting looks ugly)
static ImFont* regular_font;
static ImFont* bold_font;
static ImFont* italic_font;
static ImFont* bold_italic_font;

bool is_environment_open = true;
bool is_hierarchy_open = true;
bool is_inspector_open = true;
bool is_viewport_open = true;

static VkDescriptorSet scene_texture_descriptor = nullptr;

bool renderer::imgui::CreateContext(const platform::Window* window, const Renderer* renderer) {
    ImGui::CreateContext();
    if (!ImGui_ImplSDL3_InitForVulkan(window->window)) {
        print::Error("Failed initializing ImGui");
        return false;
    }

    VkDescriptorPoolSize pool_sizes[11] = {
        {VK_DESCRIPTOR_TYPE_SAMPLER, 512},
        {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 512},
        {VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 512},
        {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 512},
        {VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 512},
        {VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, 512},
        {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 512},
        {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 512},
        {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 512},
        {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC, 512},
        {VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, 512}
    };

    VkDescriptorPoolCreateInfo pool_info = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT,
        .maxSets = 512,
        .poolSizeCount = 11,
        .pPoolSizes = pool_sizes,
    };

    VkDescriptorPool imgui_pool;
    if (vkCreateDescriptorPool(renderer->device.logical, &pool_info, nullptr, &imgui_pool)) return false;

    ImGui_ImplVulkan_InitInfo init_info = {
        .Instance = renderer->instance,
        .PhysicalDevice = renderer->device.physical,
        .Device = renderer->device.logical,
        .Queue = renderer->device.graphics_queue,
        .DescriptorPool = imgui_pool,
        .MinImageCount = 3,
        .ImageCount = 3,
        .PipelineInfoMain =
            {
                .MSAASamples = VK_SAMPLE_COUNT_1_BIT,
                .PipelineRenderingCreateInfo =
                    {
                        .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
                        .colorAttachmentCount = 1,
                        .pColorAttachmentFormats = &renderer->swapchain.surface_format.format,
                        .depthAttachmentFormat = renderer->device.depth_format,
                    },
            },
        .UseDynamicRendering = true,
    };

    ImGui_ImplVulkan_Init(&init_info);

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigDpiScaleFonts = true;
    io.ConfigDpiScaleViewports = true;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGuiStyle& style = ImGui::GetStyle();

    // sizes
    {
        // main
        style.WindowPadding = {8.0f, 8.0f};
        style.FramePadding = {8.0f, 6.0f};
        style.ItemSpacing = {8.0f, 4.0f};
        style.ItemInnerSpacing = {4.0f, 4.0f};
        style.TouchExtraPadding = {0.0f, 0.0f};
        style.IndentSpacing = 30.0f;
        style.GrabMinSize = 8.0f;

        // borders
        style.WindowBorderSize = 0.0f;
        style.ChildBorderSize = 0.0f;
        style.PopupBorderSize = 0.0f;
        style.FrameBorderSize = 0.0f;

        // rounding
        style.WindowRounding = 2.0f;
        style.ChildRounding = 2.0f;
        style.FrameRounding = 2.0f;
        style.PopupRounding = 2.0f;
        style.GrabRounding = 2.0f;

        // scrollbar
        style.ScrollbarSize = 16.0f;
        style.ScrollbarRounding = 2.0f;
        style.ScrollbarPadding = 4.0f;

        // tabs
        style.TabBorderSize = 0.0f;
        style.TabBarBorderSize = 2.0f;
        style.TabBarOverlineSize = 2.0f;
        style.TabMinWidthBase = 32.0f;   // ← these are really weird and wont matter in most cases im pretty sure
        style.TabMinWidthShrink = 32.0f; // ←
        style.TabCloseButtonMinWidthSelected = -1.0f;
        style.TabCloseButtonMinWidthUnselected = -1.0f;
        style.TabRounding = 2.0f;

        // tables
        style.CellPadding = {2.0f, 2.0f};
        style.TableAngledHeadersAngle = 0.0f;
        style.TableAngledHeadersTextAlign = {0.5f, 0.0f};

        // trees
        style.TreeLinesFlags = ImGuiTreeNodeFlags_DrawLinesToNodes;
        style.TreeLinesSize = 2.0f;
        style.TreeLinesRounding = 2.0f;

        // windows
        style.WindowTitleAlign = {0.5f, 0.5f};
        style.WindowBorderHoverPadding = 4.0f;
        style.WindowMenuButtonPosition = ImGuiDir_None;

        // widgets
        style.ColorMarkerSize = 8.0f;
        style.ColorButtonPosition = ImGuiDir_Right;
        style.ButtonTextAlign = {0.5f, 0.5f};
        style.SelectableTextAlign = {0.0f, 0.5f};
        style.SeparatorSize = 2.0f;
        style.SeparatorTextBorderSize = 2.0f;
        style.SeparatorTextAlign = {0.0f, 0.5f};
        style.SeparatorTextPadding = {32, 8};
        style.LogSliderDeadzone = 4.0f;
        style.ImageRounding = 0.0f;
        style.ImageBorderSize = 0.0f;

        // docking
        style.DockingNodeHasCloseButton = false;
        style.DockingSeparatorSize = 2;

        // tooltips
        style.HoverFlagsForTooltipMouse |= ImGuiHoveredFlags_DelayShort;
        style.HoverFlagsForTooltipNav |= ImGuiHoveredFlags_DelayShort;

        // misc
        style.DisplayWindowPadding = {0, 0};
        style.DisplaySafeAreaPadding = {0, 0};
    }

    // colors
    {
        // clang-format off
        ImVec4* colors = ImGui::GetStyle().Colors;
        colors[ImGuiCol_Text]                   = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
        colors[ImGuiCol_TextDisabled]           = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
        colors[ImGuiCol_WindowBg]               = ImVec4(0.01f, 0.01f, 0.01f, 1.00f);
        colors[ImGuiCol_ChildBg]                = ImVec4(0.01f, 0.01f, 0.01f, 1.00f);
        colors[ImGuiCol_PopupBg]                = ImVec4(0.01f, 0.01f, 0.01f, 0.75f);
        colors[ImGuiCol_Border]                 = ImVec4(0.13f, 0.13f, 0.13f, 1.00f);
        colors[ImGuiCol_FrameBg]                = ImVec4(0.24f, 0.16f, 0.48f, 0.54f);
        colors[ImGuiCol_FrameBgHovered]         = ImVec4(0.43f, 0.26f, 0.98f, 0.40f);
        colors[ImGuiCol_FrameBgActive]          = ImVec4(0.43f, 0.26f, 0.98f, 0.67f);
        colors[ImGuiCol_TitleBg]                = ImVec4(0.01f, 0.01f, 0.01f, 1.00f);
        colors[ImGuiCol_TitleBgActive]          = ImVec4(0.01f, 0.01f, 0.01f, 1.00f);
        colors[ImGuiCol_MenuBarBg]              = ImVec4(0.02f, 0.02f, 0.02f, 1.00f);
        colors[ImGuiCol_ScrollbarBg]            = ImVec4(0.01f, 0.01f, 0.01f, 1.00f);
        colors[ImGuiCol_ScrollbarGrab]          = ImVec4(0.39f, 0.24f, 0.88f, 1.00f);
        colors[ImGuiCol_CheckMark]              = ImVec4(0.43f, 0.26f, 0.98f, 1.00f);
        colors[ImGuiCol_SliderGrab]             = ImVec4(0.39f, 0.24f, 0.88f, 1.00f);
        colors[ImGuiCol_SliderGrabActive]       = ImVec4(0.43f, 0.26f, 0.98f, 1.00f);
        colors[ImGuiCol_Button]                 = ImVec4(0.43f, 0.26f, 0.98f, 0.40f);
        colors[ImGuiCol_ButtonHovered]          = ImVec4(0.43f, 0.26f, 0.98f, 1.00f);
        colors[ImGuiCol_ButtonActive]           = ImVec4(0.25f, 0.06f, 0.98f, 1.00f);
        colors[ImGuiCol_Header]                 = ImVec4(0.43f, 0.26f, 0.98f, 0.31f);
        colors[ImGuiCol_HeaderHovered]          = ImVec4(0.43f, 0.26f, 0.98f, 0.80f);
        colors[ImGuiCol_HeaderActive]           = ImVec4(0.43f, 0.26f, 0.98f, 1.00f);
        colors[ImGuiCol_Separator]              = ImVec4(0.03f, 0.03f, 0.03f, 1.00f);
        colors[ImGuiCol_SeparatorHovered]       = ImVec4(0.25f, 0.10f, 0.75f, 0.78f);
        colors[ImGuiCol_SeparatorActive]        = ImVec4(0.25f, 0.10f, 0.75f, 1.00f);
        colors[ImGuiCol_ResizeGrip]             = ImVec4(0.43f, 0.26f, 0.98f, 0.20f);
        colors[ImGuiCol_ResizeGripHovered]      = ImVec4(0.43f, 0.26f, 0.98f, 0.67f);
        colors[ImGuiCol_ResizeGripActive]       = ImVec4(0.43f, 0.26f, 0.98f, 0.95f);
        colors[ImGuiCol_TabHovered]             = ImVec4(0.43f, 0.26f, 0.98f, 0.80f);
        colors[ImGuiCol_Tab]                    = ImVec4(0.27f, 0.18f, 0.58f, 0.86f);
        colors[ImGuiCol_TabSelected]            = ImVec4(0.31f, 0.20f, 0.68f, 1.00f);
        colors[ImGuiCol_TabSelectedOverline]    = ImVec4(0.43f, 0.26f, 0.98f, 1.00f);
        colors[ImGuiCol_TabDimmed]              = ImVec4(0.09f, 0.07f, 0.15f, 0.97f);
        colors[ImGuiCol_TabDimmedSelected]      = ImVec4(0.20f, 0.14f, 0.42f, 1.00f);
        colors[ImGuiCol_DockingPreview]         = ImVec4(0.43f, 0.26f, 0.98f, 0.70f);
        colors[ImGuiCol_TextLink]               = ImVec4(0.43f, 0.26f, 0.98f, 1.00f);
        // clang-format on
    }

    // fonts
    {
        regular_font = io.Fonts->AddFontFromFileTTF("assets/nimbus_sans.ttf", 14.0f);
        bold_font = io.Fonts->AddFontFromFileTTF("assets/nimbus_sans_bold.ttf", 14.0f);
        italic_font = io.Fonts->AddFontFromFileTTF("assets/nimbus_sans_italic.ttf", 14.0f);
        bold_italic_font = io.Fonts->AddFontFromFileTTF("assets/nimbus_sans_bold_italic.ttf", 14.0f);

        style.FontSizeBase = 13.0f;
        style.FontScaleMain = 1.125f;
        style.FontScaleDpi = 1.0f;
    }

    // rendering
    {
        style.AntiAliasedFill = true;
        style.AntiAliasedLines = true;
        style.AntiAliasedLinesUseTex = true;

        style.CurveTessellationTol = 1.25f;
        style.CircleTessellationMaxError = 0.3f;
        style.Alpha = 1.0f;
        style.DisabledAlpha = 0.25f;
    }

    scene_texture_descriptor = ImGui_ImplVulkan_AddTexture(
        renderer->resources.default_sampler, renderer->frames[renderer->current_frame_index].render_target.image.view,
        VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
    );

    return true;
}
void renderer::imgui::DestroyContext() {
    ImGui::DestroyContext();
    ImGui_ImplVulkan_Shutdown();
    ImGui_ImplSDL3_Shutdown();
}

void renderer::imgui::Process(const core::Time* time, ecs::Registry* registry, renderer::Renderer* renderer) {
    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

    ImGuiStyle& style = ImGui::GetStyle();
    ImGuiIO& io = ImGui::GetIO();

    // ImGui::ShowDemoWindow();

    // menu bar
    if (ImGui::BeginMainMenuBar()) {
        ImGui::PushFont(bold_font);
        ImGui::Text("Evolution Engine");
        ImGui::PopFont();
        ImGui::Text(" //");

        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Create")) {
            }
            if (ImGui::MenuItem("Open", "Ctrl+O")) {
            }
            if (ImGui::MenuItem("Save", "Ctrl+S")) {
            }
            if (ImGui::MenuItem("Save as..")) {
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Edit")) {
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Window")) {
            if (ImGui::MenuItem("Environment", 0, is_environment_open)) {
                is_environment_open = !is_environment_open;
            }
            if (ImGui::MenuItem("Hierarchy", 0, is_hierarchy_open)) {
                is_hierarchy_open = !is_hierarchy_open;
            }
            if (ImGui::MenuItem("Inspector", 0, is_inspector_open)) {
                is_inspector_open = !is_inspector_open;
            }
            if (ImGui::MenuItem("Viewport", 0, is_viewport_open)) {
                is_viewport_open = !is_viewport_open;
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Tools")) {
            ImGui::EndMenu();
        }
        ImGui::TextLinkOpenURL("Help", "https://youtube.com/shorts/VhINF8qj3wc?si=y4Di2EN4Iu64oz1J");

        char buffer[32] = {};
        sprintf(buffer, "%.0f FPS (%.5f ms)", time->fps_smooth, 1.0f / time->fps_smooth);
        f32 text_width = ImGui::CalcTextSize(buffer).x;
        f32 window_width = ImGui::GetWindowSize().x;

        ImGui::SetCursorPosX(window_width - text_width - style.FramePadding.x); // 8 px padding
        ImGui::Text("%.0f FPS (%.5f ms)", time->fps_smooth, 1.0f / time->fps_smooth);

        ImGui::EndMainMenuBar();
    }

    // scene
    if (is_environment_open) {
        ImGui::Begin("Environment", &is_environment_open);
        ImGui::Text("Edit my scene right here :)");
        ImGui::Text("Things like sky, atmosphere, sun, clouds, weather, etc");
        ImGui::End();
    }

    // viewport
    if (is_viewport_open) {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
        ImGui::Begin("Viewport", &is_viewport_open);

        ivec2 content_size = {
            (i32)ImGui::GetContentRegionAvail().x,
            (i32)ImGui::GetContentRegionAvail().y,
        };
        ivec2 renderer_content_size = {
            renderer::GetContentResolution(renderer).x,
            renderer::GetContentResolution(renderer).y,
        };

        if (content_size != renderer_content_size) {
            renderer::ResizeContent(content_size, renderer);
        }

        ImGui::Image((ImTextureID)scene_texture_descriptor, ImGui::GetContentRegionAvail());

        ImGui::End();
        ImGui::PopStyleVar(1);
    }

    // scene hierarchy
    static int selected_entity_index = -1;
    ecs::Entity* entity;

    if (is_hierarchy_open) {
        ImGui::Begin("Hierarchy", &is_hierarchy_open);
        if (ImGui::Button("Create Entity", ImVec2(128, 32))) {
            ecs::CreateEntity(registry, &entity);
        }
        ImGui::SameLine();
        if (ImGui::Button("Destroy Entity", ImVec2(128, 32))) {
            ecs::DestroyEntity(registry, &registry->entity[selected_entity_index]);
            selected_entity_index = -1;
        }

        ImGui::Separator();

        char buffer[64];
        for (usize i = 0; i < registry->entity_count; i++) {
            // set buffer to entity name (or its generic ID)
            if (ecs::HasComponent(ecs::ComponentFlags::Name, &registry->entity[i])) {
                strcpy(buffer, registry->name[i].value);
            } else {
                snprintf(buffer, sizeof(buffer), "Entity %zu", i);
            }

            if (ImGui::Selectable(buffer, selected_entity_index == i)) {
                selected_entity_index = i;
            }
        }
        ImGui::End();
    }

    // entity parameters
    struct FlagItem {
        const char* name;
        ecs::ComponentFlags flag;
    };
    static const FlagItem items[7] = {
        {"Name", ecs::ComponentFlags::Name},
        {"Position", ecs::ComponentFlags::Position},
        {"Rotation", ecs::ComponentFlags::Rotation},
        {"Scale", ecs::ComponentFlags::Scale},
        {"Mesh Renderer", ecs::ComponentFlags::Mesh},
        {"Camera", ecs::ComponentFlags::Camera},
        {"Camera Controller", ecs::ComponentFlags::CameraController},
    };

    if (is_inspector_open) {
        ImGui::Begin("Inspector", &is_inspector_open);

        if (selected_entity_index >= 0) {
            ecs::Entity* selected_entity = &registry->entity[selected_entity_index];
            ImGui::SeparatorText("Entity Data");

            ImGui::Text("ID: %u", selected_entity->id);
            //////////////////////////////////////////
            std::string preview;
            for (usize i = 0; i < 7; i++) {
                if (ecs::HasComponent(items[i].flag, selected_entity)) {
                    if (!preview.empty()) preview += ", ";
                    preview += items[i].name;
                }
            }
            if (preview.empty()) preview = "None";
            //////////////////////////////////////////
            if (ImGui::BeginCombo("Components", preview.c_str())) {
                for (usize i = 0; i < 7; i++) {
                    bool has_component = ecs::HasComponent(items[i].flag, selected_entity);
                    bool is_selected = (has_component & items[i].flag) != 0;
                    ImGuiSelectableFlags flags = ImGuiSelectableFlags_DontClosePopups;

                    if (ImGui::Selectable(items[i].name, is_selected, flags)) {
                        if (!has_component) {
                            ecs::AddComponent(items[i].flag, selected_entity);
                        } else {
                            ecs::RemoveComponent(items[i].flag, selected_entity);
                        }
                    }
                }
                ImGui::EndCombo();
            }

            if (ecs::HasComponent(ecs::ComponentFlags::Name, selected_entity)) {
                ImGui::SeparatorText("Name Component");

                ImGui::InputText("Entity Name", registry->name[selected_entity->id].value, ecs::NameComponent::MAX_LENGTH);
            }

            if (ecs::HasComponent(ecs::ComponentFlags::Position, selected_entity) ||
                ecs::HasComponent(ecs::ComponentFlags::Rotation, selected_entity) ||
                ecs::HasComponent(ecs::ComponentFlags::Scale, selected_entity)) {
                ImGui::SeparatorText("Transform Components");
            }
            if (ecs::HasComponent(ecs::ComponentFlags::Position, selected_entity)) {
                ImGui::DragFloat3("Position", &registry->position[selected_entity_index].position.x, 0.05f);
            }
            if (ecs::HasComponent(ecs::ComponentFlags::Rotation, selected_entity)) {
                ImGui::DragFloat3("Rotation", &registry->rotation[selected_entity_index].rotation.x, 0.05f);
            }
            if (ecs::HasComponent(ecs::ComponentFlags::Scale, selected_entity)) {
                ImGui::DragFloat3("Scale", &registry->scale[selected_entity_index].scale.x, 0.05f);
            }

            if (ecs::HasComponent(ecs::ComponentFlags::Mesh, selected_entity)) {
                ImGui::SeparatorText("Mesh Component");

                int mesh_handle = registry->mesh_renderer[selected_entity_index].mesh_handle;
                int image_handle = registry->mesh_renderer[selected_entity_index].image_handle;
                ImGui::InputInt("Mesh Handle", &mesh_handle);
                ImGui::InputInt("Image Handle", &image_handle);
                registry->mesh_renderer[selected_entity_index].mesh_handle = mesh_handle;
                registry->mesh_renderer[selected_entity_index].image_handle = image_handle;
            }

            if (ecs::HasComponent(ecs::ComponentFlags::Camera, selected_entity)) {
                ImGui::SeparatorText("Camera Component");

                ImGui::ColorEdit3("Clear Color", &registry->camera[selected_entity_index].clear_color.x);

                ImGui::SliderFloat2("Viewport Offset", &registry->camera[selected_entity_index].viewport_offset.x, 0.0f, 1.0f);
                ImGui::SliderFloat2("Viewport Extent", &registry->camera[selected_entity_index].viewport_extent.x, 0.0f, 1.0f);

                ImGui::DragFloat("Near Plane", &registry->camera[selected_entity_index].near_plane);
                ImGui::DragFloat("Far Plane", &registry->camera[selected_entity_index].far_plane);

                ImGui::Checkbox("Is Orthographic", &registry->camera[selected_entity_index].is_orthographic);
                if (registry->camera[selected_entity_index].is_orthographic) {
                    ImGui::SliderFloat(
                        "Orthographic Size", &registry->camera[selected_entity_index].orthographic_size, 0.0f, 8.0f
                    );
                } else {
                    ImGui::SliderFloat("FOV", &registry->camera[selected_entity_index].fov, 0.0f, 120.0f);
                }
            }
            if (ecs::HasComponent(ecs::ComponentFlags::CameraController, selected_entity)) {
                ImGui::SeparatorText("Camera Controller Component");

                ImGui::SliderFloat(
                    "Sensitivity", &registry->camera_controller[selected_entity_index].sensitivity,
                    ecs::CameraControllerComponent::SENSITIVITY_MIN, ecs::CameraControllerComponent::SENSITIVITY_MAX
                );
                ImGui::SliderFloat(
                    "Camera Speed", &registry->camera_controller[selected_entity_index].camera_speed,
                    ecs::CameraControllerComponent::CAMERA_SPEED_MIN, ecs::CameraControllerComponent::CAMERA_SPEED_MAX
                );
            }
        }
        ImGui::End();
    }

    ImGui::Render();
}

void renderer::imgui::Render(Renderer* renderer) {
    ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), renderer->frames[renderer->current_frame_index].command_buffer);
};
