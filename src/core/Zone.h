// OWNER: P1 (Core). Others: inherit from it, don't edit it.
//
// Every one of the 4 areas is a subclass of Zone.
//
// THE CONTRACT
//  - Draw in LOCAL coordinates: (0,0,0) is the center of your zone on the
//    seabed, +Y is up, 1 unit = 1 meter. Stay inside x,z in [-25, 25].
//    The App already did glTranslatef(origin) before calling you.
//  - The App wraps each call in glPushMatrix/glPushAttrib, so a forgotten
//    glPopMatrix or glEnable does not break other zones. Still be tidy.
//  - Opaque things go in drawOpaque(). Glass, water, anything with
//    alpha < 1 goes in drawTransparent() (blending is already on there).
//  - Build display lists and load textures in init(), never in draw.
#pragma once

#include "core/Collision.h"
#include <glm/glm.hpp>
#include <vector>

class Input;
class CameraTarget;

class Zone {
public:
    explicit Zone(const glm::vec3& origin) : origin_(origin) {}
    virtual ~Zone() = default;

    virtual const char* name() const = 0;

    virtual void init() {}                                   // once, after OpenGL is ready
    virtual void update(float dt, const Input& in, bool playerInside) {}  // animation, every frame
    virtual void drawOpaque() = 0;                           // every frame
    virtual void drawTransparent() {}                        // every frame, after all opaque

    // Walls and solid objects, LOCAL coordinates. Called every frame,
    // so a door can add its box only while it is closed.
    virtual void getColliders(std::vector<AABB>& out) const {}

    // Player pressed E while inside this zone. localPos is in LOCAL coordinates.
    virtual void onInteract(const glm::vec3& localPos) {}

    // Return a boat/submarine the player can drive with camera mode 3.
    virtual CameraTarget* seat() { return nullptr; }

    const glm::vec3& origin() const { return origin_; }
    bool contains(const glm::vec3& worldPos) const {
        glm::vec3 p = worldPos - origin_;
        return p.x >= -kHalfSize && p.x <= kHalfSize && p.z >= -kHalfSize && p.z <= kHalfSize;
    }

    static constexpr float kHalfSize = 25.0f;   // each zone is 50 x 50 meters

protected:
    glm::vec3 origin_;
};
