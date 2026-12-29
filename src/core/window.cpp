#include "plumgfx/core/window.hpp"

namespace plum {
    Input &Window::input() {
        return input_;
    }

    bool Window::poll_event(Event &event) {
        if (events.empty())
            return false;

        event = std::move(events.front());
        events.pop();

        return true;
    }

    void Window::push_event(Event event) {
        input_.process_event(event);
        events.push(std::move(event));
    }

    void Window::poll_events() {
        input().reset();
        poll_native_events();
    }
}
