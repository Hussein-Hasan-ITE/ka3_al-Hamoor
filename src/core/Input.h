// OWNER: P1 (Core). Others: use it, don't edit it.
// Read-only view of the keyboard and mouse for the current frame.
#pragma once

#include "core/GL.h"
#include <glm/glm.hpp>
#include <array>

class Input {
public:
    void attach(GLFWwindow* window);
    void beginFrame();                       // called by App once per frame

    bool isDown(int key) const;              // held this frame   (e.g. GLFW_KEY_W)
    bool wasPressed(int key) const;          // went down this frame (one-shot)
    bool mouseDown(int button) const;        // GLFW_MOUSE_BUTTON_LEFT, ...
    glm::vec2 mouseDelta() const { return mouseDelta_; }
    float scrollDelta() const { return scroll_; }

    void setCursorCaptured(bool captured);
    bool cursorCaptured() const { return captured_; }

private:
    static void scrollCallback(GLFWwindow* window, double xoff, double yoff);

    GLFWwindow* window_ = nullptr;
    std::array<bool, GLFW_KEY_LAST + 1> current_{};
    std::array<bool, GLFW_KEY_LAST + 1> previous_{};
    double lastX_ = 0.0, lastY_ = 0.0;
    bool firstMouse_ = true;
    glm::vec2 mouseDelta_{0.0f};
    float scroll_ = 0.0f;
    float scrollAccum_ = 0.0f;
    bool captured_ = false;
};
