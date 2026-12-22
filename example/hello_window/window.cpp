#include "plumgfx/plumgfx.hpp"
#include <iostream>

int main() {
    plum::Window window({"Hello Window", 1280, 720});

    plum::Event event;

    while (window.is_open()) {
        window.poll_events();

        while (window.poll_event(event)) {
            if (const auto e = event.get_if<plum::Event::KeyReleasedEvent>()) {
                if (e->key == plum::Key::Escape)
                    window.close();
                if (e->key == plum::Key::M)
                    window.restore();
            }
        }
    }

    std::cout << window.width() << "x" << window.height() << '\n';

    return 0;
}