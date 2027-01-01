// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#include "world/Seabed.h"
#include "core/GL.h"
#include "core/Shapes.h"
#include <glm/glm.hpp>
#include <algorithm>
#include <cmath>

namespace {
constexpr float kStep = 2.5f;
constexpr int kCells = 120;          // 300 x 300 m

// How far (x,z) is from the nearest of the four zone squares.
float distanceToZones(float x, float z) {
    float dx = std::max(std::fabs(std::fabs(x) - 40.0f) - 25.0f, 0.0f);
    float dz = std::max(std::fabs(std::fabs(z) - 40.0f) - 25.0f, 0.0f);
    return std::sqrt(dx * dx + dz * dz);
}
}

float Seabed::heightAt(float x, float z) const {
    float blend = std::min(distanceToZones(x, z) / 8.0f, 1.0f);   // flat inside zones
    float dunes = 0.6f + 0.6f * std::sin(x * 0.17f) * std::cos(z * 0.13f);
    float t = (z - 95.0f) / 12.0f;                                  // deep trench
    float trench = std::fabs(t) < 1.0f ? -10.0f * (1.0f - t * t) : 0.0f;
    float u = (x + 100.0f) / 10.0f;                                 // second trench
    if (std::fabs(u) < 1.0f) trench = std::min(trench, -8.0f * (1.0f - u * u));
    return blend * (dunes + trench);
}

void Seabed::init() {
    displayList_ = glGenLists(1);
    glNewList(displayList_, GL_COMPILE);
    auto vertex = [this](float x, float z) {
        float h = heightAt(x, z);
        glm::vec3 n(heightAt(x - 1, z) - heightAt(x + 1, z), 2.0f,
                    heightAt(x, z - 1) - heightAt(x, z + 1));
        float shade = 1.0f + std::min(h, 0.0f) * 0.06f;            // darker in the trench
        glColor3f(0.76f * shade, 0.70f * shade, 0.50f * shade);
        glNormal3f(n.x, n.y, n.z);                                  // GL_NORMALIZE is on
        glVertex3f(x, h, z);
    };
    for (int i = 0; i < kCells; ++i) {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= kCells; ++j) {
            float z = -150.0f + j * kStep;
            vertex(-150.0f + i * kStep, z);
            vertex(-150.0f + (i + 1) * kStep, z);
        }
        glEnd();
    }
    // rocks: fixed formula, so they are in the same place every run
    for (int i = 0; i < 260; ++i) {
        float x = std::fmod(i * 73.7f, 200.0f) - 100.0f;
        float z = std::fmod(i * 41.3f, 220.0f) - 100.0f;
        float size = 0.3f + (i % 7) * 0.22f;
        if (distanceToZones(x, z) < size + 1.0f) continue;
        float grey = 0.28f + (i % 5) * 0.04f;
        glColor3f(grey, grey * 0.95f, grey * 0.9f);
        glPushMatrix();
        glTranslatef(x, heightAt(x, z) + size * 0.3f, z);
        glRotatef(i * 37.0f, 0, 1, 0);
        glScalef(1.4f, 0.7f, 1.0f);
        Shapes::sphere(size, 7, 5);
        glPopMatrix();
    }
    glEndList();
}

void Seabed::draw() const { glCallList(displayList_); }
