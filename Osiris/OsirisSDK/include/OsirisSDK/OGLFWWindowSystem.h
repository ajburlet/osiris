#pragma once

#include <memory>

#include "OsirisSDK/OWindowSystem.h"

/**
 * @brief Window system using the GLFW framework.
 */
class OGLFWWindowSystem : public OWindowSystem
{
public:
    /**
     * @brief Class constructor.
     */
    OGLFWWindowSystem(const Properties& props);

    /**
     * @brief Class destructor.
     */
    ~OGLFWWindowSystem();

public:
    void onUpdate();
    uint32_t getWidth() const;
    uint32_t getHeight() const;
    
    void setVSync(bool enabled);
    bool isVSync() const;
    bool shouldClose() const;
    void* getNativeWindow() const;

private:
/**
 * @cond INTERNAL
 */
    struct Impl;
    std::unique_ptr<Impl> _impl;
/**
 * @endcond
 */
};