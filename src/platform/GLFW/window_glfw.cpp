#include "plumgfx/platform/GLFW/glfw_window.hpp"

#include <iostream>
#include <GLFW/glfw3.h>
#include <queue>

namespace plum::detail {
    uint32_t glfw_users = 0;

    void acquire_glfw() {
        if (glfw_users == 0) {
            // Not per window
            glfwSetErrorCallback([](const int error, const char* description) {
                std::cerr << "GLFW error: " << error << " description: " << description << "\n";
            });
            if (!glfwInit()) {
                throw std::runtime_error("PLumGFX: Failed to initialize GLFW");
            }
        }
        ++glfw_users;
    }

    void release_glfw() {
        if (--glfw_users == 0) {
            glfwTerminate();
        }
    }

    // Idk why but it doesnt work on WSL2
    GLFWWindow::GLFWWindow(const WindowDesc& desc) {
        acquire_glfw();

        handle = glfwCreateWindow(desc.width, desc.height, desc.title.c_str(), nullptr, nullptr);

        if (!handle) {
            release_glfw();
            throw std::runtime_error("PLumGFX: Failed to create window");
        }

        glfwSetWindowUserPointer(handle, this);

        // ================
        // Window
        glfwSetWindowSizeCallback(handle, window_size_callback);
        glfwSetWindowCloseCallback(handle, window_close_callback);
        glfwSetWindowFocusCallback(handle, window_focus_callback);

        // ================
        // Keyboard
        glfwSetKeyCallback(handle, key_callback);
        glfwSetCharCallback(handle, char_callback);

        // ================
        // Mouse
        glfwSetCursorPosCallback(handle, mouse_pos_callback);
        glfwSetMouseButtonCallback(handle, mouse_button_callback);
        glfwSetScrollCallback(handle, scroll_callback);
    }

    GLFWWindow::~GLFWWindow() {
        if (handle) {
            glfwDestroyWindow(handle);
            release_glfw();
        }
    }

    void GLFWWindow::push_event(Event event) {
        events.push(std::move(event));
    }

    void GLFWWindow::poll_events() {
        glfwPollEvents();
    }

    bool GLFWWindow::poll_event(Event& event) {
        if (!handle || events.empty())
            return false;

        event = std::move(events.front());
        events.pop();

        return true;
    }

    bool GLFWWindow::is_open() const { return handle && !glfwWindowShouldClose(handle); }
    void GLFWWindow::close() { if (handle) glfwSetWindowShouldClose(handle, GLFW_TRUE); }
    void GLFWWindow::set_title(const std::string &title) { if (handle) glfwSetWindowTitle(handle, title.c_str()); }
    void GLFWWindow::set_size(const uint32_t width, const uint32_t height) { if (handle) glfwSetWindowSize(handle, width, height); }
    void GLFWWindow::set_pos(const int32_t x, const int32_t y) { if (handle) glfwSetWindowPos(handle, x, y); }

    uint32_t GLFWWindow::width() const {
        if (!handle) return 0;
        int width, height;

        glfwGetWindowSize(handle, &width, &height);
        return static_cast<uint32_t>(width);
    }

    uint32_t GLFWWindow::height() const {
        if (!handle) return 0;
        int width, height;

        glfwGetWindowSize(handle, &width, &height);
        return static_cast<uint32_t>(height);
    }

    int32_t GLFWWindow::x() const {
        if (!handle) return 0;
        int x, y;

        glfwGetWindowPos(handle, &x, &y);
        return x;
    }

    int32_t GLFWWindow::y() const {
        if (!handle) return 0;
        int x, y;

        glfwGetWindowPos(handle, &x, &y);
        return y;
    }

    uint32_t GLFWWindow::framebuffer_width() const {
        if (!handle) return 0;
        int width, height;

        glfwGetFramebufferSize(handle, &width, &height);
        return width;
    }

    uint32_t GLFWWindow::framebuffer_height() const {
        if (!handle) return 0;
        int width, height;

        glfwGetFramebufferSize(handle, &width, &height);
        return height;
    }

    bool GLFWWindow::is_focused() const { if (handle) return glfwGetWindowAttrib(handle, GLFW_FOCUSED); return PLUM_FALSE; }
    bool GLFWWindow::is_minimized() const { if (handle) return !glfwGetWindowAttrib(handle, GLFW_MAXIMIZED); return PLUM_TRUE; }
    bool GLFWWindow::is_maximized() const { if (handle) return glfwGetWindowAttrib(handle, GLFW_MAXIMIZED); return PLUM_FALSE; }

    void GLFWWindow::maximize() const { if (handle) glfwMaximizeWindow(handle); }
    void GLFWWindow::minimize() const { if (handle) glfwIconifyWindow(handle); }
    void GLFWWindow::restore() const { if (handle) glfwRestoreWindow(handle); }

    void GLFWWindow::set_visible(const bool visible) const { if (handle) glfwSetWindowAttrib(handle, GLFW_VISIBLE, visible); }
    void GLFWWindow::set_resizable(const bool resizable) const { if (handle) glfwSetWindowAttrib(handle, GLFW_RESIZABLE, resizable); }
    void GLFWWindow::set_decorated(const bool decorated) const { if (handle) glfwSetWindowAttrib(handle, GLFW_DECORATED, decorated); }
    void GLFWWindow::set_cursor_visible(const bool visible) { m_cursorVisible = visible; update_cursor_mode(); }
    void GLFWWindow::set_cursor_locked(const bool locked) { m_cursorLocked = locked; update_cursor_mode(); }

    void GLFWWindow::update_cursor_mode() const {
        if (!handle) return;
        int mode;
        if (m_cursorLocked)
            mode = m_cursorVisible ? GLFW_CURSOR_CAPTURED : GLFW_CURSOR_DISABLED;
        else
            mode = m_cursorVisible ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_HIDDEN;
        glfwSetInputMode(handle, GLFW_CURSOR, mode);
    }
}
