// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#include "zones/zone1/Lamp.h"
#include "core/GL.h"
#include "core/Shapes.h"

namespace zone1 {
void Lamp::begin() const {
    if (!on_) return;
    const GLfloat pos[] = {0.0f, y_ - 0.3f, 0.0f, 1.0f};   // w = 1: point light
    const GLfloat warm[] = {1.0f, 0.8f, 0.5f, 1.0f};
    glLightfv(GL_LIGHT1, GL_POSITION, pos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, warm);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.08f);
    glEnable(GL_LIGHT1);
}

void Lamp::end() const { glDisable(GL_LIGHT1); }

void Lamp::draw() const {
    glColor3f(0.2f, 0.2f, 0.2f);                       // cable
    glPushMatrix();
    glTranslatef(0.0f, y_, 0.0f);
    Shapes::cylinder(0.04f, 9.0f - y_, 8);
    glPopMatrix();

    const GLfloat glow[] = {0.9f, 0.7f, 0.2f, 1.0f};
    const GLfloat none[] = {0.0f, 0.0f, 0.0f, 1.0f};
    if (on_) glMaterialfv(GL_FRONT, GL_EMISSION, glow);
    glColor3f(0.9f, 0.9f, 0.7f);
    glPushMatrix();
    glTranslatef(0.0f, y_, 0.0f);
    Shapes::sphere(0.3f, 16, 10);
    glPopMatrix();
    glMaterialfv(GL_FRONT, GL_EMISSION, none);
}
}
