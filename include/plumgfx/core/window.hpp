#pragma once
#include <cstdint>
#include <memory>
#include <string>

#include "plumgfx/platform/window_impl.hpp"
#include "event.hpp"
#include "plumgfx/input/input.hpp"

namespace plum {
    struct WindowDesc {
        std::string title = "New window";
        uint32_t width = 1280;
        uint32_t height = 720;
    };

    class Window {
    public:
        explicit Window(const WindowDesc& desc);
        ~Window() = default;
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) noexcept = default;
        Window& operator=(Window&&) noexcept = default;

        void poll_events();
        bool poll_event(Event &event);
        void close() const;

        void set_title(const std::string& title) const;
        void set_size(uint32_t width, uint32_t height) const;
        void set_pos(int32_t x, int32_t y) const;
        void maximize() const;
        void minimize() const;
        void restore() const;
        void set_visible(bool visible) const;
        void set_resizable(bool resizable) const;
        void set_decorated(bool decorated) const;
        void set_cursor_visible(bool visible) const;
        void set_cursor_locked(bool locked) const;

        [[nodiscard]] Input& input();
        [[nodiscard]] const Input& input() const;
        [[nodiscard]] bool is_open() const;
        [[nodiscard]] uint32_t width() const;
        [[nodiscard]] uint32_t height() const;
        [[nodiscard]] uint32_t framebuffer_width() const;
        [[nodiscard]] uint32_t framebuffer_height() const;
        [[nodiscard]] int32_t x() const;
        [[nodiscard]] int32_t y() const;
        [[nodiscard]] bool is_focused() const;
        [[nodiscard]] bool is_minimized() const;
        [[nodiscard]] bool is_maximized() const;
    private:
        Input input_;
        std::unique_ptr<detail::WindowImpl> impl_;

        std::queue<Event> events;
    };
}
