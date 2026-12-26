// OWNER: P1 (Core). Others: implement it, don't edit it.
// Anything the player can "sit in" (boat, submarine) implements this.
// In Driver's Seat mode the camera sits at seatPosition() and the
// player's keys go to drive() instead of moving the camera.
#pragma once

#include <glm/glm.hpp>

class Input;

class CameraTarget {
public:
    virtual ~CameraTarget() = default;
    virtual glm::vec3 seatPosition() const = 0;    // WORLD coordinates
    virtual float headingDegrees() const = 0;      // 0 = looking along -Z, positive = turn left
    virtual void drive(float dt, const Input& in) = 0;
};
