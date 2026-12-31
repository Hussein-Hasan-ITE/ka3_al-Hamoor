// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#pragma once
#include "core/Zone.h"
#include "zones/zone1/PineappleHouse.h"
#include "zones/zone1/RockHouse.h"
#include "zones/zone1/StoneHeadHouse.h"
#include "zones/zone1/StonePath.h"

class Zone1 : public Zone {
public:
    using Zone::Zone;

    const char* name() const override { return "Bikini Bottom houses"; }
    void init() override;
    void update(float dt, const Input& in, bool playerInside) override;
    void drawOpaque() override;
    void drawTransparent() override;
    void getColliders(std::vector<AABB>& out) const override;
    void onInteract(const glm::vec3& localPos) override;

private:
    zone1::PineappleHouse pineapple_;
    zone1::RockHouse rock_;
    zone1::StoneHeadHouse head_;
    zone1::StonePath path_;
};
