#include "plumgfx/plumgfx.hpp"
#include <iostream>

int main() {
    const plum::Application app({.title = "Hello Window", .width = 1280, .height = 720});
    auto &window = app.window();
    const auto &input = window.input();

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

        if (input.is_key_pressed(plum::Key::M))
            window.minimize();
        if (input.is_key_pressed(plum::Key::Escape))
            app.close();
        if (input.mouse_scroll().y != 0 || input.mouse_scroll().x != 0)
            std::cout << "Scroll: x:" << input.mouse_scroll().x << " y:" << input.mouse_scroll().y << "\n";
        std::cout << "FPS: " << time.fps() << " avg: " << time.average_fps() << "\n";

        time.limit_fps();
    }

    std::cout << window.width() << "x" << window.height() << '\n';

    app.close();
    return 0;
}
