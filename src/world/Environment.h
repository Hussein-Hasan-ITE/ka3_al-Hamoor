// OWNER: P3. The "being underwater" feeling: water color, fog that thickens
// with distance and depth, light rays, floating particles/bubbles.
#pragma once

class Input;

class Environment {
public:
    void init();
    void update(float dt);
    void apply() const;            // called at the start of every frame (clear color, fog)
    void drawTransparent() const;  // particles, light rays: drawn after the zones' glass
};
