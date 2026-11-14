#include "OsirisSDK/OException.h"
#include "OsirisSDK/OGLFWWindowSystem.h"

#include "OsirisSDK/OWindowSystem.h"

std::unique_ptr<OWindowSystem>
OWindowSystem::Create(const OWindowSystem::Properties& aProperties)
{
    switch(aProperties.framework) {
    case OWindowSystem::Properties::Framework::glfw:
        return std::make_unique<OGLFWWindowSystem>(aProperties);
    default:
        throw OEx("Invalid window system");
    }
}