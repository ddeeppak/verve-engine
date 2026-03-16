#pragma once
#include <verve/core/math.h>

struct GLFWwindow;

namespace verve::platform {

// Key codes (mirrors GLFW, but engine-owned so we don't leak GLFW into user code)
enum class Key : int {
    Unknown = -1,
    Space = 32,
    Apostrophe = 39,
    Comma = 44, Minus, Period, Slash,
    Num0 = 48, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,
    Semicolon = 59, Equal = 61,
    A = 65, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
    LeftBracket = 91, Backslash, RightBracket, GraveAccent = 96,
    Escape = 256, Enter, Tab, Backspace, Insert, Delete,
    Right, Left, Down, Up,
    PageUp, PageDown, Home, End,
    CapsLock = 280, ScrollLock, NumLock, PrintScreen, Pause,
    F1 = 290, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
    LeftShift = 340, LeftControl, LeftAlt, LeftSuper,
    RightShift, RightControl, RightAlt, RightSuper,
    Menu = 348
};

enum class MouseButton : int {
    Left = 0, Right = 1, Middle = 2
};

class InputManager {
public:
    void init(GLFWwindow* window);
    void update(); // Call once per frame before processing

    // Keyboard
    bool isKeyDown(Key key) const;
    bool isKeyPressed(Key key) const;  // Just pressed this frame
    bool isKeyReleased(Key key) const; // Just released this frame

    // Mouse
    bool isMouseDown(MouseButton btn) const;
    bool isMousePressed(MouseButton btn) const;
    bool isMouseReleased(MouseButton btn) const;
    math::Vec2 mousePosition() const;
    math::Vec2 mouseDelta() const;
    float scrollDelta() const;

    // Internal — called by GLFW callbacks
    void onScroll(float yoffset);

private:
    static constexpr int MAX_KEYS = 512;
    static constexpr int MAX_BUTTONS = 8;

    GLFWwindow* window_ = nullptr;

    bool keys_[MAX_KEYS] = {};
    bool prevKeys_[MAX_KEYS] = {};
    bool buttons_[MAX_BUTTONS] = {};
    bool prevButtons_[MAX_BUTTONS] = {};

    math::Vec2 mousePos_{};
    math::Vec2 prevMousePos_{};
    float scroll_ = 0.0f;
};

} // namespace verve::platform
