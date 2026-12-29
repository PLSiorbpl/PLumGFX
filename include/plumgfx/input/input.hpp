#pragma once
#include <array>

#include "glm/glm.hpp"
#include "input_types.hpp"
#include "plumgfx/core/event.hpp"

namespace plum {
    class Input {
    public:
        // TODO -----------------
        // Add is_key_just_pressed or smt like this
        // Add is_key_just_released
        [[nodiscard]] bool is_key_pressed(Key key) const;
        [[nodiscard]] bool is_mouse_button_pressed(MouseButton button) const;
        [[nodiscard]] glm::vec2 mouse_position() const;
        [[nodiscard]] glm::vec2 mouse_scroll() const;

    private:
        void process_event(const Event &event);
        void reset();

        std::array<bool, static_cast<int>(Key::Count)> keys_ = {false};
        std::array<bool, static_cast<int>(MouseButton::Count)> buttons_ = {false};
        glm::vec2 mouse_pos_ = {};
        glm::vec2 mouse_scroll_ = {};
        friend class Window; // Thank god this exists
    };
}
