#include <verve/platform/input.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <cstring>

namespace verve::platform {

static void scrollCallback(GLFWwindow* window, double /*xoffset*/, double yoffset) {
    auto* input = static_cast<InputManager*>(glfwGetWindowUserPointer(window));
    // Note: window user pointer is shared with Window class.
    // We store InputManager pointer via a static — see init().
}

// We use a file-scope pointer so the GLFW scroll callback can reach InputManager.
static InputManager* s_instance = nullptr;

static void glfwScrollCb(GLFWwindow* /*window*/, double /*xoffset*/, double yoffset) {
    if (s_instance) s_instance->onScroll(static_cast<float>(yoffset));
}

void InputManager::init(GLFWwindow* window) {
    window_ = window;
    s_instance = this;
    glfwSetScrollCallback(window_, glfwScrollCb);

    std::memset(keys_, 0, sizeof(keys_));
    std::memset(prevKeys_, 0, sizeof(prevKeys_));
    std::memset(buttons_, 0, sizeof(buttons_));
    std::memset(prevButtons_, 0, sizeof(prevButtons_));

    double mx, my;
    glfwGetCursorPos(window_, &mx, &my);
    mousePos_ = {static_cast<float>(mx), static_cast<float>(my)};
    prevMousePos_ = mousePos_;
}

void InputManager::update() {
    // Save previous state
    std::memcpy(prevKeys_, keys_, sizeof(keys_));
    std::memcpy(prevButtons_, buttons_, sizeof(buttons_));
    prevMousePos_ = mousePos_;
    scroll_ = 0.0f;

    // Poll current key states
    for (int i = 0; i < MAX_KEYS; ++i)
        keys_[i] = (glfwGetKey(window_, i) == GLFW_PRESS);

    // Poll mouse buttons
    for (int i = 0; i < MAX_BUTTONS; ++i)
        buttons_[i] = (glfwGetMouseButton(window_, i) == GLFW_PRESS);

    // Poll mouse position
    double mx, my;
    glfwGetCursorPos(window_, &mx, &my);
    mousePos_ = {static_cast<float>(mx), static_cast<float>(my)};
}

bool InputManager::isKeyDown(Key key) const {
    int k = static_cast<int>(key);
    return (k >= 0 && k < MAX_KEYS) && keys_[k];
}

bool InputManager::isKeyPressed(Key key) const {
    int k = static_cast<int>(key);
    return (k >= 0 && k < MAX_KEYS) && keys_[k] && !prevKeys_[k];
}

bool InputManager::isKeyReleased(Key key) const {
    int k = static_cast<int>(key);
    return (k >= 0 && k < MAX_KEYS) && !keys_[k] && prevKeys_[k];
}

bool InputManager::isMouseDown(MouseButton btn) const {
    int b = static_cast<int>(btn);
    return (b >= 0 && b < MAX_BUTTONS) && buttons_[b];
}

bool InputManager::isMousePressed(MouseButton btn) const {
    int b = static_cast<int>(btn);
    return (b >= 0 && b < MAX_BUTTONS) && buttons_[b] && !prevButtons_[b];
}

bool InputManager::isMouseReleased(MouseButton btn) const {
    int b = static_cast<int>(btn);
    return (b >= 0 && b < MAX_BUTTONS) && !buttons_[b] && prevButtons_[b];
}

math::Vec2 InputManager::mousePosition() const { return mousePos_; }

math::Vec2 InputManager::mouseDelta() const {
    return mousePos_ - prevMousePos_;
}

float InputManager::scrollDelta() const { return scroll_; }

void InputManager::onScroll(float yoffset) { scroll_ += yoffset; }

} // namespace verve::platform
