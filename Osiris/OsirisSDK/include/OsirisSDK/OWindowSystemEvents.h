#pragma once

#include <cstdint>

#include "OsirisSDK/OWindowSystemInputDefs.h"

/**
 * @brief Event triggered when a window close request is received. 
 */
struct OWindowCloseEvent {};

/**
 * @brief Event triggered when the window dimensions change.
 */
struct OWindowResizeEvent {
    int32_t width;      ///< New window width in pixels.
    int32_t height;     ///< New window height in pixels.
};

/**
 * @brief Event triggered upon a keyboard key press, release, or repeat.
 */
struct OKeyEvent {
    OKey keyCode;           ///< Logical key identifier.
    int32_t scancode;       ///< Physical hardware keyboard scancode.
    OButtonAction action;   ///< Button action state (press, release, repeat).
    OKeyModifier mods;      ///< Active modifier flags (shift, ctrl, alt, etc.).
};

/**
 * @brief Event triggered when the mouse cursor moves across the window.
 */
struct OMouseMovedEvent {
    double xPos; ///< Cursor x-axis coordinate position.
    double yPos; ///< Cursor y-axis coordinate position.
};

/**
 * @brief Event triggered when a mouse button is pressed or released.
 */
struct OMouseButtonEvent {
    OMouseButton button;    ///< Specific mouse button identifier.
    OButtonAction action;   ///< Button action state (press, release).
    OKeyModifier mods;      ///< Active modifier flags.
    double xPos;            ///< Cursor x-axis coordinate position.
    double yPos;            ///< Cursor y-axis coordinate position.
};

/**
 * @brief Event triggered when the mouse scroll wheel is rotated. 
 */
struct OScrollEvent {
    double xOffset; ///< Scroll x-axis offset delta. 
    double yOffset; ///< Scroll y-axis offset delta.
};
