#include "plumgfx/platform/window_factory.hpp"

#include "plumgfx/platform/window_impl.hpp"

#if defined(PLUM_PLATFORM_DESKTOP)
    #include "plumgfx/platform/GLFW/glfw_window.hpp"
#elif defined(PLUM_PLATFORM_PLUM_OS)

#else
    #include "plumgfx/platform/GLFW/glfw_window.hpp"
#endif

namespace plum::detail {

    std::unique_ptr<WindowImpl> create_window_impl(const WindowDesc& desc) {
#if defined(PLUM_PLATFORM_DESKTOP)
        return std::make_unique<GLFWWindow>(desc);
#elif defined(PLUM_PLATFORM_PLUM_OS)

#else
        return std::make_unique<GLFWWindow>(desc);
#endif
    }

}