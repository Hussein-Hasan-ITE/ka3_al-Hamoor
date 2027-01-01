// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#include "zones/zone1/StonePath.h"
#include "core/GL.h"
#include "core/Shapes.h"
#include <cmath>
#include <initializer_list>

namespace zone1 {
// Stones along a straight line, two side by side with small size changes.
void StonePath::lay(float x0, float z0, float x1, float z1) const {
    float dx = x1 - x0, dz = z1 - z0, length = std::hypot(dx, dz);
    float sx = -dz / length, sz = dx / length;          // sideways direction
    int count = static_cast<int>(length / 0.9f);
    for (int i = 0; i <= count; ++i) {
        float t = static_cast<float>(i) / count;
        for (int k : {-1, 1}) {
            float grey = 0.50f + ((i * 3 + k + 5) % 4) * 0.05f;
            glColor3f(grey, grey, grey + 0.05f);
            float shift = k * 0.5f + (i % 3 - 1) * 0.08f;
            glPushMatrix();
            glTranslatef(x0 + dx * t + sx * shift, 0.0f, z0 + dz * t + sz * shift);
            glRotatef((i * 23 + k * 11) % 60, 0, 1, 0);
            Shapes::cylinder(0.45f + (i % 2) * 0.05f, k > 0 ? 0.07f : 0.06f, 6);
            glPopMatrix();
        }
    }
}

void StonePath::init() {
    list_ = glGenLists(1);
    glNewList(list_, GL_COMPILE);
    lay(-20.0f, 6.0f, 19.0f, 6.0f);         // main road in front of the houses
    lay(-12.0f, 5.0f, -12.0f, 1.0f);        // to the pineapple
    lay(0.0f, 5.0f, 0.0f, 1.0f);            // to the stone head
    lay(11.0f, 5.0f, 11.0f, 1.0f);          // to the rock
    glEndList();
}

void StonePath::draw() const { glCallList(list_); }
}
