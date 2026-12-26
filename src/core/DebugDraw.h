// OWNER: P1 (Core). Developer helpers, toggled with F3.
#pragma once

namespace DebugDraw {
    void axes(float length);                 // X red, Y green, Z blue
    void grid(float halfSize, float step);   // thin lines on the floor (y = 0.01)
    void zoneOutline(float x, float z, float halfSize, float r, float g, float b);
}
