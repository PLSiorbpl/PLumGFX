#pragma once
#include <queue>
#include <string>

#include "plumgfx/core/event.hpp"

namespace plum::detail {
    // window.close() -> impl.close() -> glfwShouldClose fr
    // Not fan of writing same code 3 times
    class WindowImpl {
    public:
        std::queue<Event> events;
        virtual ~WindowImpl() = default;

        virtual void poll_events() = 0;
        virtual bool poll_event(Event& event) = 0;
        virtual void close() = 0;

        [[nodiscard]] virtual bool is_open() const = 0;
        [[nodiscard]] virtual uint32_t width() const = 0;
        [[nodiscard]] virtual uint32_t height() const = 0;
        [[nodiscard]] virtual uint32_t framebuffer_width() const = 0;
        [[nodiscard]] virtual uint32_t framebuffer_height() const = 0;
        [[nodiscard]] virtual int32_t x() const = 0;
        [[nodiscard]] virtual int32_t y() const = 0;
        [[nodiscard]] virtual bool is_focused() const = 0;
        [[nodiscard]] virtual bool is_minimized() const = 0;
        [[nodiscard]] virtual bool is_maximized() const = 0;

        virtual void set_title(const std::string& title) = 0;
        virtual void set_size(uint32_t width, uint32_t height) = 0;
        virtual void set_pos(int32_t x, int32_t y) = 0;
        virtual void maximize() const = 0;
        virtual void minimize() const = 0;
        virtual void restore() const = 0;
        virtual void set_visible(bool visible) const = 0;
        virtual void set_resizable(bool resizable) const = 0;
        virtual void set_decorated(bool decorated) const = 0;
        virtual void set_cursor_visible(bool visible) = 0;
        virtual void set_cursor_locked(bool locked) = 0;
    };
}
