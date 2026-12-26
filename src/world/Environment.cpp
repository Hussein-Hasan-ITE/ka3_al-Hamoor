// OWNER: P3. Placeholder: blue background + blue fog. Replace with the real effect.
#include "world/Environment.h"
#include "core/GL.h"

void Environment::init() {}

void Environment::update(float) {}

void Environment::apply() const {
    const GLfloat water[] = {0.05f, 0.25f, 0.40f, 1.0f};
    glClearColor(water[0], water[1], water[2], water[3]);

    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_EXP2);
    glFogfv(GL_FOG_COLOR, water);
    glFogf(GL_FOG_DENSITY, 0.008f);
}

void Environment::drawTransparent() const {}
