#pragma once

#include <memory>
#include <cstdint>

#include "OsirisSDK/OString.hpp"

/**
 * @brief Abstract platform-agnostic window system interface.
 * 
 * Encapsulates window creation, lifecycle management, framebuffer updates,
 * and context control across different windowing backends (such as GLFW).
 */
class OWindowSystem {
public:
    /**
     * @brief Configuration properties used during window system initialization. 
     */
    struct Properties {
        /**
         * @brief Supported windowing and backend frameworks.
         */
        enum class Framework {
            glfw = 0,   ///< GLFW windowing framework backend.
        };
       
        Framework framework = Framework::glfw;      ///< Active window framework backend.
        OString   title = "Osiris Engine window";   ///< Window title bar text string.
        int32_t   x = 0;                            ///< Initial window X position in screen coordinates.
        int32_t   y = 0;                            ///< Initial window Y position in screen coordinates.
        uint32_t  width = 1280;                     ///< Initial window width in pixels.
        uint32_t  height = 720;                     ///< Initial window height in pixels.
        bool      vsync = true;                     ///< Vertical synchronization toggle state.
    };

public:
    /**
     * @brief Class destructor.
     */
    virtual ~OWindowSystem() = default;

    /**
     * @brief Processes pending window/OS events and swaps the back/front rendering buffers.
     */
    virtual void onUpdate() = 0;

    /**
     * @brief Retrieves the current framebuffer width of the window in pixels.
     * @return Width in pixels.
     */
    virtual uint32_t getWidth() const = 0;

    /**
     * @brief Retrieves the current framebuffer height of the window in pixels.
     * @return Height in pixels.
     */
    virtual uint32_t getHeight() const = 0;
   
    /**
     * @brief Enables or disables vertical synchronization (VSync).
     * @param enabled True to enable VSync, false to disable.
     */
    virtual void setVSync(bool enabled) = 0;

    /**
     * @brief Checks whether vertical synchronization is currently active.
     * @return true If VSync is enabled.
     * @return false If VSync is disabled.
     */
    virtual bool isVSync() const = 0;

    /**
     * @brief Checks if a close signal has been requested for the window.
     * @return true If the user or OS requested the window to close.
     * @return false Otherwise.
     */
    virtual bool shouldClose() const = 0;

    /**
     * @brief Retrieves the underlying raw platform-specific native window handle.
     * @return void* Pointer to the native window instance (e.g., GLFWwindow*).
     */
    virtual void* getNativeWindow() const = 0;

    /**
     * @brief Factory method to instantiate a concrete platform-specific window system.
     * @param props Configuration properties defining window dimensions, title, and backend.
     * @return Unique pointer owning the created window instance.
     */
    static std::unique_ptr<OWindowSystem> Create(const Properties& props = {});
};