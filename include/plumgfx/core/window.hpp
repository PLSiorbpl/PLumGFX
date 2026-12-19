#pragma once
#include <cstdint>
#include <memory>
#include <string>

#include "plumgfx/platform/window_impl.hpp"
#include "event.hpp"

namespace plum {
    struct WindowDesc {
        std::string title = "New window";
        uint32_t width = 1280;
        uint32_t height = 720;
    };

    class Window {
    public:
        explicit Window(const WindowDesc& desc);
        ~Window() = default;

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        Window(Window&&) noexcept = default;
        Window& operator=(Window&&) noexcept = default;

        void poll_events() const;
        bool poll_event(Event &event) const;

        [[nodiscard]] bool is_open() const;
        void close() const;

        void set_title(const std::string& title) const;

        [[nodiscard]] uint32_t width() const;
        [[nodiscard]] uint32_t height() const;
    private:
        std::unique_ptr<detail::WindowImpl> impl_;
    };
}
