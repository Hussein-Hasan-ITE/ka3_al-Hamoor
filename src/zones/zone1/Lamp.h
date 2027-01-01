// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#pragma once

namespace zone1 {
// Ceiling lamp that owns GL_LIGHT1 (a point light).
class Lamp {
public:
    explicit Lamp(float bulbY = 5.8f) : y_(bulbY) {}
    void begin() const;   // turn the light on before drawing the room
    void end() const;     // turn it off so it does not leak to other zones
    void draw() const;
    void toggle() { on_ = !on_; }
private:
    bool on_ = true;
    float y_;
};
}
