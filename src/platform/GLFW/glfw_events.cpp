#include "plumgfx/platform/GLFW/glfw_window.hpp"

namespace plum::detail {
    // =====================================
    // Window Callbacks
    void GLFWWindow::window_size_callback(GLFWwindow* window, int width, int height) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        impl->push_event(Event(
            Event::WindowResizedEvent {.width = static_cast<uint32_t>(width), .height = static_cast<uint32_t>(height)}
            ));
    }

    void GLFWWindow::window_close_callback(GLFWwindow *window) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        impl->push_event(Event(Event::WindowClosedEvent {}));
    }

    void GLFWWindow::window_focus_callback(GLFWwindow *window, int focused) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        impl->push_event(Event(
            Event::WindowFocus {.focused = focused}
            ));
    }

    // =====================================
    // Keyboard Callbacks
    void GLFWWindow::key_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        const Key converted = convert_key(key);
        const ModifierKey mods_converted = convert_modifier_key(mods);

        switch (action) {
            case GLFW_PRESS:
                impl->push_event(Event(Event::KeyPressedEvent {.key = converted, .mods = mods_converted, .repeat = PLUM_FALSE}));
                break;
            case GLFW_RELEASE:
                impl->push_event(Event(Event::KeyReleasedEvent {.key = converted}));
                break;
            case GLFW_REPEAT:
                impl->push_event(Event(Event::KeyPressedEvent {.key = converted, .mods = mods_converted, .repeat = PLUM_TRUE}));
                break;
            default:
                break;
        }
    }

    void GLFWWindow::char_callback(GLFWwindow *window, unsigned int codepoint) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        impl->push_event(Event(Event::TextInputEvent {.codepoint = codepoint}));
    }

    // =====================================
    // Mouse Callbacks
    void GLFWWindow::mouse_pos_callback(GLFWwindow *window, double xpos, double ypos) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        impl->push_event(Event(Event::MouseMovedEvent {.x = xpos, .y = ypos}));
    }

    void GLFWWindow::mouse_button_callback(GLFWwindow *window, int button, int action, int mods) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        const MouseButton converted = convert_button(button);
        const ModifierKey mods_converted = convert_modifier_key(mods);

        switch (action) {
            case GLFW_PRESS:
                impl->push_event(Event(Event::MouseButtonPressedEvent {.button = converted, .mods = mods_converted}));
                break;
            case GLFW_RELEASE:
                impl->push_event(Event(Event::MouseButtonReleasedEvent {.button = converted}));
                break;
            default:
                break;
        }
    }

    void GLFWWindow::scroll_callback(GLFWwindow *window, double xoffset, double yoffset) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        impl->push_event(Event(
            Event::MouseScrolledEvent {.x_offset = xoffset, .y_offset = yoffset}
            ));
    }
}
