// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#pragma once
#include "core/Collision.h"

namespace zone1 {
// Hinged door. (0,0,0) is the middle of the doorway on the floor, door faces +Z.
class Door {
public:
    void update(float dt);
    void draw() const;
    void toggle() { open_ = !open_; }
    bool closed() const { return !open_ && angle_ < 1.0f; }
private:
    bool open_ = false;
    float angle_ = 0.0f;
};
}
