#include "plumgfx/platform/GLFW/glfw_window.hpp"

#include <GLFW/glfw3.h>
#include <queue>

namespace plum::detail {
    uint32_t glfw_users = 0;

    void acquire_glfw() {
        if (glfw_users == 0) {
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

    GLFWWindow::GLFWWindow(const WindowDesc& desc) {
        acquire_glfw();

        handle = glfwCreateWindow(desc.width, desc.height, desc.title.c_str(), nullptr, nullptr);

        if (!handle) {
            release_glfw();
            throw std::runtime_error("PLumGFX: Failed to create window");
        }

        glfwSetWindowUserPointer(handle, this);
        glfwSetWindowSizeCallback(handle, window_size_callback);
        glfwSetWindowCloseCallback(handle, window_close_callback);
        glfwSetWindowFocusCallback(handle, window_focus_callback);
        glfwSetKeyCallback(handle, key_callback);
        glfwSetCharCallback(handle, char_callback);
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

    void GLFWWindow::window_size_callback(GLFWwindow* window, int width, int height) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        impl->push_event(Event(Event::WindowResizedEvent {.width = static_cast<uint32_t>(width), .height = static_cast<uint32_t>(height)}));
    }

    void GLFWWindow::window_close_callback(GLFWwindow *window) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        impl->push_event(Event(Event::WindowClosedEvent {}));
    }

    void GLFWWindow::window_focus_callback(GLFWwindow *window, int focused) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;

        impl->push_event(Event(Event::WindowFocus {.focused = focused}));
    }

    void GLFWWindow::key_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;
    }

    void GLFWWindow::char_callback(GLFWwindow *window, unsigned int codepoint) {
        auto* impl = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
        if (!impl) return;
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

    bool GLFWWindow::is_open() const {
        return handle && !glfwWindowShouldClose(handle);
    }

    void GLFWWindow::close() {
        if (handle)
            glfwSetWindowShouldClose(handle, GLFW_TRUE);
    }

    void GLFWWindow::set_title(const std::string &title) {
        if (handle)
            glfwSetWindowTitle(handle, title.c_str());
    }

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
}
