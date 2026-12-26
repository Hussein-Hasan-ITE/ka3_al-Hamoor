// OWNER: P4. Everything for this zone lives in src/zones/zone3/.
// Rename the class and files once the team picks the zone (e.g. ControlRoom).
#pragma once

#include "core/Zone.h"

class Zone3 : public Zone {
public:
    using Zone::Zone;   // keep the Zone(origin) constructor

    const char* name() const override { return "Zone 3"; }
    void init() override;
    void update(float dt, const Input& in, bool playerInside) override;
    void drawOpaque() override;
    void drawTransparent() override;
    void getColliders(std::vector<AABB>& out) const override;
    void onInteract(const glm::vec3& localPos) override;

private:
    unsigned int markerList_ = 0;   // display list, built once in init()
    float spin_ = 0.0f;             // animation state lives in members, not in draw()
};
