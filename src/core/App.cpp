// OWNER: P1 (Core).
#include "core/App.h"
#include "core/CameraTarget.h"
#include "core/DebugDraw.h"

#include "zones/zone1/Zone1.h"
#include "zones/zone2/Zone2.h"
#include "zones/zone3/Zone3.h"
#include "zones/zone4/Zone4.h"

#include <algorithm>
#include <cstdio>
#include <iostream>

namespace {
constexpr float kPlayerRadius = 0.5f;
constexpr float kEyeHeight = 1.7f;
}

App::~App() {
    if (window_) glfwDestroyWindow(window_);
    glfwTerminate();
}

bool App::init(int width, int height, const char* title) {
    glfwSetErrorCallback([](int code, const char* msg) {
        std::cerr << "GLFW error " << code << ": " << msg << std::endl;
    });
    if (!glfwInit()) return false;

    // No version hints on purpose: we want a legacy (compatibility) context
    // so glBegin/glEnd, glLight, display lists etc. all work.
    window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window_) return false;
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);   // vsync

    input_.attach(window_);
    input_.setCursorCaptured(true);

    initGL();
    seabed_.init();
    environment_.init();
    registerZones();
    for (auto& zone : zones_) zone->init();

    std::cout << "OpenGL " << glGetString(GL_VERSION) << " on " << glGetString(GL_RENDERER) << '\n'
              << "Controls: WASD move | Mouse look | Space/Ctrl up/down | Shift fast\n"
              << "          1 Free roam | 2 Orbit | 3 Driver's seat | E interact\n"
              << "          Tab free/capture mouse | F3 debug view | Esc quit" << std::endl;
    return true;
}

void App::initGL() {
    glShadeModel(GL_SMOOTH);
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glEnable(GL_NORMALIZE);            // keeps lighting right after glScale

    // Lighting: GL_LIGHT0 is the core "light from the surface".
    // Zones may use GL_LIGHT1..GL_LIGHT7 inside their own draw calls.
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    const GLfloat ambient[] = {0.25f, 0.30f, 0.35f, 1.0f};
    const GLfloat sunDiffuse[] = {0.75f, 0.85f, 0.95f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sunDiffuse);

    // glColor3f sets the material color, so simple objects need no glMaterial.
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
}

void App::registerZones() {
    // World layout: four 50x50 m zones around the center (0,0,0).
    zones_.push_back(std::make_unique<Zone1>(glm::vec3(-40.0f, 0.0f, -40.0f)));
    zones_.push_back(std::make_unique<Zone2>(glm::vec3( 40.0f, 0.0f, -40.0f)));
    zones_.push_back(std::make_unique<Zone3>(glm::vec3(-40.0f, 0.0f,  40.0f)));
    zones_.push_back(std::make_unique<Zone4>(glm::vec3( 40.0f, 0.0f,  40.0f)));
}

void App::run() {
    double last = glfwGetTime();
    while (!glfwWindowShouldClose(window_)) {
        glfwPollEvents();
        input_.beginFrame();

        double now = glfwGetTime();
        float dt = static_cast<float>(std::min(now - last, 0.1));   // cap after a freeze
        last = now;

        handleGlobalKeys();
        update(dt);
        updateProjection();
        render();
        glfwSwapBuffers(window_);
    }
}

Zone* App::currentZone() const {
    glm::vec3 pos = camera_.position();
    for (const auto& zone : zones_)
        if (zone->contains(pos)) return zone.get();
    return nullptr;
}

void App::handleGlobalKeys() {
    if (input_.wasPressed(GLFW_KEY_ESCAPE)) glfwSetWindowShouldClose(window_, true);
    if (input_.wasPressed(GLFW_KEY_TAB)) input_.setCursorCaptured(!input_.cursorCaptured());
    if (input_.wasPressed(GLFW_KEY_F3)) showDebug_ = !showDebug_;

    if (input_.wasPressed(GLFW_KEY_1)) camera_.setMode(CameraMode::FreeRoam);
    if (input_.wasPressed(GLFW_KEY_2)) camera_.setMode(CameraMode::Orbit);
    if (input_.wasPressed(GLFW_KEY_3)) {
        // Sit in the first drivable thing any zone offers.
        CameraTarget* seat = nullptr;
        for (auto& zone : zones_)
            if ((seat = zone->seat())) break;
        camera_.setDriverTarget(seat);
        camera_.setMode(CameraMode::Driver);
    }

    if (input_.wasPressed(GLFW_KEY_E)) {
        if (Zone* zone = currentZone())
            zone->onInteract(camera_.position() - zone->origin());
    }
}

void App::update(float dt) {
    Zone* inside = currentZone();
    for (auto& zone : zones_) zone->update(dt, input_, zone.get() == inside);
    environment_.update(dt);

    // Rebuild the collision world from what the zones report this frame.
    collision_.clear();
    std::vector<AABB> local;
    for (auto& zone : zones_) {
        local.clear();
        zone->getColliders(local);
        for (const AABB& box : local) collision_.add(box.offset(zone->origin()));
    }

    glm::vec3 before = camera_.position();
    camera_.update(dt, input_);

    if (camera_.mode() == CameraMode::FreeRoam) {
        glm::vec3 wanted = camera_.position();
        glm::vec3 pos = collision_.resolve(before, wanted, kPlayerRadius);
        float floor = seabed_.heightAt(pos.x, pos.z) + kEyeHeight;
        pos.y = std::max(pos.y, floor);
        camera_.setPosition(pos);
    }

    titleTimer_ -= dt;
    if (titleTimer_ <= 0.0f) { updateTitle(); titleTimer_ = 0.25f; }
}

void App::updateProjection() {
    int w, h;
    glfwGetFramebufferSize(window_, &w, &h);
    if (w == fbWidth_ && h == fbHeight_) return;
    fbWidth_ = w;
    fbHeight_ = h;
    if (h == 0) h = 1;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, static_cast<double>(w) / h, 0.1, 500.0);
    glMatrixMode(GL_MODELVIEW);
}

void App::drawZone(Zone& zone, bool transparentPass) {
    glPushMatrix();
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    const glm::vec3& o = zone.origin();
    glTranslatef(o.x, o.y, o.z);
    if (transparentPass) zone.drawTransparent();
    else zone.drawOpaque();
    glPopAttrib();
    glPopMatrix();
}

void App::render() {
    environment_.apply();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    camera_.apply();

    // Set after the camera so the light stays fixed in the world.
    const GLfloat fromSurface[] = {0.3f, 1.0f, 0.2f, 0.0f};   // w = 0: directional
    glLightfv(GL_LIGHT0, GL_POSITION, fromSurface);

    seabed_.draw();

    if (showDebug_) {
        DebugDraw::grid(100.0f, 5.0f);
        DebugDraw::axes(100.0f);
        const float colors[4][3] = {{1, 0.6f, 0}, {1, 1, 0}, {0, 1, 1}, {1, 0, 1}};
        for (size_t i = 0; i < zones_.size(); ++i) {
            const glm::vec3& o = zones_[i]->origin();
            DebugDraw::zoneOutline(o.x, o.z, Zone::kHalfSize, colors[i % 4][0], colors[i % 4][1], colors[i % 4][2]);
        }
    }

    // 1) Opaque pass
    for (auto& zone : zones_) drawZone(*zone, false);

    // 2) Transparent pass: far zones first, depth writes off.
    std::vector<Zone*> order;
    for (auto& zone : zones_) order.push_back(zone.get());
    glm::vec3 eye = camera_.position();
    std::sort(order.begin(), order.end(), [&](Zone* a, Zone* b) {
        return glm::length(a->origin() - eye) > glm::length(b->origin() - eye);
    });

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (Zone* zone : order) drawZone(*zone, true);
    environment_.drawTransparent();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    if (showDebug_) collision_.debugDraw();
}

void App::updateTitle() {
    const char* mode = "Free roam";
    if (camera_.mode() == CameraMode::Orbit) mode = "Orbit";
    if (camera_.mode() == CameraMode::Driver) mode = "Driver's seat";
    Zone* zone = currentZone();
    glm::vec3 p = camera_.position();

    char title[160];
    std::snprintf(title, sizeof(title), "Underwater World | %s | %s | x %.1f  y %.1f  z %.1f",
                  mode, zone ? zone->name() : "Open water", p.x, p.y, p.z);
    glfwSetWindowTitle(window_, title);
}
