// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#include "zones/zone1/StoneHeadHouse.h"
#include "core/GL.h"
#include "core/Shapes.h"
#include "zones/zone1/Textures.h"
#include <cmath>
#include <initializer_list>

namespace zone1 {
namespace {
constexpr float kMirrorX = -3.15f;
// Box whose texture repeats every 2 m instead of stretching over each face.
void texturedBox(const glm::vec3& s) {
    const glm::vec3 h = s * 0.5f;
    for (int axis = 0; axis < 3; ++axis)
        for (float side : {-1.0f, 1.0f}) {
            int a = (axis == 0) ? 2 : 0, b = (axis == 1) ? 2 : 1;
            glm::vec3 n(0.0f), v(0.0f);
            n[axis] = side;
            v[axis] = side * h[axis];
            glNormal3f(n.x, n.y, n.z);
            glBegin(GL_QUADS);
            const float corner[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
            for (const auto& c : corner) {
                v[a] = c[0] * h[a];
                v[b] = c[1] * h[b];
                glTexCoord2f(v[a] * 0.5f, v[b] * 0.5f);
                glVertex3f(v.x, v.y, v.z);
            }
            glEnd();
        }
}
void mirrorQuad() {
    glBegin(GL_QUADS);
    glNormal3f(1, 0, 0);
    glVertex3f(kMirrorX, 4.9f, 3.0f);
    glVertex3f(kMirrorX, 4.9f, 1.2f);
    glVertex3f(kMirrorX, 6.9f, 1.2f);
    glVertex3f(kMirrorX, 6.9f, 3.0f);
    glEnd();
}
}

void StoneHeadHouse::add(float x0, float x1, float y0, float y1, float z0, float z1,
                         const glm::vec3& color, bool solid) {
    parts_.push_back({{(x0 + x1) / 2, (y0 + y1) / 2, (z0 + z1) / 2},
                      {x1 - x0, y1 - y0, z1 - z0}, color, solid});
}

void StoneHeadHouse::init() {
    const glm::vec3 stone(0.42f, 0.55f, 0.62f), dark(0.30f, 0.40f, 0.47f),
        wood(0.55f, 0.35f, 0.18f), red(0.75f, 0.2f, 0.2f), white(0.95f, 0.95f, 0.95f);
    // back wall
    add(-3.5f, 3.5f, 0, 9, -3.5f, -3.2f, stone);
    // front wall: door gap, then two "eye" windows upstairs
    add(-3.5f, -1.0f, 0, 5.2f, 3.2f, 3.5f, stone);
    add(1.0f, 3.5f, 0, 5.2f, 3.2f, 3.5f, stone);
    add(-1.0f, 1.0f, 2.6f, 5.2f, 3.2f, 3.5f, stone);
    add(-3.5f, -2.2f, 5.2f, 6.6f, 3.2f, 3.5f, stone);
    add(-0.8f, 0.8f, 5.2f, 6.6f, 3.2f, 3.5f, stone);
    add(2.2f, 3.5f, 5.2f, 6.6f, 3.2f, 3.5f, stone);
    add(-3.5f, 3.5f, 6.6f, 9, 3.2f, 3.5f, stone);
    // side walls with a window on each floor
    for (float x : {-3.5f, 3.2f}) {
        add(x, x + 0.3f, 0, 1.5f, -3.2f, 3.2f, stone);
        add(x, x + 0.3f, 3.0f, 6.0f, -3.2f, 3.2f, stone);
        add(x, x + 0.3f, 7.5f, 9, -3.2f, 3.2f, stone);
        for (float y : {1.5f, 6.0f}) {
            add(x, x + 0.3f, y, y + 1.5f, -3.2f, -1.0f, stone);
            add(x, x + 0.3f, y, y + 1.5f, 1.0f, 3.2f, stone);
        }
    }
    // face: brow, nose, ears
    add(-3.0f, 3.0f, 7.0f, 7.6f, 3.5f, 4.0f, dark);
    add(-0.5f, 0.5f, 3.0f, 7.0f, 3.5f, 4.3f, dark);
    add(-4.1f, -3.5f, 4.0f, 7.0f, 1.6f, 2.6f, dark);
    add(3.5f, 4.1f, 4.0f, 7.0f, 1.6f, 2.6f, dark);
    add(-3.7f, 3.7f, 9.0f, 9.4f, -3.7f, 3.7f, dark);          // roof
    // ground floor and upper floor (with a hole above the stairs)
    add(-3.2f, 3.2f, 0, 0.05f, -3.2f, 3.2f, wood, false);
    add(-3.2f, 1.4f, 4.3f, 4.5f, -3.2f, 3.2f, wood);
    add(1.4f, 3.2f, 4.3f, 4.5f, 1.2f, 3.2f, wood);
    for (int i = 0; i < 12; ++i)                              // stairs
        add(1.6f, 3.2f, 0, (i + 1) * 0.375f, 0.9f - i * 0.34f, 1.2f - i * 0.34f, dark, false);
    // downstairs: sofa and coffee table
    add(-3.1f, -2.1f, 0, 0.6f, -2.0f, 1.0f, red);
    add(-3.2f, -2.8f, 0.6f, 1.5f, -2.0f, 1.0f, red);
    add(-1.4f, -0.4f, 0.5f, 0.65f, -1.2f, 0.2f, white);
    add(-1.0f, -0.8f, 0, 0.5f, -0.6f, -0.4f, wood);
    // upstairs: bed, cabinet, painting
    add(-2.8f, -0.8f, 4.5f, 5.0f, -3.1f, -1.9f, wood);
    add(-2.7f, -0.9f, 5.0f, 5.2f, -3.0f, -2.0f, red);
    add(-2.7f, -2.2f, 5.2f, 5.35f, -2.9f, -2.1f, white);
    add(2.3f, 3.1f, 4.5f, 6.2f, 2.2f, 3.1f, dark);
    add(-0.2f, 1.0f, 5.6f, 6.8f, -3.2f, -3.1f, white, false);
    add(0.1f, 0.7f, 5.9f, 6.5f, -3.1f, -3.05f, red, false);
    // mirror frame
    add(-3.2f, -3.16f, 4.8f, 4.9f, 1.1f, 3.1f, wood, false);
    add(-3.2f, -3.16f, 6.9f, 7.0f, 1.1f, 3.1f, wood, false);

    GLuint stoneTex = makeTexture(Pattern::Stone);
    GLuint woodTex = makeTexture(Pattern::Wood);
    list_ = glGenLists(1);
    glNewList(list_, GL_COMPILE);
    for (const Part& p : parts_) {
        glColor3f(p.color.r, p.color.g, p.color.b);
        glPushMatrix();
        glTranslatef(p.center.x, p.center.y, p.center.z);
        bool isStone = p.color == stone || p.color == dark;
        bool isTableTop = p.center.y > 0.5f && p.center.y < 0.6f && p.color == white;
        if (isStone || isTableTop) {
            if (isTableTop) glColor3f(0.75f, 0.5f, 0.25f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, isStone ? stoneTex : woodTex);
            texturedBox(p.size);
            glDisable(GL_TEXTURE_2D);
        } else {
            Shapes::box(p.size.x, p.size.y, p.size.z);
        }
        glPopMatrix();
    }
    glEndList();
}

// Stencil mirror: mark its pixels, then draw the house flipped inside them only.
void StoneHeadHouse::drawMirror() const {
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glClear(GL_STENCIL_BUFFER_BIT);
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthMask(GL_FALSE);
    mirrorQuad();                                   // 1) mark visible pixels

    glStencilFunc(GL_EQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_ALWAYS);
    glDepthRange(1.0, 1.0);
    mirrorQuad();                                   // 2) reset depth inside them
    glDepthRange(0.0, 1.0);
    glDepthFunc(GL_LEQUAL);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    const GLdouble behind[] = {-1.0, 0.0, 0.0, kMirrorX};
    glClipPlane(GL_CLIP_PLANE0, behind);
    glEnable(GL_CLIP_PLANE0);
    glPushMatrix();                                 // 3) reflected room
    glTranslatef(2 * kMirrorX, 0, 0);
    glScalef(-1, 1, 1);
    lamp_.begin();
    glCallList(list_);
    lamp_.draw();
    glPopMatrix();
    glDisable(GL_CLIP_PLANE0);

    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthFunc(GL_ALWAYS);
    mirrorQuad();                                   // 4) put the mirror depth back
    glPopAttrib();
}

void StoneHeadHouse::draw() const {
    glPushMatrix();
    glTranslatef(pos_.x, pos_.y, pos_.z);
    lamp_.begin();
    glCallList(list_);
    lamp_.draw();
    drawMirror();
    lamp_.begin();
    glTranslatef(0.0f, 0.0f, 3.35f);
    door_.draw();
    lamp_.end();
    glPopMatrix();
}

void StoneHeadHouse::drawGlass() const {
    glPushMatrix();
    glTranslatef(pos_.x, pos_.y, pos_.z);
    glColor4f(0.6f, 0.9f, 1.0f, 0.3f);
    for (float x : {-3.35f, 3.35f})
        for (float y : {2.25f, 6.75f}) {
            glPushMatrix();
            glTranslatef(x, y, 0);
            Shapes::box(0.05f, 1.5f, 2.0f);
            glPopMatrix();
        }
    glColor4f(1.0f, 0.4f, 0.3f, 0.35f);             // eyes
    for (float x : {-1.5f, 1.5f}) {
        glPushMatrix();
        glTranslatef(x, 5.9f, 3.35f);
        Shapes::box(1.4f, 1.4f, 0.05f);
        glPopMatrix();
    }
    glPopMatrix();
}

void StoneHeadHouse::colliders(std::vector<AABB>& out) const {
    for (const Part& p : parts_)
        if (p.solid) out.push_back(AABB::fromCenter(pos_ + p.center, p.size));
    // windows are glass, so you cannot walk through them
    for (float x : {-3.35f, 3.35f})
        for (float y : {2.25f, 6.75f})
            out.push_back(AABB::fromCenter(pos_ + glm::vec3(x, y, 0), {0.1f, 1.5f, 2.0f}));
    for (float x : {-1.5f, 1.5f})
        out.push_back(AABB::fromCenter(pos_ + glm::vec3(x, 5.9f, 3.35f), {1.4f, 1.4f, 0.1f}));
    if (door_.closed())
        out.push_back(AABB::fromCenter(pos_ + glm::vec3(0, 1.3f, 3.35f), {2.0f, 2.6f, 0.3f}));
}

void StoneHeadHouse::interact(const glm::vec3& p) {
    float dx = p.x - pos_.x, dz = p.z - pos_.z;
    bool inside = std::fabs(dx) < 3.2f && std::fabs(dz) < 3.2f;
    if (p.y < 4.0f && std::hypot(dx, dz - 3.35f) < 2.5f) door_.toggle();
    else if (inside) lamp_.toggle();
}
}
