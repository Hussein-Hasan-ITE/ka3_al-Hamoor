// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#pragma once
#include "core/Collision.h"
#include "zones/zone1/Door.h"
#include "zones/zone1/Lamp.h"
#include <glm/glm.hpp>
#include <vector>

namespace zone1 {
class PineappleHouse {
public:
    void init();
    void update(float dt) { door_.update(dt); }
    void draw() const;
    void drawGlass() const;
    void colliders(std::vector<AABB>& out) const;   // zone coordinates
    void interact(const glm::vec3& playerPos);
private:
    void buildShell() const;
    void buildLeaves() const;
    void buildFurniture() const;

    const glm::vec3 pos_{-12.0f, 0.0f, -4.9f};
    Door door_;
    Lamp lamp_;
    unsigned int list_ = 0, skin_ = 0, wood_ = 0;
};
}
