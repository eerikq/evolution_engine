#pragma once
#include <evo/core/math.h>
#include <evo/platform/input_codes.h>

namespace platform {
    struct Window;

    struct Input {
        vec2 mouse_position = {0.0f, 0.0f};
        vec2 mouse_delta = {0.0f, 0.0f};
        vec2 scroll_delta = {0.0f, 0.0f};
        // key & mouse buttom states
        bool keys_current[(u32)Key::Count] = {};
        bool keys_previous[(u32)Key::Count] = {};
        bool mouse_current[(u32)MouseButton::Count] = {};
        bool mouse_previous[(u32)MouseButton::Count] = {};
    };

    void PollEvents(Window* window, Input* input);

    bool GetKeyUp(const Key key, const Input* input);
    bool GetKey(const Key key, const Input* input);
    bool GetKeyDown(const Key key, const Input* input);

    bool GetMouseUp(const MouseButton button, const Input* input);
    bool GetMouse(const MouseButton button, const Input* input);
    bool GetMouseDown(const MouseButton button, const Input* input);
} // namespace platform
