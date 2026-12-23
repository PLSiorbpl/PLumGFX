#include "plumgfx/plumgfx.hpp"
#include <iostream>

int main() {
    plum::Window window({"Hello Window", 1280, 720});

    plum::Event event;

    while (window.is_open()) {
        window.poll_events();

        while (window.poll_event(event)) { // Very needed    really
            if (const auto e = event.get_if<plum::Event::WindowFocus>()) {
                if (e->focused)
                    std::cout << "Focused Window!";
            }
        }

        if (window.input().is_key_pressed(plum::Key::M))
            window.minimize();
        if (window.input().is_key_pressed(plum::Key::Escape))
            window.close();
        if (window.input().mouse_scroll().y != 0 || window.input().mouse_scroll().x != 0)
            std::cout << "Scroll: x:" << window.input().mouse_scroll().x << " y:" << window.input().mouse_scroll().y << "\n";
    }

    std::cout << window.width() << "x" << window.height() << '\n';

    return 0;
}