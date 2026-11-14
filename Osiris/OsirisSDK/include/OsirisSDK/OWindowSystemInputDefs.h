// Events/WindowEnums.hpp
#pragma once

#include <cstdint>

enum class OKey : int32_t {
    Unknown = -1,
    Space = 32,
    Apostrophe = 39,
    Comma = 44,
    Minus = 45,
    Period = 46,
    Slash = 47,
    D0 = 48, D1, D2, D3, D4, D5, D6, D7, D8, D9,
    Semicolon = 59,
    Equal = 61,
    A = 65, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
    LeftBracket = 91,
    Backslash = 92,
    RightBracket = 93,
    GraveAccent = 96,
    Escape = 256,
    Enter = 257,
    Tab = 258,
    Backspace = 259,
    Insert = 260,
    Delete = 261,
    Right = 262,
    Left = 263,
    Down = 264,
    Up = 265,
    F1 = 290, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12
    // Add additional key mappings as needed
};

enum class OButtonAction : int32_t {
    Release = 0,
    Press = 1,
    Repeat = 2
};

enum class OMouseButton : int32_t {
    Button0 = 0,
    Button1 = 1,
    Button2 = 2,
    Button3 = 3,
    Button4 = 4,
    Button5 = 5,
    Left = Button0,
    Right = Button1,
    Middle = Button2
};

enum class OKeyModifier : int32_t {
    None = 0,
    Shift = 0x0001,
    Control = 0x0002,
    Alt = 0x0004,
    Super = 0x0008,
    CapsLock = 0x0010,
    NumLock = 0x0020
};

// Bitwise operators for OKeyModifier flags
inline constexpr OKeyModifier operator|(OKeyModifier a, OKeyModifier b) 
{
    return static_cast<OKeyModifier>(static_cast<int32_t>(a) | static_cast<int32_t>(b));
}

inline constexpr bool operator&(OKeyModifier a, OKeyModifier b) 
{
    return (static_cast<int32_t>(a) & static_cast<int32_t>(b)) != 0;
}
