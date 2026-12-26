// OWNER: P2. Placeholder: one flat sand-colored square. Replace with real terrain.
#include "world/Seabed.h"
#include "core/GL.h"
#include "core/Shapes.h"

void Seabed::init() {
    displayList_ = glGenLists(1);
    glNewList(displayList_, GL_COMPILE);
        glColor3f(0.76f, 0.70f, 0.50f);   // sand
        Shapes::quadXZ(300.0f, 300.0f);
    glEndList();
}

void Seabed::draw() const {
    glCallList(displayList_);
}

float Seabed::heightAt(float, float) const {
    return 0.0f;
}
