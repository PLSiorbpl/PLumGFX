#include "plumgfx/core/application.hpp"

#include "plumgfx/platform/window_factory.hpp"

namespace plum {
    Application::Application(const WindowDesc& desc) : impl_(detail::create_window_impl(desc)) {}

    void Application::close() const { if (impl_) impl_->close(); }

    Window &Application::window() const {
        if (!impl_)
            throw std::runtime_error("Window is not initialized");

        return *impl_;
    }
}
