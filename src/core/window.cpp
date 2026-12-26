#include "plumgfx/core/window.hpp"

#include "plumgfx/platform/GLFW/glfw_window.hpp"
#include "plumgfx/platform/window_factory.hpp"

namespace plum {
    Window::Window(const WindowDesc& desc) : impl_(detail::create_window_impl(desc)) {}

    void Window::poll_events() {
        if (!impl_) return;
        impl_->poll_events();

        input_.reset();
        Event event;
        while (impl_->poll_event(event)) {
            input_.process_event(event);
            // This can soo easily eat your ram if you dont call poll_event()
            events.push(std::move(event));
        }
    }

    bool Window::poll_event(Event &event) {
        if (events.empty()) return false;
        event = std::move(events.front());
        events.pop();
        return true;
    }
    // ======================================
    // Everything below is just bad implementation I dont like this
    void Window::close() const { if (impl_) impl_->close(); }

    void Window::set_title(const std::string &title) const { if (impl_) impl_->set_title(title); }
    void Window::set_size(const uint32_t width, const uint32_t height) const { if (impl_) impl_->set_size(width, height); }
    void Window::set_pos(const int32_t x, const int32_t y) const { if (impl_) impl_->set_pos(x, y); }

    uint32_t Window::width() const { if (!impl_) return 0; return impl_->width(); }
    uint32_t Window::height() const { if (!impl_) return 0; return impl_->height(); }

    int32_t Window::x() const { if (!impl_) return 0; return impl_->x(); }
    int32_t Window::y() const { if (!impl_) return 0; return impl_->y(); }

    uint32_t Window::framebuffer_width() const { if (!impl_) return 0; return impl_->framebuffer_width(); }
    uint32_t Window::framebuffer_height() const { if (!impl_) return 0; return impl_->framebuffer_height(); }

    bool Window::is_open() const { return impl_ && impl_->is_open(); }
    bool Window::is_focused() const { return impl_ && impl_->is_focused(); }
    bool Window::is_minimized() const { return impl_ && impl_->is_minimized(); }
    bool Window::is_maximized() const { return impl_ && impl_->is_maximized(); }

    void Window::maximize() const { if (impl_) impl_->maximize(); }
    void Window::minimize() const { if (impl_) impl_->minimize(); }
    void Window::restore() const { if (impl_) impl_->restore(); }

    void Window::set_visible(const bool visible) const { if (impl_) impl_->set_visible(visible); }
    void Window::set_resizable(const bool resizable) const { if (impl_) impl_->set_resizable(resizable); }
    void Window::set_decorated(const bool decorated) const { if (impl_) impl_->set_decorated(decorated); }
    void Window::set_cursor_visible(const bool visible) const {if (impl_) impl_->set_cursor_visible(visible); }
    void Window::set_cursor_locked(const bool locked) const {if (impl_) impl_->set_cursor_locked(locked); }

    Input &Window::input() { return input_; }
    const Input &Window::input() const { return input_; }
}
