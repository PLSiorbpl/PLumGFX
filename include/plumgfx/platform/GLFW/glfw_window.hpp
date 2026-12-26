#pragma once
#include <cstdint>
#include <queue>

#include "plumgfx/core/window.hpp"
#include <GLFW/glfw3.h>
#include "plumgfx/core/event.hpp"
#include "plumgfx/platform/window_impl.hpp"

namespace plum::detail {
    extern uint32_t glfw_users;

    void acquire_glfw();

    void release_glfw();

    class GLFWWindow : public WindowImpl {
    private:
        GLFWwindow* handle = nullptr;

        // TODO --------------
        // Consider allowing user for his own callbacks but not directly to glfw
        static void window_size_callback(GLFWwindow* window, int width, int height);
        static void window_close_callback(GLFWwindow* window);
        static void window_focus_callback(GLFWwindow* window, int focused);

        static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
        static void char_callback(GLFWwindow* window, unsigned int codepoint);

        static void mouse_pos_callback(GLFWwindow* window, double xpos, double ypos);
        static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
        static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

        void push_event(Event event);
        static Key convert_key(int glfw_key);
        static MouseButton convert_button(int glfw_button);
        static ModifierKey convert_modifier_key(int mods);
        void update_cursor_mode() const;

    public:
        explicit GLFWWindow (const WindowDesc& desc);
        ~GLFWWindow() override;

        void poll_events() override;
        bool poll_event(Event& event) override;
        void close() override;

        [[nodiscard]] bool is_open() const override;
        [[nodiscard]] uint32_t width() const override;
        [[nodiscard]] uint32_t height() const override;
        [[nodiscard]] uint32_t framebuffer_width() const override;
        [[nodiscard]] uint32_t framebuffer_height() const override;
        [[nodiscard]] int32_t x() const override;
        [[nodiscard]] int32_t y() const override;
        [[nodiscard]] bool is_focused() const override;
        [[nodiscard]] bool is_minimized() const override;
        [[nodiscard]] bool is_maximized() const override;

        void set_title(const std::string& title) override;
        void set_size(uint32_t width, uint32_t height) override;
        void set_pos(int32_t x, int32_t y) override;
        void maximize() const override;
        void minimize() const override;
        void restore() const override;
        void set_visible(bool visible) const override;
        void set_resizable(bool resizable) const override;
        void set_decorated(bool decorated) const override;
        void set_cursor_visible(bool visible) override;
        void set_cursor_locked(bool locked) override;

    private:
        bool m_cursorVisible = true;
        bool m_cursorLocked = false;
    };
}
