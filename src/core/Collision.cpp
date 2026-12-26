// OWNER: P1 (Core).
#include "core/Collision.h"
#include "core/GL.h"

bool CollisionWorld::hits(const glm::vec3& p, float r) const {
    for (const AABB& b : boxes_) {
        if (p.x > b.min.x - r && p.x < b.max.x + r &&
            p.y > b.min.y - r && p.y < b.max.y + r &&
            p.z > b.min.z - r && p.z < b.max.z + r)
            return true;
    }
    return false;
}

glm::vec3 CollisionWorld::resolve(const glm::vec3& from, const glm::vec3& to, float radius) const {
    // Try each axis separately; keep the movement on axes that stay free.
    glm::vec3 result = from;
    for (int axis = 0; axis < 3; ++axis) {
        glm::vec3 candidate = result;
        candidate[axis] = to[axis];
        if (!hits(candidate, radius)) result = candidate;
    }
    return result;
}

void CollisionWorld::debugDraw() const {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glColor3f(1.0f, 0.2f, 0.2f);
    glLineWidth(1.0f);
    for (const AABB& b : boxes_) {
        const glm::vec3& a = b.min;
        const glm::vec3& c = b.max;
        glBegin(GL_LINE_LOOP);  // bottom
            glVertex3f(a.x, a.y, a.z); glVertex3f(c.x, a.y, a.z);
            glVertex3f(c.x, a.y, c.z); glVertex3f(a.x, a.y, c.z);
        glEnd();
        glBegin(GL_LINE_LOOP);  // top
            glVertex3f(a.x, c.y, a.z); glVertex3f(c.x, c.y, a.z);
            glVertex3f(c.x, c.y, c.z); glVertex3f(a.x, c.y, c.z);
        glEnd();
        glBegin(GL_LINES);      // verticals
            glVertex3f(a.x, a.y, a.z); glVertex3f(a.x, c.y, a.z);
            glVertex3f(c.x, a.y, a.z); glVertex3f(c.x, c.y, a.z);
            glVertex3f(c.x, a.y, c.z); glVertex3f(c.x, c.y, c.z);
            glVertex3f(a.x, a.y, c.z); glVertex3f(a.x, c.y, c.z);
        glEnd();
    }
    glPopAttrib();
}
