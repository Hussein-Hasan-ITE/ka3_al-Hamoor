// OWNER: P2. The sea floor OUTSIDE the four zones: sand, rocks, trenches.
// Keep heightAt() working: the camera uses it so the player can't go
// under the floor. Zones sit on y = 0, so keep the terrain near y = 0
// inside the 4 zone squares (see README "World layout").
#pragma once

class Seabed {
public:
    void init();
    void draw() const;
    float heightAt(float x, float z) const;   // floor height at a world position

private:
    unsigned int displayList_ = 0;
};
