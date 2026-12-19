#pragma once
#include "plumgfx/core/event.hpp"

#include <string>

namespace plum::detail {
    class WindowImpl {
    public:
        virtual ~WindowImpl() = default;

        virtual void poll_events() = 0;
        virtual bool poll_event(Event& event) = 0;

        [[nodiscard]] virtual bool is_open() const = 0;
        virtual void close() = 0;

        [[nodiscard]] virtual uint32_t width() const = 0;
        [[nodiscard]] virtual uint32_t height() const = 0;

        virtual void set_title(const std::string& title) = 0;
    };
}
