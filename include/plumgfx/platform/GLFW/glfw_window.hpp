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
        std::queue<Event> events;

        static void window_size_callback(GLFWwindow* window, int width, int height);
        static void window_close_callback(GLFWwindow* window);
        static void window_focus_callback(GLFWwindow* window, int focused);
        static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
        static void char_callback(GLFWwindow* window, unsigned int codepoint);

        void push_event(Event event);

    public:
        explicit GLFWWindow (const WindowDesc& desc);
        ~GLFWWindow() override;

        void poll_events() override;
        bool poll_event(Event& event) override;

        [[nodiscard]] bool is_open() const override;
        void close() override;

        [[nodiscard]] uint32_t width() const override;
        [[nodiscard]] uint32_t height() const override;

        void set_title(const std::string& title) override;
    };
}
