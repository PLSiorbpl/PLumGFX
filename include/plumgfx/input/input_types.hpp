#pragma once

namespace plum {
#define PLUM_TRUE 1
#define PLUM_FALSE 0

    // I wrote this myself really
    // Letter by letter
    // Also this is basicly 1 to 1 with glfw
    enum class Key {
        Unknown = -1,
        // Printable
        Space = 32,
        Apostrophe = 39, // '
        Comma = 44, // ,
        Minus = 45, // -
        Period = 46, // .
        Slash = 47, // /
        Num0 = 48,
        Num1,
        Num2,
        Num3,
        Num4,
        Num5,
        Num6,
        Num7,
        Num8,
        Num9,
        Semicolon = 59, // ;
        Equal = 61, // =
        A = 65,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        LeftBracket = 91, // [
        Backslash = 92, /* \ */
        RightBracket = 93, // ]
        GraveAccent = 96, // `
        World_1 = 161,
        World_2 = 162,

        // Functional
        Escape = 256,
        Enter,
        TAB,
        Backspace,
        Insert,
        Delete,
        Right,
        Left,
        Dowm,
        Up,
        PageUp,
        PageDown,
        Home,
        End,
        CapsLock = 280,
        ScrollLock,
        NumLock,
        PrintScreen,
        Pause,
        F1 = 290,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        F13,
        F14,
        F15,
        F16,
        F17,
        F18,
        F19,
        F20,
        F21,
        F22,
        F23,
        F24,
        F25,
        Keypad0 = 320,
        Keypad1,
        Keypad2,
        Keypad3,
        Keypad4,
        Keypad5,
        Keypad6,
        Keypad7,
        Keypad8,
        Keypad9,
        KeypadDecimal,
        KeypadDivide,
        KeypadMultiply,
        KeypadSubtract,
        KeypadAdd,
        KeypadEnter,
        KeypadEqual,
        LeftShift = 340,
        LeftControl,
        LeftAlt,
        LeftSuper,
        RightShift,
        RightControl,
        RightAlt,
        RightSuper,
        Menu,
        Count
    };

    enum class MouseButton {
        Unknown = -1,
        Button_1 = 0,
        Button_2 = 1,
        Button_3 = 2,
        Button_4 = 3,
        Button_5 = 4,
        Button_6 = 5,
        Button_7 = 6,
        Button_8 = 7,
        Left = Button_1,
        Right = Button_2,
        Middle = Button_3,
        Count
    };

    enum class ModifierKey : uint8_t {
        None = 0x0,
        Shift = 0x0001,
        Control = 0x0002,
        Alt = 0x0004,
        Super = 0x0008,
        CapsLock = 0x0010,
        NumLock = 0x0020
    };

    // =========================
    // Time savers \/

    constexpr ModifierKey operator|(ModifierKey a, ModifierKey b) {
        return static_cast<ModifierKey>(static_cast<uint8_t>(a) | static_cast<uint8_t>(b));
    }

    constexpr ModifierKey operator|=(ModifierKey &lhs, ModifierKey rhs) {
        return lhs = lhs | rhs;
    }

    constexpr ModifierKey operator&(ModifierKey a, ModifierKey b) {
        return static_cast<ModifierKey>(static_cast<uint8_t>(a) & static_cast<uint8_t>(b));
    }

    constexpr ModifierKey operator&=(ModifierKey &lhs, ModifierKey rhs) {
        return lhs = lhs & rhs;
    }
}
