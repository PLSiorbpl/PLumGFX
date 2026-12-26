#include "plumgfx/plumgfx.hpp"
#include <iostream>

int main() {
    plum::Window window({.title = "Hello Window", .width = 1280, .height = 720});

    plum::Event event;

    plum::Time time;
    time.start();
    time.set_target_fps(60);

    while (window.is_open()) {
        time.update();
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
        std::cout << "FPS: " << time.fps() << " avg: " << time.average_fps() << "\n";

        time.limit_fps();
    }

    std::cout << window.width() << "x" << window.height() << '\n';

    return 0;
}
