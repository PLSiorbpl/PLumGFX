#pragma once
#include <cstdint>
#include <variant>

#include "plumgfx/input/input_types.hpp"

namespace plum {
    class Event {
    public:
        struct WindowClosedEvent {};

        struct WindowResizedEvent {
            uint32_t width;
            uint32_t height;
        };

        struct KeyPressedEvent {
            Key key;
            ModifierKey mods;
            bool repeat;
        };

        struct KeyReleasedEvent {
            Key key;
        };

        struct TextInputEvent {
            uint32_t codepoint;
        };

        struct MouseMovedEvent {
            double x;
            double y;
        };

        struct MouseButtonPressedEvent {
            MouseButton button;
            ModifierKey mods;
        };

        struct MouseButtonReleasedEvent {
            MouseButton button;
        };

        struct MouseScrolledEvent {
            double x_offset;
            double y_offset;
        };

        struct WindowFocus {
            int focused;
        };

        using EventData = std::variant<
            WindowClosedEvent,
            WindowResizedEvent,
            KeyPressedEvent,
            KeyReleasedEvent,
            MouseMovedEvent,
            MouseButtonPressedEvent,
            MouseButtonReleasedEvent,
            MouseScrolledEvent,
            WindowFocus,
            TextInputEvent
        >;

        Event() = default;
        explicit Event(EventData data) : data_(std::move(data)) {}

        template<typename T>
        [[nodiscard]] bool is() const {
            return std::holds_alternative<T>(data_);
        }

        template<typename T>
        const T& get() const {
            return std::get<T>(data_);
        }

        template<typename T>
        const T* get_if() const {
            return std::get_if<T>(&data_);
        }

    private:
        EventData data_;
    };
}
