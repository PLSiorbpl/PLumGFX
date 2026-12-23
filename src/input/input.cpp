#include "plumgfx/input/input.hpp"

namespace plum {
    void Input::process_event(const Event &event) {
        // ------------------
        // Keyboard
        if (const auto e = event.get_if<Event::KeyPressedEvent>()) {
            keys_[static_cast<size_t>(e->key)] = true;
        } else
        if (const auto e = event.get_if<Event::KeyReleasedEvent>()) {
            keys_[static_cast<size_t>(e->key)] = false;
        } else

        // ------------------
        // Mouse
        if (const auto e = event.get_if<Event::MouseButtonPressedEvent>()) {
            buttons_[static_cast<size_t>(e->button)] = true;
        } else
        if (const auto e = event.get_if<Event::MouseButtonReleasedEvent>()) {
            buttons_[static_cast<size_t>(e->button)] = false;
        } else

        if (const auto e = event.get_if<Event::MouseMovedEvent>()) {
            mouse_pos_ = {e->x, e->y};
        } else
        if (const auto e = event.get_if<Event::MouseScrolledEvent>()) {
            mouse_scroll_ += glm::vec2(e->x_offset, e->y_offset);
        }
    }

    void Input::reset() {
        mouse_scroll_ = {0, 0};
    }

    bool Input::is_key_pressed(Key key) const {
        return keys_[static_cast<size_t>(key)];
    }

    bool Input::is_mouse_button_pressed(MouseButton button) const {
        return buttons_[static_cast<size_t>(button)];
    }

    glm::vec2 Input::mouse_position() const {
        return mouse_pos_;
    }

    glm::vec2 Input::mouse_scroll() const {
        return mouse_scroll_;
    }
}
