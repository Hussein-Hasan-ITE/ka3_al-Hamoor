// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#include "zones/zone1/RockHouse.h"
#include "core/GL.h"
#include "core/Shapes.h"
#include "zones/zone1/Textures.h"
#include <algorithm>
#include <cmath>

namespace zone1 {
namespace {
constexpr float kPi = 3.14159265f;
constexpr float kRadius = 4.0f;

void domeVertex(int i, int j, float r, float sign) {
    float a = i * 2.0f * kPi / 24, b = j * 0.5f * kPi / 8;
    float x = std::cos(b) * std::sin(a), y = std::sin(b), z = std::cos(b) * std::cos(a);
    glTexCoord2f(i / 4.0f, j / 4.0f);
    glNormal3f(sign * x, sign * y, sign * z);
    glVertex3f(r * x, r * y, r * z);
}
void dome(float r, float sign) {
    for (int j = 0; j < 8; ++j) {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 24; ++i) {
            domeVertex(i, j, r, sign);
            domeVertex(i, j + 1, r, sign);
        }
        glEnd();
    }
}
}

void RockHouse::init() {
    GLuint rock = makeTexture(Pattern::Rock);
    GLuint wood = makeTexture(Pattern::Wood);
    dome_ = glGenLists(2);
    room_ = dome_ + 1;

    glNewList(dome_, GL_COMPILE);
    glColor3f(0.55f, 0.35f, 0.28f);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, rock);
    dome(kRadius, 1.0f);
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.35f, 0.22f, 0.18f);
    dome(kRadius - 0.15f, -1.0f);
    glEndList();

    glNewList(room_, GL_COMPILE);
    glPushMatrix();                               // sand floor
    glColor3f(0.85f, 0.72f, 0.45f);
    glTranslatef(0.0f, 0.05f, 0.0f);
    Shapes::cylinder(kRadius - 0.3f, 0.02f, 24);
    glPopMatrix();
    glPushMatrix();                               // sand bed
    glColor3f(0.95f, 0.85f, 0.55f);
    glTranslatef(-1.5f, 0.3f, -0.8f);
    Shapes::box(1.4f, 0.5f, 2.4f);
    glPopMatrix();
    glPushMatrix();                               // stone table
    glColor3f(0.75f, 0.5f, 0.25f);                // wooden table
    glTranslatef(1.4f, 0.0f, -0.8f);
    Shapes::cylinder(0.25f, 0.8f, 16);
    glTranslatef(0.0f, 0.8f, 0.0f);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, wood);
    Shapes::cylinder(0.9f, 0.1f, 20);
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
    glEndList();
}

void RockHouse::drawVane() const {
    glPushMatrix();
    glTranslatef(0.0f, kRadius - 0.1f, 0.0f);
    glColor3f(0.3f, 0.3f, 0.3f);
    Shapes::cylinder(0.08f, 1.5f, 8);                  // pole
    glTranslatef(0.0f, 1.5f, 0.0f);
    // quarter turn and back, then a quarter turn the other way
    glRotatef(90.0f * std::sin(time_), 0.0f, 1.0f, 0.0f);
    glColor3f(1.0f, 0.85f, 0.05f);
    Shapes::box(2.0f, 0.12f, 0.12f);                   // shaft
    glBegin(GL_TRIANGLES);                             // head and tail
    glNormal3f(0, 0, 1);
    glVertex3f(1.5f, 0, 0); glVertex3f(0.9f, 0.4f, 0); glVertex3f(0.9f, -0.4f, 0);
    glVertex3f(-0.7f, 0, 0); glVertex3f(-1.3f, 0.4f, 0); glVertex3f(-1.3f, -0.4f, 0);
    glEnd();
    glPopMatrix();
}

void RockHouse::update(float dt) {
    time_ += dt;
    float target = open_ ? 70.0f : 0.0f;
    float step = 45.0f * dt;
    angle_ += std::clamp(target - angle_, -step, step);
}

void RockHouse::draw() const {
    glPushMatrix();
    glTranslatef(pos_.x, pos_.y, pos_.z);
    glCallList(room_);
    glTranslatef(0.0f, 0.0f, -kRadius);           // hinge at the back
    glRotatef(-angle_, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, kRadius);
    glCallList(dome_);
    drawVane();
    glPopMatrix();
}

void RockHouse::colliders(std::vector<AABB>& out) const {
    if (angle_ < 45.0f) {                         // closed: solid rock
        out.push_back(AABB::fromCenter(pos_ + glm::vec3(0, 2.0f, 0), {6.5f, 4.0f, 6.5f}));
    } else {
        out.push_back(AABB::fromCenter(pos_ + glm::vec3(-1.5f, 0.3f, -0.8f), {1.4f, 0.6f, 2.4f}));
        out.push_back(AABB::fromCenter(pos_ + glm::vec3(1.4f, 0.5f, -0.8f), {1.8f, 1.0f, 1.8f}));
    }
}

void RockHouse::interact(const glm::vec3& p) {
    if (std::hypot(p.x - pos_.x, p.z - pos_.z) < 7.0f) open_ = !open_;
}
}
