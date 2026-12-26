// OWNER: P1 (Core). Others: don't edit. Ask P1 if you need something here.
#pragma once

#include "core/Camera.h"
#include "core/Collision.h"
#include "core/GL.h"
#include "core/Input.h"
#include "core/Zone.h"
#include "world/Environment.h"
#include "world/Seabed.h"

#include <memory>
#include <vector>

class App {
public:
    ~App();
    bool init(int width, int height, const char* title);
    void run();

private:
    void initGL();
    void registerZones();
    void handleGlobalKeys();
    void update(float dt);
    void render();
    void updateProjection();
    void updateTitle();
    Zone* currentZone() const;
    void drawZone(Zone& zone, bool transparentPass);

    GLFWwindow* window_ = nullptr;
    int fbWidth_ = 0, fbHeight_ = 0;

    Input input_;
    Camera camera_;
    CollisionWorld collision_;
    Seabed seabed_;
    Environment environment_;
    std::vector<std::unique_ptr<Zone>> zones_;

    bool showDebug_ = true;
    float titleTimer_ = 0.0f;
};
