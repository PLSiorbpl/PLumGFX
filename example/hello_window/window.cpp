#include "plumgfx/plumgfx.hpp"
#include <iostream>

int main() {
    plum::Window window({"Hello Window", 1280, 720});

    plum::Event event;

    while (window.is_open()) {
        window.poll_events();

        while (window.poll_event(event)) {
            std::cout << "event";
            if (const auto e = event.get_if<plum::Event::WindowResizedEvent>()) {
                std::cout << e->width << "x" << e->height << std::endl;
            }
        }
    }

    std::cout << window.width() << "x" << window.height() << '\n';

    return 0;
}