#include "plumgfx/core/window.hpp"

#include "plumgfx/platform/GLFW/glfw_window.hpp"
#include "plumgfx/platform/window_factory.hpp"

namespace plum {
    Window::Window(const WindowDesc& desc) : impl_(detail::create_window_impl(desc)) {}

    void Window::poll_events() const {
        if (impl_)
            impl_->poll_events();
    }

    bool Window::poll_event(Event &event) const {
        return impl_->poll_event(event);
    }

    bool Window::is_open() const {
        return impl_ && impl_->is_open();
    }

    void Window::close() const {
        if (impl_)
            impl_->close();
    }

    void Window::set_title(const std::string &title) const {
        if (impl_)
            impl_->set_title(title);
    }

    uint32_t Window::width() const {
        if (!impl_) return 0;

        return impl_->width();
    }

    uint32_t Window::height() const {
        if (!impl_) return 0;

        return impl_->height();
    }
}
