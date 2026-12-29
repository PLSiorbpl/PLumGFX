#pragma once
#include <queue>
#include <string>

#include "plumgfx/core/event.hpp"
#include "plumgfx/input/input.hpp"

namespace plum {
    class Window {
    public:
        virtual ~Window() = default;

        void poll_events();
        bool poll_event(Event& event);
        virtual void close() = 0;

        [[nodiscard]] Input& input();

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

    protected:
        virtual void poll_native_events() = 0;
        void push_event(Event event);

    private:
        std::queue<Event> events;
        Input input_;
    };
}
