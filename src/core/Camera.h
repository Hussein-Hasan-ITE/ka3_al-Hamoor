// OWNER: P1 (Core). Others: use it, don't edit it.
//
// Three modes, as required by the project:
//   FreeRoam - fly with WASD + mouse (Space up, Ctrl down, Shift faster)
//   Orbit    - circle around a point (mouse rotates, scroll zooms, WASD pans)
//   Driver   - sit in a CameraTarget (boat, submarine) and drive it
#pragma once

#include <glm/glm.hpp>

class Input;
class CameraTarget;

enum class CameraMode { FreeRoam, Orbit, Driver };

class Camera {
public:
    void update(float dt, const Input& in);
    void apply() const;                 // loads the view matrix (gluLookAt)

    void setMode(CameraMode mode);
    CameraMode mode() const { return mode_; }

    void setDriverTarget(CameraTarget* target) { target_ = target; }
    CameraTarget* driverTarget() const { return target_; }

    glm::vec3 position() const;         // eye position in world coordinates
    glm::vec3 forward() const;          // unit look direction
    void setPosition(const glm::vec3& p) { pos_ = p; }

    float moveSpeed = 8.0f;             // units (meters) per second
    float mouseSensitivity = 0.12f;     // degrees per pixel

private:
    void updateFreeRoam(float dt, const Input& in);
    void updateOrbit(float dt, const Input& in);

    CameraMode mode_ = CameraMode::FreeRoam;

    // Free roam
    glm::vec3 pos_{0.0f, 4.0f, 30.0f};
    float yaw_ = -90.0f;                // -90 = looking along -Z
    float pitch_ = -10.0f;

    // Orbit
    glm::vec3 orbitCenter_{0.0f};
    float orbitDistance_ = 80.0f;
    float orbitYaw_ = 45.0f;
    float orbitPitch_ = 35.0f;

    // Driver
    CameraTarget* target_ = nullptr;
};
