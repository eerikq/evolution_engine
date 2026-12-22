#include <cstring>
#include <evo/core.h>
#include <evo/ecs.h>
#include <evo/platform.h>
#include <evo/renderer.h>
#include <exception>

// custom ifndefs to avoid including <stdlib.h>
#ifndef EXIT_FAILURE
#define EXIT_FAILURE 1
#endif
#ifndef EXIT_SUCCESS
#define EXIT_SUCCESS 0
#endif

int main() {
    try {
        core::Time time = {};
        platform::Input input = {};
        platform::Window window = {};
        renderer::Renderer* renderer = nullptr;
        ecs::Registry registry = {};

        platform::WindowDesc window_descriptor = {
            .app_name = "Evolution Engine",
            .app_identifier = "eerikq.evolution_engine",
            .app_version = "0.0.1",
        };
        if (!platform::Init(&window_descriptor)) return EXIT_FAILURE;
        if (!platform::CreateWindow(&window, &window_descriptor)) return EXIT_FAILURE;

        renderer::RendererDesc renderer_desc = {
            .required_validation_layers = {"VK_LAYER_KHRONOS_validation"},
            .required_device_extensions = {"VK_KHR_swapchain"},
        };
        if (!renderer::Create(&window, &renderer_desc, &renderer)) return EXIT_FAILURE;
        renderer::imgui::CreateContext(&window, renderer);

        renderer::MeshHandle mesh_handle;
        renderer::ImageHandle image_handle;
        renderer::LoadImageAsset("assets/fuck.png", renderer, &image_handle);

        renderer::LoadMeshAsset("assets/patrick.obj", renderer, &mesh_handle);
        renderer::LoadImageAsset("assets/patrick.png", renderer, &image_handle);

        renderer::LoadMeshAsset("assets/spongebob.obj", renderer, &mesh_handle);
        renderer::LoadImageAsset("assets/spongebob.png", renderer, &image_handle);

        renderer::LoadMeshAsset("assets/viking_room.obj", renderer, &mesh_handle);
        renderer::LoadImageAsset("assets/viking_room.png", renderer, &image_handle);

        // create camera
        ecs::Entity* camera_entity;
        ecs::CreateEntity(&registry, &camera_entity);
        ecs::AddComponent(ecs::ComponentFlags::Camera, camera_entity);
        ecs::AddComponent(ecs::ComponentFlags::Rotation, camera_entity);
        ecs::AddComponent(ecs::ComponentFlags::Position, camera_entity);
        ecs::AddComponent(ecs::ComponentFlags::Name, camera_entity);
        strcpy(registry.name[camera_entity->id].value, "Main Camera");

        // create patrick
        ecs::Entity* patrick_entity;
        ecs::CreateEntity(&registry, &patrick_entity);
        ecs::AddComponent(ecs::ComponentFlags::Mesh, patrick_entity);
        ecs::AddComponent(ecs::ComponentFlags::Scale, patrick_entity);
        ecs::AddComponent(ecs::ComponentFlags::Rotation, patrick_entity);
        ecs::AddComponent(ecs::ComponentFlags::Position, patrick_entity);
        ecs::AddComponent(ecs::ComponentFlags::Name, patrick_entity);
        strcpy(registry.name[patrick_entity->id].value, "Patrick.exe");

        while (!window.should_close) {
            core::UpdateTime(&time);
            platform::PollEvents(&window, &input);

            renderer::ProcessAssetTransferQueue(renderer);
            ecs::ProcessEntities(&registry, renderer);

            renderer::imgui::Process(&time, &registry, renderer);

            if (window.was_resized) {
                platform::ResizeWindow(&window);
                renderer::ResizeOutput(window.resolution, renderer);
            }
            renderer::DrawFrame(renderer);
        }

        renderer::imgui::DestroyContext();
        renderer::Destroy(&window, &renderer);

        platform::DestroyWindow(&window);
        platform::Quit();
    } catch (const std::exception& e) {
        print::Fatal("Exception: {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
