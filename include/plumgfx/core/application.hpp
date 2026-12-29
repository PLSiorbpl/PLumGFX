#pragma once
#include <cstdint>
#include <memory>
#include <string>

#include "window.hpp"

namespace plum {
    // TODO ------------
    // Add settings field
    struct WindowDesc {
        std::string title = "New window";
        uint32_t width = 1280;
        uint32_t height = 720;
    };

    // TODO ------------
    // Add Timer here?
    // Implement rendering or setting up renderer
    // Multi window support
    class Application {
    public:
        explicit Application(const WindowDesc& desc);
        ~Application() = default;
        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;
        Application(Application&&) noexcept = default;
        Application& operator=(Application&&) noexcept = default;

        void close() const;

        [[nodiscard]] Window& window() const;

    private:
        std::unique_ptr<Window> impl_;
    };
}
