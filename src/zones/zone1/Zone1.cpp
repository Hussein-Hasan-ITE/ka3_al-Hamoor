// OWNER: P2. Placeholder zone: a solid marker box with a glass cube on top.
// It shows the pattern every zone follows; replace the contents with the real zone.
#include "zones/zone1/Zone1.h"
#include "core/GL.h"
#include "core/Input.h"
#include "core/Shapes.h"

void Zone1::init() {
    // Static geometry: build once into a display list.
    markerList_ = glGenLists(1);
    glNewList(markerList_, GL_COMPILE);
        glColor3f(1.0f, 0.6f, 0.0f);
        glPushMatrix();
            glTranslatef(0.0f, 1.5f, 0.0f);   // box is centered, lift it onto the floor
            Shapes::box(3.0f, 3.0f, 3.0f);
        glPopMatrix();
    glEndList();
}

void Zone1::update(float dt, const Input& in, bool playerInside) {
    spin_ += 45.0f * dt;                      // animate with dt, never per frame
    // Only react to your own keys while the player is in your zone:
    // if (playerInside && in.wasPressed(GLFW_KEY_F)) { ... }
}

void Zone1::drawOpaque() {
    glCallList(markerList_);
}

void Zone1::drawTransparent() {
    // Glass: alpha < 1, drawn in the transparent pass (blending already on).
    glPushMatrix();
        glTranslatef(0.0f, 4.5f, 0.0f);
        glRotatef(spin_, 0.0f, 1.0f, 0.0f);
        glColor4f(0.6f, 0.9f, 1.0f, 0.35f);
        Shapes::box(2.0f, 2.0f, 2.0f);
    glPopMatrix();
}

void Zone1::getColliders(std::vector<AABB>& out) const {
    // Same box as the marker, in LOCAL coordinates.
    out.push_back(AABB::fromCenter({0.0f, 1.5f, 0.0f}, {3.0f, 3.0f, 3.0f}));
}

void Zone1::onInteract(const glm::vec3& localPos) {
    // Player pressed E inside this zone. Example: open the nearest door.
}
