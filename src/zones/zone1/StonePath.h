// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#pragma once

namespace zone1 {
// Path of flat hexagon stones leading to the three houses. No colliders: you walk over it.
class StonePath {
public:
    void init();
    void draw() const;
private:
    void lay(float x0, float z0, float x1, float z1) const;
    unsigned int list_ = 0;
};
}
