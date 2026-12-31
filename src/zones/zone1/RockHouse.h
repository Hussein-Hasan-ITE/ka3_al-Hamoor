// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#pragma once
#include "core/Collision.h"
#include <glm/glm.hpp>
#include <vector>

namespace zone1 {
// A rock dome that lifts like a lid, with a small room under it.
class RockHouse {
public:
    void init();
    void update(float dt);
    void draw() const;
    void colliders(std::vector<AABB>& out) const;
    void interact(const glm::vec3& playerPos);
private:
    const glm::vec3 pos_{11.0f, 0.0f, -4.0f};
    bool open_ = false;
    float angle_ = 0.0f;
    float time_ = 0.0f;       // drives the weather vane
    void drawVane() const;
    unsigned int dome_ = 0, room_ = 0;
};
}
