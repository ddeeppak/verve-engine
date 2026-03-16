#include <verve/platform/window.h>
#include <verve/core/log.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace verve::platform {

static const char* TAG = "Window";

Window::~Window() {
    shutdown();
}

bool Window::init(const WindowConfig& config) {
    if (!glfwInit()) {
        log::error(TAG, "Failed to initialize GLFW");
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, config.glMajor);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, config.glMinor);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, config.resizable ? GLFW_TRUE : GLFW_FALSE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    window_ = glfwCreateWindow(config.width, config.height, config.title.c_str(), nullptr, nullptr);
    if (!window_) {
        log::error(TAG, "Failed to create GLFW window");
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window_);
    glfwSwapInterval(config.vsync ? 1 : 0);

    glfwGetFramebufferSize(window_, &width_, &height_);
    glfwSetWindowUserPointer(window_, this);
    glfwSetFramebufferSizeCallback(window_, framebufferSizeCallback);

    log::info(TAG, "Created %dx%d window \"%s\" (OpenGL %d.%d)",
              width_, height_, config.title.c_str(), config.glMajor, config.glMinor);
    return true;
}

void Window::shutdown() {
    if (window_) {
        glfwDestroyWindow(window_);
        window_ = nullptr;
        glfwTerminate();
        log::info(TAG, "Window destroyed");
    }
}

bool Window::shouldClose() const {
    return window_ && glfwWindowShouldClose(window_);
}

void Window::pollEvents() {
    glfwPollEvents();
}

void Window::swapBuffers() {
    if (window_) glfwSwapBuffers(window_);
}

void Window::framebufferSizeCallback(GLFWwindow* glfwWin, int width, int height) {
    auto* win = static_cast<Window*>(glfwGetWindowUserPointer(glfwWin));
    if (win) {
        win->width_ = width;
        win->height_ = height;
        if (win->resizeCb_) win->resizeCb_(width, height);
    }
}

} // namespace verve::platform
