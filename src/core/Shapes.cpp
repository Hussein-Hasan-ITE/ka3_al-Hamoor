// OWNER: P1 (Core).
#include "core/Shapes.h"
#include "core/GL.h"

namespace {
GLUquadric* quadric() {
    static GLUquadric* q = nullptr;
    if (!q) {
        q = gluNewQuadric();
        gluQuadricNormals(q, GLU_SMOOTH);
        gluQuadricTexture(q, GL_TRUE);
    }
    return q;
}
}

namespace Shapes {

void box(float w, float h, float d) {
    float x = w * 0.5f, y = h * 0.5f, z = d * 0.5f;
    glBegin(GL_QUADS);
        // +Z (front)
        glNormal3f(0, 0, 1);
        glTexCoord2f(0, 0); glVertex3f(-x, -y,  z);
        glTexCoord2f(1, 0); glVertex3f( x, -y,  z);
        glTexCoord2f(1, 1); glVertex3f( x,  y,  z);
        glTexCoord2f(0, 1); glVertex3f(-x,  y,  z);
        // -Z (back)
        glNormal3f(0, 0, -1);
        glTexCoord2f(0, 0); glVertex3f( x, -y, -z);
        glTexCoord2f(1, 0); glVertex3f(-x, -y, -z);
        glTexCoord2f(1, 1); glVertex3f(-x,  y, -z);
        glTexCoord2f(0, 1); glVertex3f( x,  y, -z);
        // +X (right)
        glNormal3f(1, 0, 0);
        glTexCoord2f(0, 0); glVertex3f( x, -y,  z);
        glTexCoord2f(1, 0); glVertex3f( x, -y, -z);
        glTexCoord2f(1, 1); glVertex3f( x,  y, -z);
        glTexCoord2f(0, 1); glVertex3f( x,  y,  z);
        // -X (left)
        glNormal3f(-1, 0, 0);
        glTexCoord2f(0, 0); glVertex3f(-x, -y, -z);
        glTexCoord2f(1, 0); glVertex3f(-x, -y,  z);
        glTexCoord2f(1, 1); glVertex3f(-x,  y,  z);
        glTexCoord2f(0, 1); glVertex3f(-x,  y, -z);
        // +Y (top)
        glNormal3f(0, 1, 0);
        glTexCoord2f(0, 0); glVertex3f(-x,  y,  z);
        glTexCoord2f(1, 0); glVertex3f( x,  y,  z);
        glTexCoord2f(1, 1); glVertex3f( x,  y, -z);
        glTexCoord2f(0, 1); glVertex3f(-x,  y, -z);
        // -Y (bottom)
        glNormal3f(0, -1, 0);
        glTexCoord2f(0, 0); glVertex3f(-x, -y, -z);
        glTexCoord2f(1, 0); glVertex3f( x, -y, -z);
        glTexCoord2f(1, 1); glVertex3f( x, -y,  z);
        glTexCoord2f(0, 1); glVertex3f(-x, -y,  z);
    glEnd();
}

void cylinder(float radius, float height, int slices) {
    glPushMatrix();
    glRotatef(-90.0f, 1, 0, 0);                 // GLU cylinders point along +Z
    gluCylinder(quadric(), radius, radius, height, slices, 1);
    gluQuadricOrientation(quadric(), GLU_INSIDE);
    gluDisk(quadric(), 0.0, radius, slices, 1);  // bottom cap
    gluQuadricOrientation(quadric(), GLU_OUTSIDE);
    glTranslatef(0, 0, height);
    gluDisk(quadric(), 0.0, radius, slices, 1);  // top cap
    glPopMatrix();
}

void sphere(float radius, int slices, int stacks) {
    gluSphere(quadric(), radius, slices, stacks);
}

void quadXZ(float w, float d, float t) {
    float x = w * 0.5f, z = d * 0.5f;
    glBegin(GL_QUADS);
        glNormal3f(0, 1, 0);
        glTexCoord2f(0, 0); glVertex3f(-x, 0,  z);
        glTexCoord2f(t, 0); glVertex3f( x, 0,  z);
        glTexCoord2f(t, t); glVertex3f( x, 0, -z);
        glTexCoord2f(0, t); glVertex3f(-x, 0, -z);
    glEnd();
}

}  // namespace Shapes
