// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#include "zones/zone1/Zone1.h"

void Zone1::init() {
    pineapple_.init();
    rock_.init();
    head_.init();
    path_.init();
}
void Zone1::update(float dt, const Input&, bool) {
    pineapple_.update(dt);
    rock_.update(dt);
    head_.update(dt);
}
void Zone1::drawOpaque() {
    pineapple_.draw();
    rock_.draw();
    head_.draw();
    path_.draw();
}
void Zone1::drawTransparent() {
    pineapple_.drawGlass();
    head_.drawGlass();
}
void Zone1::getColliders(std::vector<AABB>& out) const {
    pineapple_.colliders(out);
    rock_.colliders(out);
    head_.colliders(out);
}
void Zone1::onInteract(const glm::vec3& localPos) {
    pineapple_.interact(localPos);
    rock_.interact(localPos);
    head_.interact(localPos);
}
