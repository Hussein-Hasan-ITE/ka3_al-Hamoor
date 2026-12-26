// OWNER: P1 (Core). Others: use it, don't edit it.
// Simple axis-aligned boxes. Zones report their walls/objects as AABBs
// in LOCAL coordinates; the App converts them to world coordinates.
#pragma once

#include <glm/glm.hpp>
#include <vector>

struct AABB {
    glm::vec3 min;
    glm::vec3 max;

    static AABB fromCenter(const glm::vec3& center, const glm::vec3& size) {
        return {center - size * 0.5f, center + size * 0.5f};
    }
    AABB offset(const glm::vec3& by) const { return {min + by, max + by}; }
};

class CollisionWorld {
public:
    void clear() { boxes_.clear(); }
    void add(const AABB& box) { boxes_.push_back(box); }

    // Moves a sphere of the given radius from 'from' towards 'to' and
    // slides along walls instead of passing through them.
    glm::vec3 resolve(const glm::vec3& from, const glm::vec3& to, float radius) const;

    bool hits(const glm::vec3& point, float radius) const;
    void debugDraw() const;     // red wireframe boxes (F3)

private:
    std::vector<AABB> boxes_;
};
