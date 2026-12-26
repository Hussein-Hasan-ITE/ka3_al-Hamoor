// OWNER: P1 (Core).
#include "core/DebugDraw.h"
#include "core/GL.h"

namespace DebugDraw {

void axes(float length) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_FOG);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
        glColor3f(1, 0, 0); glVertex3f(-length, 0.02f, 0); glVertex3f(length, 0.02f, 0);   // X
        glColor3f(0, 0, 1); glVertex3f(0, 0.02f, -length); glVertex3f(0, 0.02f, length);   // Z
        glColor3f(0, 1, 0); glVertex3f(0, 0, 0);           glVertex3f(0, length * 0.2f, 0); // Y (short)
    glEnd();

    // Small markers on the positive ends so you can tell + from -.
    glPointSize(10.0f);
    glBegin(GL_POINTS);
        glColor3f(1, 0, 0); glVertex3f(length, 0.02f, 0);
        glColor3f(0, 0, 1); glVertex3f(0, 0.02f, length);
        glColor3f(0, 1, 0); glVertex3f(0, length * 0.2f, 0);
    glEnd();
    glPopAttrib();
}

void grid(float halfSize, float step) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glLineWidth(1.0f);
    glColor3f(0.35f, 0.45f, 0.55f);
    glBegin(GL_LINES);
    for (float v = -halfSize; v <= halfSize + 0.001f; v += step) {
        glVertex3f(v, 0.01f, -halfSize); glVertex3f(v, 0.01f, halfSize);
        glVertex3f(-halfSize, 0.01f, v); glVertex3f(halfSize, 0.01f, v);
    }
    glEnd();
    glPopAttrib();
}

void zoneOutline(float x, float z, float h, float r, float g, float b) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glLineWidth(2.0f);
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
        glVertex3f(x - h, 0.03f, z - h); glVertex3f(x + h, 0.03f, z - h);
        glVertex3f(x + h, 0.03f, z + h); glVertex3f(x - h, 0.03f, z + h);
    glEnd();
    glPopAttrib();
}

}  // namespace DebugDraw
