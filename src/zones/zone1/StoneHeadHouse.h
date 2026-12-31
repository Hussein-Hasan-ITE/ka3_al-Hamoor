// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#pragma once
#include "core/Collision.h"
#include "zones/zone1/Door.h"
#include "zones/zone1/Lamp.h"
#include <glm/glm.hpp>
#include <vector>

namespace zone1 {
// Two-storey stone head house with stairs and a mirror upstairs.
class StoneHeadHouse {
public:
    void init();
    void update(float dt) { door_.update(dt); }
    void draw() const;
    void drawGlass() const;
    void colliders(std::vector<AABB>& out) const;
    void interact(const glm::vec3& playerPos);
private:
    struct Part { glm::vec3 center, size, color; bool solid; };
    void add(float x0, float x1, float y0, float y1, float z0, float z1,
             const glm::vec3& color, bool solid = true);
    void drawMirror() const;

    const glm::vec3 pos_{0.0f, 0.0f, -3.5f};
    std::vector<Part> parts_;   // used for both drawing and collision
    Door door_;
    Lamp lamp_{8.0f};
    unsigned int list_ = 0;
};
}
