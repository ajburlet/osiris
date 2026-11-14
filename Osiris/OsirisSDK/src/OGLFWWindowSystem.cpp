#include <GLFW/glfw3.h>

#include "OsirisSDK/OException.h"
#include "OsirisSDK/OWindowSystemEvents.h"
#include "OsirisSDK/OGlobalEventSystem.h"

#include "OsirisSDK/OGLFWWindowSystem.h"


namespace
{

inline OKey translateGLFWKey(int glfwKey)
{
    return static_cast<OKey>(glfwKey);
}

inline OButtonAction translateGLFWAction(int glfwAction)
{
    switch (glfwAction) {
        case GLFW_PRESS:   return OButtonAction::Press;
        case GLFW_RELEASE: return OButtonAction::Release;
        case GLFW_REPEAT:  return OButtonAction::Repeat;
        default:           return OButtonAction::Release;
    }
}

inline OMouseButton translateGLFWMouseButton(int glfwButton)
{
    return static_cast<OMouseButton>(glfwButton);
}

inline OKeyModifier translateGLFWMods(int glfwMods)
{
    int32_t mods = 0;
    if (glfwMods & GLFW_MOD_SHIFT)     mods |= static_cast<int32_t>(OKeyModifier::Shift);
    if (glfwMods & GLFW_MOD_CONTROL)   mods |= static_cast<int32_t>(OKeyModifier::Control);
    if (glfwMods & GLFW_MOD_ALT)       mods |= static_cast<int32_t>(OKeyModifier::Alt);
    if (glfwMods & GLFW_MOD_SUPER)     mods |= static_cast<int32_t>(OKeyModifier::Super);
    if (glfwMods & GLFW_MOD_CAPS_LOCK) mods |= static_cast<int32_t>(OKeyModifier::CapsLock);
    if (glfwMods & GLFW_MOD_NUM_LOCK)  mods |= static_cast<int32_t>(OKeyModifier::NumLock);
    return static_cast<OKeyModifier>(mods);
}

} // namespace


struct OGLFWWindowSystem::Impl {
    OString   title;
    uint32_t  width;
    uint32_t  height;
    bool      vsync;

    GLFWwindow* window = nullptr;
    inline static bool initialized = false;

    ~Impl();

    void init();
    void subscribeToEvents();

    void setVSync(bool enabled);
};

OGLFWWindowSystem::Impl::~Impl()
{
    if (window != nullptr) {
        glfwDestroyWindow(window);
    }
    glfwTerminate();
    initialized = false;
}

void OGLFWWindowSystem::Impl::init()
{
    if (!initialized) {
        if (!glfwInit()) {
            throw OEx("Failed to initialize GLFW");
        }
        glfwSetErrorCallback([](int error, const char* description){
            throw OEx(OString::Fmt("GLFW Error #%d: %s", error, description));
        });
        initialized = true;
    }

    // Configure OpenGL context profile (Core 4.5)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    window = glfwCreateWindow(static_cast<int>(width), 
                                static_cast<int>(height),
                                title.cString(), nullptr, nullptr);
    if (!window) {
        throw OEx("Failed to create GLFW window!");
    }

    glfwMakeContextCurrent(window);
    glfwSetWindowUserPointer(window, this);
    setVSync(vsync);
    subscribeToEvents();
}

void OGLFWWindowSystem::Impl::subscribeToEvents()
{
    glfwSetWindowCloseCallback(window, [](GLFWwindow*) {
        OGlobalEventSystem()->emit<OWindowCloseEvent>();
    });

    glfwSetFramebufferSizeCallback(window, [](GLFWwindow* win, int width, int height) {
        auto* impl = static_cast<Impl*>(glfwGetWindowUserPointer(win));
        impl->width = static_cast<uint32_t>(width);
        impl->height = static_cast<uint32_t>(height);
        glViewport(0, 0, width, height);

        OGlobalEventSystem()->emit<OWindowResizeEvent>(
            static_cast<int32_t>(width), 
            static_cast<int32_t>(height)
        );
    });

    glfwSetKeyCallback(window, [](GLFWwindow*, int key, int scancode, int action, int mods) {
        OGlobalEventSystem()->emit<OKeyEvent>(
            translateGLFWKey(key),
            static_cast<int32_t>(scancode),
            translateGLFWAction(action),
            translateGLFWMods(mods)
        );
    });

    glfwSetCursorPosCallback(window, [](GLFWwindow*, double xpos, double ypos) {
        OGlobalEventSystem()->emit<OMouseMovedEvent>(xpos, ypos);
    });

    glfwSetMouseButtonCallback(window, [](GLFWwindow*, int button, int action, int mods) {
        OGlobalEventSystem()->emit<OMouseButtonEvent>(
            translateGLFWMouseButton(button),
            translateGLFWAction(action),
            translateGLFWMods(mods)
        );
    });

    glfwSetScrollCallback(window, [](GLFWwindow*, double xoffset, double yoffset) {
        OGlobalEventSystem()->emit<OScrollEvent>(xoffset, yoffset);
    });
}

void OGLFWWindowSystem::Impl::setVSync(bool aEnabled)
{
    glfwSwapInterval(aEnabled ? 1 : 0);
    vsync = aEnabled;
}

OGLFWWindowSystem::OGLFWWindowSystem(const Properties& aProps)
    : _impl(std::make_unique<OGLFWWindowSystem::Impl>(
                Impl{
                    .title = aProps.title,
                    .width = aProps.width,
                    .height = aProps.height,
                    .vsync = aProps.vsync,
                }))
{
    _impl->init();
}

OGLFWWindowSystem::~OGLFWWindowSystem()
= default;

void OGLFWWindowSystem::onUpdate()
{
    glfwPollEvents();
    glfwSwapBuffers(_impl->window);
}

uint32_t OGLFWWindowSystem::getWidth() const
{
    return _impl->width;
}

uint32_t OGLFWWindowSystem::getHeight() const
{
    return _impl->height;
}

void OGLFWWindowSystem::setVSync(bool aEnabled)
{
    _impl->setVSync(aEnabled);
}

bool OGLFWWindowSystem::isVSync() const
{
    return _impl->vsync;
}

bool OGLFWWindowSystem::shouldClose() const
{
    return glfwWindowShouldClose(_impl->window);
}

void* OGLFWWindowSystem::getNativeWindow() const
{
    return _impl->window;
}
