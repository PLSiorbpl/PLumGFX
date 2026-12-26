#pragma once
#include <cstdint>
#include <variant>

#include "plumgfx/input/input_types.hpp"

namespace plum {
    // I kinda dont like this but it works
    class Event {
    public:
        // TODO --------------
        // move all the structs to other file
        // so its a bit more readable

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

        // Closest to what I wanted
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
