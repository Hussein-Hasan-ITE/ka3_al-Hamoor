// OWNER: P1 (Core).
#include "core/Input.h"

void Input::attach(GLFWwindow* window) {
    window_ = window;
    glfwSetWindowUserPointer(window, this);
    glfwSetScrollCallback(window, scrollCallback);
}

void Input::scrollCallback(GLFWwindow* window, double, double yoff) {
    auto* self = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (self) self->scrollAccum_ += static_cast<float>(yoff);
}

void Input::beginFrame() {
    previous_ = current_;
    // GLFW key codes start at 32 (space); lower values are unused.
    for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST; ++key)
        current_[key] = glfwGetKey(window_, key) == GLFW_PRESS;

    double x, y;
    glfwGetCursorPos(window_, &x, &y);
    if (firstMouse_) { lastX_ = x; lastY_ = y; firstMouse_ = false; }
    mouseDelta_ = glm::vec2(static_cast<float>(x - lastX_), static_cast<float>(y - lastY_));
    lastX_ = x;
    lastY_ = y;

    scroll_ = scrollAccum_;
    scrollAccum_ = 0.0f;
}

bool Input::isDown(int key) const {
    return key >= 0 && key <= GLFW_KEY_LAST && current_[key];
}

bool Input::wasPressed(int key) const {
    return key >= 0 && key <= GLFW_KEY_LAST && current_[key] && !previous_[key];
}

bool Input::mouseDown(int button) const {
    return glfwGetMouseButton(window_, button) == GLFW_PRESS;
}

void Input::setCursorCaptured(bool captured) {
    captured_ = captured;
    glfwSetInputMode(window_, GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    firstMouse_ = true;   // avoid a jump when the cursor mode changes
}
