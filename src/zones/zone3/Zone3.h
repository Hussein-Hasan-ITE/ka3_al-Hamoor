#pragma once

#include "core/GL.h"
#include "core/Zone.h"
#include <vector>

class Zone3 : public Zone {
public:
    explicit Zone3(const glm::vec3& origin) : Zone(origin) {}

    const char* name() const override { return "Fantasy Town (Water Rides)"; }
    void init() override;
    void update(float dt, const Input& in, bool playerInside) override;
    void drawOpaque() override;
    void drawTransparent() override;
    void getColliders(std::vector<AABB>& out) const override;
    void onInteract(const glm::vec3& localPos) override;

private:
    void createProceduralTextures();
    void destroyProceduralTextures();
    void buildStaticDisplayList();
    void applyZoneLighting() const;
    void setMaterial(const float ambient[4], const float diffuse[4],
                     const float specular[4], float shininess) const;
    void drawCoralCluster(float x, float y, float z, float scale, int seed) const;
    void drawCarouselRide() const;
    void drawPendulumRide() const;
    void drawKelpForest() const;
    void drawFerrisWheel() const;

    float timeSec_ = 0.0f;
    float pulseBoost_ = 0.0f;
    GLuint staticList_ = 0;
    bool staticListReady_ = false;

    GLuint sandTex_ = 0;
    GLuint pathTex_ = 0;
    GLuint coralTex_ = 0;
    GLuint woodTex_ = 0;
    GLuint slideTex_ = 0;
};