#include <SDL3/SDL_events.h>
#include <evo/core/print.h>
#include <evo/platform/events.h>
#include <evo/platform/window.h>
#include <imgui_impl_sdl3.h>

void platform::PollEvents(Window* window, Input* input) {
    memcpy(input->keys_previous, input->keys_current, sizeof(input->keys_current));
    memcpy(input->mouse_previous, input->mouse_current, sizeof(input->mouse_current));

    input->mouse_delta = {0.0f, 0.0f};
    input->scroll_delta = {0.0f, 0.0f};

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);

        switch (event.type) {
            case SDL_EVENT_QUIT: window->should_close = true; break;
            case SDL_EVENT_WINDOW_RESIZED: window->was_resized = true; break;
            case SDL_EVENT_KEY_UP:
            case SDL_EVENT_KEY_DOWN: {
                if (event.key.repeat) {
                    break;
                }

                bool is_down = event.type == SDL_EVENT_KEY_DOWN;
                input->keys_current[(u16)event.key.scancode] = is_down;
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_UP:
            case SDL_EVENT_MOUSE_BUTTON_DOWN: {

                bool is_down = event.type == SDL_EVENT_MOUSE_BUTTON_DOWN;
                input->mouse_current[event.button.button] = is_down;
                break;
            }
            case SDL_EVENT_MOUSE_MOTION:
                input->mouse_position = {event.motion.x, event.motion.y};
                input->mouse_delta += {event.motion.xrel, event.motion.yrel};
                break;
            case SDL_EVENT_MOUSE_WHEEL: input->scroll_delta += {event.wheel.x, event.wheel.y}; break;
        }
    }
}

bool platform::GetKeyUp(const Key key, const Input* input) {
    if (input == nullptr) {
        print::Error("Invalid GetKeyUp() input");
        return false;
    }

    return input->keys_previous[(u16)key] && !input->keys_current[(u16)key];
}
bool platform::GetKey(const Key key, const Input* input) {
    if (input == nullptr) {
        print::Error("Invalid GetKey() input");
        return false;
    }

    return input->keys_previous[(u16)key] || input->keys_current[(u16)key];
}
bool platform::GetKeyDown(const Key key, const Input* input) {
    if (input == nullptr) {
        print::Error("Invalid GetKeyDown() input");
        return false;
    }

    return !input->keys_previous[(u16)key] && input->keys_current[(u16)key];
}

bool platform::GetMouseUp(const MouseButton button, const Input* input) {
    if (input == nullptr) {
        print::Error("Invalid GetMouseUp() input");
        return false;
    }

    return input->mouse_previous[(u16)button] && !input->mouse_current[(u16)button];
}
bool platform::GetMouse(const MouseButton button, const Input* input) {
    if (input == nullptr) {
        print::Error("Invalid GetMouse() input");
        return false;
    }

    return input->mouse_previous[(u16)button] || input->mouse_current[(u16)button];
}
bool platform::GetMouseDown(const MouseButton button, const Input* input) {
    if (input == nullptr) {
        print::Error("Invalid GetMouseDown() input");
        return false;
    }

    return !input->mouse_previous[(u16)button] && input->mouse_current[(u16)button];
}
