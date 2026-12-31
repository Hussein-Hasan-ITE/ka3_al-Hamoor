// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#include "zones/zone1/Door.h"
#include "core/GL.h"
#include "core/Shapes.h"
#include <algorithm>

namespace zone1 {
void Door::update(float dt) {
    float target = open_ ? 100.0f : 0.0f;
    float step = 120.0f * dt;   // degrees per second
    angle_ += std::clamp(target - angle_, -step, step);
}

void Door::draw() const {
    glPushMatrix();
    glTranslatef(-0.97f, 0.0f, 0.0f);          // move to the hinge
    glRotatef(-angle_, 0.0f, 1.0f, 0.0f);      // swing outwards
    glTranslatef(0.97f, 1.25f, 0.0f);
    glColor3f(0.45f, 0.55f, 0.62f);
    Shapes::box(1.94f, 2.5f, 0.15f);
    glColor3f(0.2f, 0.25f, 0.3f);
    glTranslatef(0.65f, 0.0f, 0.15f);
    Shapes::sphere(0.1f, 10, 8);               // handle
    glPopMatrix();
}
}
