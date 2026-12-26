// OWNER: P1 (Core).
#include "core/Camera.h"
#include "core/CameraTarget.h"
#include "core/GL.h"
#include "core/Input.h"

#include <algorithm>
#include <cmath>

namespace {
glm::vec3 directionFromAngles(float yawDeg, float pitchDeg) {
    float yaw = glm::radians(yawDeg);
    float pitch = glm::radians(pitchDeg);
    return glm::normalize(glm::vec3(std::cos(pitch) * std::cos(yaw),
                                    std::sin(pitch),
                                    std::cos(pitch) * std::sin(yaw)));
}
}

void Camera::setMode(CameraMode mode) {
    if (mode == CameraMode::Driver && !target_) return;   // nothing to sit in
    if (mode == CameraMode::Orbit && mode_ != CameraMode::Orbit) {
        // Start orbiting around the point the player is looking at on the floor.
        orbitCenter_ = glm::vec3(pos_.x, 0.0f, pos_.z) +
                       glm::vec3(forward().x, 0.0f, forward().z) * 15.0f;
    }
    mode_ = mode;
}

void Camera::update(float dt, const Input& in) {
    switch (mode_) {
        case CameraMode::FreeRoam: updateFreeRoam(dt, in); break;
        case CameraMode::Orbit:    updateOrbit(dt, in);    break;
        case CameraMode::Driver:
            if (target_) target_->drive(dt, in);
            else mode_ = CameraMode::FreeRoam;
            break;
    }
}

void Camera::updateFreeRoam(float dt, const Input& in) {
    if (in.cursorCaptured()) {
        glm::vec2 d = in.mouseDelta();
        yaw_ += d.x * mouseSensitivity;
        pitch_ -= d.y * mouseSensitivity;
        pitch_ = std::clamp(pitch_, -89.0f, 89.0f);
    }

    glm::vec3 fwd = directionFromAngles(yaw_, 0.0f);          // horizontal only
    glm::vec3 right = glm::normalize(glm::cross(fwd, glm::vec3(0, 1, 0)));

    glm::vec3 move(0.0f);
    if (in.isDown(GLFW_KEY_W)) move += fwd;
    if (in.isDown(GLFW_KEY_S)) move -= fwd;
    if (in.isDown(GLFW_KEY_D)) move += right;
    if (in.isDown(GLFW_KEY_A)) move -= right;
    if (in.isDown(GLFW_KEY_SPACE)) move.y += 1.0f;
    if (in.isDown(GLFW_KEY_LEFT_CONTROL)) move.y -= 1.0f;

    if (glm::length(move) > 0.0f) {
        float speed = moveSpeed * (in.isDown(GLFW_KEY_LEFT_SHIFT) ? 3.0f : 1.0f);
        pos_ += glm::normalize(move) * speed * dt;
    }
}

void Camera::updateOrbit(float dt, const Input& in) {
    glm::vec2 d = in.mouseDelta();
    if (in.cursorCaptured() || in.mouseDown(GLFW_MOUSE_BUTTON_LEFT)) {
        orbitYaw_ += d.x * mouseSensitivity;
        orbitPitch_ += d.y * mouseSensitivity;
        orbitPitch_ = std::clamp(orbitPitch_, 5.0f, 89.0f);
    }

    orbitDistance_ -= in.scrollDelta() * 4.0f;
    orbitDistance_ = std::clamp(orbitDistance_, 5.0f, 250.0f);

    // Pan the orbit center on the floor plane with WASD.
    glm::vec3 toCenter = -directionFromAngles(orbitYaw_, 0.0f);
    glm::vec3 right = glm::normalize(glm::cross(toCenter, glm::vec3(0, 1, 0)));
    float pan = orbitDistance_ * 0.8f * dt;
    if (in.isDown(GLFW_KEY_W)) orbitCenter_ += toCenter * pan;
    if (in.isDown(GLFW_KEY_S)) orbitCenter_ -= toCenter * pan;
    if (in.isDown(GLFW_KEY_D)) orbitCenter_ += right * pan;
    if (in.isDown(GLFW_KEY_A)) orbitCenter_ -= right * pan;
}

glm::vec3 Camera::position() const {
    switch (mode_) {
        case CameraMode::Orbit:
            return orbitCenter_ + directionFromAngles(orbitYaw_, orbitPitch_) * orbitDistance_;
        case CameraMode::Driver:
            if (target_) return target_->seatPosition();
            return pos_;
        default:
            return pos_;
    }
}

glm::vec3 Camera::forward() const {
    switch (mode_) {
        case CameraMode::Orbit:
            return glm::normalize(orbitCenter_ - position());
        case CameraMode::Driver:
            if (target_) {
                float h = glm::radians(target_->headingDegrees());
                return glm::vec3(-std::sin(h), 0.0f, -std::cos(h));
            }
            return directionFromAngles(yaw_, pitch_);
        default:
            return directionFromAngles(yaw_, pitch_);
    }
}

void Camera::apply() const {
    glm::vec3 eye = position();
    glm::vec3 at = eye + forward();
    gluLookAt(eye.x, eye.y, eye.z, at.x, at.y, at.z, 0.0, 1.0, 0.0);
}
