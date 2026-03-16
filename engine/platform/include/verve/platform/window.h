#pragma once
#include <verve/core/math.h>
#include <string>
#include <functional>

struct GLFWwindow;

namespace verve::platform {

struct WindowConfig {
    std::string title = "Verve Engine";
    int width  = 1280;
    int height = 720;
    bool vsync = true;
    bool resizable = true;
    int glMajor = 4;
    int glMinor = 1;
};

class Window {
public:
    Window() = default;
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool init(const WindowConfig& config = {});
    void shutdown();

    bool shouldClose() const;
    void pollEvents();
    void swapBuffers();

    int width() const { return width_; }
    int height() const { return height_; }
    float aspectRatio() const { return static_cast<float>(width_) / static_cast<float>(height_); }

    GLFWwindow* handle() const { return window_; }

    // Resize callback
    using ResizeCallback = std::function<void(int, int)>;
    void setResizeCallback(ResizeCallback cb) { resizeCb_ = cb; }

private:
    GLFWwindow* window_ = nullptr;
    int width_ = 0;
    int height_ = 0;
    ResizeCallback resizeCb_;

    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);
};

} // namespace verve::platform
