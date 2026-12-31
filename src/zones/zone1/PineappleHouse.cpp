// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#include "zones/zone1/PineappleHouse.h"
#include "core/GL.h"
#include "core/Shapes.h"
#include "zones/zone1/Textures.h"
#include <cmath>
#include <initializer_list>

namespace zone1 {
namespace {
constexpr float kPi = 3.14159265f;
constexpr int kSides = 32;         // wall segments around the house
constexpr int kRows = 20;          // 0.5 m each, total height 10 m
constexpr float kRadius = 5.0f;
constexpr float kDoorZ = 4.9f;

// Straight up to 3 m (so the door fits), then rounds off like a pineapple.
float radiusAt(float y) {
    if (y <= 3.0f) return kRadius;
    float t = (y - 3.0f) / 7.6f;
    return kRadius * std::sqrt(1.0f - t * t);      // rounded top
}
// Segment 0 starts at the front (+Z).
void point(float r, float side, float y) {
    float a = side * 2.0f * kPi / kSides;
    glVertex3f(r * std::sin(a), y, r * std::cos(a));
}
void normal(float side, float sign) {
    float a = side * 2.0f * kPi / kSides;
    glNormal3f(sign * std::sin(a), 0.0f, sign * std::cos(a));
}
bool isDoor(int side, int row) { return (side == 0 || side == kSides - 1) && row < 5; }
bool isWindow(int side, int row) {
    return (side == 7 || side == 8 || side == 23 || side == 24) && row >= 3 && row < 6;
}
// One wall quad. sign = 1 faces outside, -1 faces inside.
void wallQuad(int side, int row, float inset, float sign) {
    float y0 = row * 0.5f, y1 = y0 + 0.5f;
    float r0 = radiusAt(y0) - inset, r1 = radiusAt(y1) - inset;
    glBegin(GL_QUADS);
    float u0 = side * 0.5f, u1 = u0 + 0.5f;       // 16 diamonds around
    glTexCoord2f(u0, y0 * 0.8f);
    normal(side, sign);     point(r0, side, y0);
    glTexCoord2f(u1, y0 * 0.8f);
    normal(side + 1, sign); point(r0, side + 1, y0);
    glTexCoord2f(u1, y1 * 0.8f);
    normal(side + 1, sign); point(r1, side + 1, y1);
    glTexCoord2f(u0, y1 * 0.8f);
    normal(side, sign);     point(r1, side, y1);
    glEnd();
}
}

void PineappleHouse::buildShell() const {
    // textures are members, created in init() before the display list
    for (int row = 0; row < kRows; ++row) {
        for (int side = 0; side < kSides; ++side) {
            if (isDoor(side, row) || isWindow(side, row)) continue;
            glColor3f(1.0f, 0.66f, 0.10f);
            glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, skin_);
            wallQuad(side, row, 0.0f, 1.0f);
            glDisable(GL_TEXTURE_2D);
            glColor3f(0.55f, 0.75f, 0.80f);        // inside paint
            wallQuad(side, row, 0.15f, -1.0f);
        }
    }
    // roof
    glColor3f(0.85f, 0.55f, 0.08f);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(0, 10.3f, 0);
    for (int side = 0; side <= kSides; ++side) point(radiusAt(10.0f), side, 10.0f);
    glEnd();
}

// Crisscross skin lines, round window frames and a crown of leaves.
void PineappleHouse::buildLeaves() const {
    glLineWidth(4.0f);                             // saved inside the display list
    glColor3f(0.62f, 0.30f, 0.02f);
    glNormal3f(0.0f, 0.6f, 0.8f);
    glBegin(GL_LINES);
    for (int k = 0; k < 14; ++k)
        for (float dir : {-1.0f, 1.0f})
            for (int i = 0; i < 40; ++i) {
                float y0 = i * 0.25f, y1 = y0 + 0.25f;
                float s0 = std::fmod(k * kSides / 14.0f + dir * y0 * 1.6f + 64.0f, float(kSides));
                bool door = (s0 < 2.0f || s0 > kSides - 2.0f) && y0 < 2.75f;
                bool window = (std::fabs(s0 - 8.0f) < 2.5f || std::fabs(s0 - 24.0f) < 2.5f)
                              && y0 > 0.75f && y0 < 3.75f;
                if (door || window) continue;
                point(radiusAt(y0) + 0.04f, s0, y0);
                point(radiusAt(y1) + 0.04f, s0 + dir * 0.4f, y1);
            }
    glEnd();

    for (float x : {-5.05f, 5.05f})                // round window frames
        for (int i = 0; i < 24; ++i) {
            float a = i * 2.0f * kPi / 24;
            glColor3f(0.25f, 0.45f, 0.75f);
            glPushMatrix();
            glTranslatef(x, 2.25f + 1.3f * std::sin(a), 1.3f * std::cos(a));
            Shapes::sphere(0.22f, 10, 8);
            glPopMatrix();
        }

    for (int i = 0; i < 30; ++i) {                 // three rings of leaves
        int ring = i / 10;
        float length = 2.6f + ring * 0.9f;
        glColor3f(0.10f + ring * 0.05f, 0.55f + ring * 0.1f, 0.15f);
        glPushMatrix();
        glTranslatef(0.0f, 10.0f + ring * 0.4f, 0.0f);
        glRotatef(i * 36.0f + ring * 12.0f, 0, 1, 0);
        glRotatef(55.0f - ring * 22.0f, 1, 0, 0);  // lean outwards
        glBegin(GL_TRIANGLES);
        glNormal3f(0, 0, 1);
        glVertex3f(-0.55f, 0, 0.3f); glVertex3f(0.55f, 0, 0.3f); glVertex3f(0, length, 0.6f);
        glEnd();
        glPopMatrix();
    }
    glColor3f(0.2f, 0.2f, 0.2f);                   // lamp cable up to the roof
    glPushMatrix();
    glTranslatef(0.0f, 9.0f, 0.0f);
    Shapes::cylinder(0.04f, 1.3f, 8);
    glPopMatrix();
}

void PineappleHouse::buildFurniture() const {
    glColor3f(0.55f, 0.35f, 0.18f);                // floor
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(0, 0.03f, 0);
    for (int side = 0; side <= kSides; ++side) point(kRadius, side, 0.03f);
    glEnd();

    auto part = [](float x, float y, float z, float w, float h, float d) {
        glPushMatrix();
        glTranslatef(x, y, z);
        Shapes::box(w, h, d);
        glPopMatrix();
    };
    // bed
    glColor3f(0.4f, 0.25f, 0.12f); part(-2.6f, 0.3f, -2.0f, 1.8f, 0.6f, 3.0f);
    glColor3f(0.3f, 0.5f, 0.9f);   part(-2.6f, 0.7f, -1.7f, 1.7f, 0.2f, 2.3f);
    glColor3f(1.0f, 1.0f, 1.0f);   part(-2.6f, 0.75f, -3.2f, 1.2f, 0.25f, 0.5f);
    // table
    glColor3f(0.75f, 0.5f, 0.25f);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, wood_);
    part(2.3f, 0.9f, -1.5f, 1.8f, 0.12f, 1.2f);
    glDisable(GL_TEXTURE_2D);
    for (float x : {1.5f, 3.1f})
        for (float z : {-2.0f, -1.0f}) part(x, 0.45f, z, 0.12f, 0.9f, 0.12f);
    // chair
    glColor3f(0.8f, 0.2f, 0.2f);
    part(2.3f, 0.5f, -0.2f, 0.7f, 0.1f, 0.7f);
    part(2.3f, 1.0f, 0.1f, 0.7f, 0.9f, 0.1f);
    part(2.3f, 0.25f, -0.2f, 0.15f, 0.5f, 0.15f);
}

void PineappleHouse::init() {
    skin_ = makeTexture(Pattern::Pineapple);
    wood_ = makeTexture(Pattern::Wood);
    list_ = glGenLists(1);
    glNewList(list_, GL_COMPILE);
    buildShell();
    buildLeaves();
    buildFurniture();
    glEndList();
}

void PineappleHouse::draw() const {
    glPushMatrix();
    glTranslatef(pos_.x, pos_.y, pos_.z);
    lamp_.begin();
    glCallList(list_);
    lamp_.draw();
    glTranslatef(0.0f, 0.0f, kDoorZ);
    door_.draw();
    lamp_.end();
    glPopMatrix();
}

void PineappleHouse::drawGlass() const {
    glPushMatrix();
    glTranslatef(pos_.x, pos_.y, pos_.z);
    glColor4f(0.6f, 0.9f, 1.0f, 0.3f);
    for (int row = 3; row < 6; ++row)
        for (int side : {7, 8, 23, 24}) wallQuad(side, row, 0.07f, 1.0f);
    glPopMatrix();
}

void PineappleHouse::colliders(std::vector<AABB>& out) const {
    // Ring of small boxes, leaving a gap at the front for the doorway.
    for (int i = 2; i <= kSides - 2; ++i) {
        float a = i * 2.0f * kPi / kSides;
        glm::vec3 c(kRadius * std::sin(a), 4.5f, kRadius * std::cos(a));
        out.push_back(AABB::fromCenter(pos_ + c, {0.9f, 9.0f, 0.9f}));
    }
    // wall above the door
    out.push_back(AABB::fromCenter(pos_ + glm::vec3(0, 5.75f, kDoorZ), {3.0f, 6.5f, 0.5f}));
    if (door_.closed())
        out.push_back(AABB::fromCenter(pos_ + glm::vec3(0, 1.25f, kDoorZ), {3.0f, 2.5f, 0.3f}));
    // furniture
    out.push_back(AABB::fromCenter(pos_ + glm::vec3(-2.6f, 0.4f, -2.0f), {1.8f, 0.8f, 3.0f}));
    out.push_back(AABB::fromCenter(pos_ + glm::vec3(2.3f, 0.5f, -1.5f), {1.8f, 1.0f, 1.2f}));
}

void PineappleHouse::interact(const glm::vec3& p) {
    float dx = p.x - pos_.x, dz = p.z - pos_.z;
    if (std::hypot(dx, dz - kDoorZ) < 3.0f) door_.toggle();
    else if (std::hypot(dx, dz) < kRadius) lamp_.toggle();
}
}
