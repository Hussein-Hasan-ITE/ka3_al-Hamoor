// OWNER: P4 (Zone 3) — Amusement park & coral reef (water rides, Option 2)

#include "zones/zone3/Zone3.h"
#include "core/GL.h"
#include "core/Input.h"
#include "core/Shapes.h"
#include <cmath>
#include <vector>

namespace {

unsigned char clampByte(int v) {
    if (v < 0) return 0;
    if (v > 255) return 255;
    return static_cast<unsigned char>(v);
}

GLuint makeSandTexture(int size) {
    std::vector<unsigned char> px(static_cast<size_t>(size * size * 4));
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            float wave = std::sin(y * 0.45f + std::sin(x * 0.15f) * 1.5f) * 10.0f;
            int grain = ((x * 53 + y * 97) % 19) - 9;
            size_t i = static_cast<size_t>((y * size + x) * 4);
            px[i + 0] = clampByte(static_cast<int>(216 + wave + grain));
            px[i + 1] = clampByte(static_cast<int>(194 + wave + grain));
            px[i + 2] = clampByte(static_cast<int>(142 + wave * 0.6f + grain));
            px[i + 3] = 255;
        }
    }
    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size, size, 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    return id;
}

GLuint makePathTexture(int size) {
    std::vector<unsigned char> px(static_cast<size_t>(size * size * 4));
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            bool border = (x % 32 < 2) || (y % 32 < 2);
            int grain = ((x * 37 + y * 71) % 15) - 7;
            int baseR = border ? 168 : 228;
            int baseG = border ? 152 : 210;
            int baseB = border ? 122 : 168;
            size_t i = static_cast<size_t>((y * size + x) * 4);
            px[i + 0] = clampByte(baseR + grain);
            px[i + 1] = clampByte(baseG + grain);
            px[i + 2] = clampByte(baseB + grain);
            px[i + 3] = 255;
        }
    }
    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size, size, 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    return id;
}

GLuint makeStripeTexture(int size,
                         unsigned char r1, unsigned char g1, unsigned char b1,
                         unsigned char r2, unsigned char g2, unsigned char b2,
                         int stripeWidth, bool horizontal) {
    std::vector<unsigned char> px(static_cast<size_t>(size * size * 4));
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            int coord = horizontal ? y : x;
            bool alt = ((coord / stripeWidth) % 2) == 0;
            int grain = ((x * 29 + y * 13) % 9) - 4;
            size_t i = static_cast<size_t>((y * size + x) * 4);
            px[i + 0] = clampByte((alt ? r1 : r2) + grain);
            px[i + 1] = clampByte((alt ? g1 : g2) + grain);
            px[i + 2] = clampByte((alt ? b1 : b2) + grain);
            px[i + 3] = 255;
        }
    }
    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size, size, 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    return id;
}
GLuint makeCoralTexture(int size) {
    std::vector<unsigned char> px(static_cast<size_t>(size * size * 4));
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            float p = std::sin(x * 0.45f) * std::cos(y * 0.45f) * 24.0f;
            int grain = ((x * 41 + y * 73) % 21) - 10;
            size_t i = static_cast<size_t>((y * size + x) * 4);
            px[i + 0] = clampByte(static_cast<int>(164 + p + grain));
            px[i + 1] = clampByte(static_cast<int>(122 + p * 0.6f + grain));
            px[i + 2] = clampByte(static_cast<int>(132 + p * 0.8f + grain));
            px[i + 3] = 255;
        }
    }
    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size, size, 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    return id;
}

void drawSandFloorGrid(float halfSize, int divisions, float repeatTile) {
    const float step = (halfSize * 2.0f) / static_cast<float>(divisions);
    const float uvStep = repeatTile / static_cast<float>(divisions);

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int z = 0; z < divisions; ++z) {
        float z0 = -halfSize + z * step;
        float z1 = z0 + step;
        float v0 = z * uvStep;
        float v1 = (z + 1) * uvStep;

        for (int x = 0; x < divisions; ++x) {
            float x0 = -halfSize + x * step;
            float x1 = x0 + step;
            float u0 = x * uvStep;
            float u1 = (x + 1) * uvStep;

            float y00 = 0.01f * std::sin(x0 * 0.45f) * std::cos(z0 * 0.45f);
            float y10 = 0.01f * std::sin(x1 * 0.45f) * std::cos(z0 * 0.45f);
            float y11 = 0.01f * std::sin(x1 * 0.45f) * std::cos(z1 * 0.45f);
            float y01 = 0.01f * std::sin(x0 * 0.45f) * std::cos(z1 * 0.45f);

            glTexCoord2f(u0, v0); glVertex3f(x0, y00, z0);
            glTexCoord2f(u1, v0); glVertex3f(x1, y10, z0);
            glTexCoord2f(u1, v1); glVertex3f(x1, y11, z1);
            glTexCoord2f(u0, v1); glVertex3f(x0, y01, z1);
        }
    }
    glEnd();
}

void drawPathStrip(float xCenter, float zCenter, float width, float length, bool alongZ) {
    const int segments = 16;
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int i = 0; i < segments; ++i) {
        float t0 = static_cast<float>(i) / segments - 0.5f;
        float t1 = static_cast<float>(i + 1) / segments - 0.5f;

        float x0, z0, x1, z1, hx, hz;
        if (alongZ) {
            x0 = xCenter - width * 0.5f;
            x1 = xCenter + width * 0.5f;
            z0 = zCenter + t0 * length;
            z1 = zCenter + t1 * length;
            hx = width;
            hz = length / segments;
        } else {
            x0 = xCenter + t0 * length;
            x1 = xCenter + t1 * length;
            z0 = zCenter - width * 0.5f;
            z1 = zCenter + width * 0.5f;
            hx = length / segments;
            hz = width;
        }

        float y = 0.055f;
        float uMax = alongZ ? 1.5f : (hx * 0.5f);
        float vMax = alongZ ? (hz * 0.5f) : 1.5f;

        glTexCoord2f(0.0f, 0.0f); glVertex3f(x0, y, z0);
        glTexCoord2f(uMax, 0.0f); glVertex3f(x1, y, z0);
        glTexCoord2f(uMax, vMax); glVertex3f(x1, y, z1);
        glTexCoord2f(0.0f, vMax); glVertex3f(x0, y, z1);
    }
    glEnd();
}

} // namespace

void Zone3::createProceduralTextures() {
    destroyProceduralTextures();
    pathTex_ = makePathTexture(64);
    sandTex_  = makeSandTexture(64);
    coralTex_ = makeCoralTexture(64);
    woodTex_  = makeStripeTexture(64, 156, 108, 66, 132, 88, 52, 8, true);
    slideTex_ = makeStripeTexture(64, 48, 198, 224, 30, 158, 198, 16, true);
    glBindTexture(GL_TEXTURE_2D, 0);
}
void Zone3::destroyProceduralTextures() {
    GLuint ids[5] = { sandTex_, pathTex_, coralTex_, woodTex_, slideTex_ };
for (GLuint id : ids) {
    if (id != 0) glDeleteTextures(1, &id);
}
sandTex_ = pathTex_ = coralTex_ = woodTex_ = slideTex_ = 0;
}

void Zone3::setMaterial(const float ambient[4], const float diffuse[4],
                        const float specular[4], float shininess) const {
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

void Zone3::applyZoneLighting() const {
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);

    const float lightPos[4]     = { 0.0f, 14.0f, 5.0f, 1.0f };
    const float lightAmbient[4] = { 0.24f, 0.30f, 0.34f, 1.0f };
    const float lightDiffuse[4] = { 0.80f, 0.94f, 1.00f, 1.0f };
    const float lightSpec[4]    = { 0.72f, 0.86f, 0.96f, 1.0f };

    glEnable(GL_LIGHT2);
    glLightfv(GL_LIGHT2, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT2, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT2, GL_SPECULAR, lightSpec);
}

void Zone3::init() {
    timeSec_ = 0.0f;
    pulseBoost_ = 0.0f;
    createProceduralTextures();
    buildStaticDisplayList();
}

void Zone3::update(float dt, const Input& in, bool playerInside) {
    (void)in;
    (void)playerInside;

    timeSec_ += dt;
    if (pulseBoost_ > 0.0f) {
        pulseBoost_ -= dt * 80.0f;
        if (pulseBoost_ < 0.0f) pulseBoost_ = 0.0f;
    }
}

void Zone3::buildStaticDisplayList() {
    if (staticList_ != 0) {
        glDeleteLists(staticList_, 1);
        staticList_ = 0;
    }
    staticList_ = glGenLists(1);
    if (staticList_ == 0) {
        staticListReady_ = false;
        return;
    }

    glNewList(staticList_, GL_COMPILE);

    const float specSoft[4]  = { 0.10f, 0.10f, 0.10f, 1.0f };
    const float specGloss[4] = { 0.55f, 0.70f, 0.82f, 1.0f };
    glEnable(GL_TEXTURE_2D);

    // 1) Sand floor
    glBindTexture(GL_TEXTURE_2D, sandTex_);
    {
        const float amb[4]  = { 0.28f, 0.24f, 0.16f, 1.0f };
        const float diff[4] = { 0.96f, 0.88f, 0.68f, 1.0f };
        setMaterial(amb, diff, specSoft, 14.0f);
        glColor3f(1.0f, 1.0f, 1.0f);

        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(-2.0f, -2.0f);

        glPushMatrix();
        glTranslatef(0.0f, 0.04f, 0.0f);
        drawSandFloorGrid(26.0f, 48, 14.0f);
        glPopMatrix();

        glDisable(GL_POLYGON_OFFSET_FILL);
    }

    // 1b) Bikini Bottom-style sandy/stone park paths separating the rides
    {
        GLuint pathTex = makePathTexture(64);
        glBindTexture(GL_TEXTURE_2D, pathTex);

        const float amb[4]  = { 0.30f, 0.27f, 0.20f, 1.0f };
        const float diff[4] = { 0.95f, 0.89f, 0.74f, 1.0f };
        setMaterial(amb, diff, specSoft, 12.0f);
        glColor3f(1.0f, 1.0f, 1.0f);

        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(-4.0f, -4.0f);

        // Main avenue along Z (connecting Kiosk/Pendulum -> Center -> Carousel)
        drawPathStrip(0.0f, 0.0f, 3.4f, 36.0f, true);
        // Cross avenue along X (connecting Slide Tower -> Center -> Ferris Wheel)
        drawPathStrip(0.0f, 0.5f, 3.2f, 38.0f, false);

        glDisable(GL_POLYGON_OFFSET_FILL);

        // Low coral/pebble curb stones along path edges
        glBindTexture(GL_TEXTURE_2D, coralTex_);
        glColor3f(0.84f, 0.74f, 0.62f);
        for (float t = -15.0f; t <= 15.0f; t += 3.0f) {
            if (std::abs(t) < 2.6f) continue;
            // Along Z curbs
            for (float side : { -1.85f, 1.85f }) {
                glPushMatrix();
                glTranslatef(side, 0.09f, t);
                Shapes::box(0.32f, 0.14f, 0.75f);glPopMatrix();
            }
            // Along X curbs
            for (float side : { -1.25f, 4.25f }) {
                glPushMatrix();
                glTranslatef(t, 0.09f, side);
                Shapes::box(0.75f, 0.14f, 0.32f);
                glPopMatrix();
            }
        }

        if (pathTex != 0) glDeleteTextures(1, &pathTex);
    }

    // 2) Central reef formation + organic coral gardens
    glBindTexture(GL_TEXTURE_2D, coralTex_);
    {
        const float amb[4]  = { 0.20f, 0.15f, 0.18f, 1.0f };
        const float diff[4] = { 0.85f, 0.72f, 0.74f, 1.0f };
        setMaterial(amb, diff, specSoft, 18.0f);

        glColor3f(0.78f, 0.72f, 0.75f);
        glPushMatrix();
        glTranslatef(0.0f, 0.95f, 0.0f);
        Shapes::box(2.8f, 1.9f, 2.8f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-1.4f, 0.55f, 1.0f);
        Shapes::box(1.7f, 1.1f, 1.7f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(1.5f, 0.50f, 1.0f);
        Shapes::box(1.5f, 1.0f, 1.5f);
        glPopMatrix();

        drawCoralCluster( 0.75f, 1.88f,  0.60f, 0.88f, 0);
        drawCoralCluster(-0.75f, 1.88f, -0.50f, 0.82f, 1);
        drawCoralCluster( 0.05f, 1.92f, -0.85f, 0.75f, 2);
        drawCoralCluster(-1.45f, 1.08f,  1.05f, 0.78f, 3);
        drawCoralCluster( 1.55f, 0.98f,  1.05f, 0.72f, 4);

        // Perimeter reef clusters around outer edges
        drawCoralCluster(-3.8f, 0.0f,  11.5f, 0.95f, 1);
        drawCoralCluster( 4.2f, 0.0f,  12.0f, 1.05f, 2);
        drawCoralCluster( 16.5f, 0.0f, -6.5f, 1.00f, 3);
        drawCoralCluster( 17.5f, 0.0f,  9.5f, 0.92f, 4);
        drawCoralCluster(-15.5f, 0.0f,  1.0f, 0.95f, 0);
    }

    // 3) Enterable ticket kiosk (moved further back-left)
    glBindTexture(GL_TEXTURE_2D, woodTex_);
    {
        const float amb[4]  = { 0.18f, 0.13f, 0.09f, 1.0f };
        const float diff[4] = { 0.76f, 0.56f, 0.38f, 1.0f };
        setMaterial(amb, diff, specSoft, 18.0f);

        glColor3f(0.85f, 0.72f, 0.58f);
        glPushMatrix(); glTranslatef(-10.5f, 1.25f, -9.2f); Shapes::box(3.8f, 2.5f, 0.3f); glPopMatrix();
        glPushMatrix(); glTranslatef(-12.25f, 1.25f, -7.7f); Shapes::box(0.3f, 2.5f, 3.0f); glPopMatrix();
        glPushMatrix(); glTranslatef(-8.75f, 1.25f, -7.7f); Shapes::box(0.3f, 2.5f, 3.0f); glPopMatrix();
        glPushMatrix(); glTranslatef(-12.25f, 1.25f, -6.2f); Shapes::box(0.35f, 2.5f, 0.35f); glPopMatrix();
        glPushMatrix(); glTranslatef(-8.75f, 1.25f, -6.2f); Shapes::box(0.35f, 2.5f, 0.35f); glPopMatrix();
        glPushMatrix(); glTranslatef(-10.5f, 0.55f, -8.1f); Shapes::box(2.6f, 1.1f, 0.6f); glPopMatrix();
    }
    glBindTexture(GL_TEXTURE_2D, slideTex_);
    {
        const float amb[4]  = { 0.14f, 0.24f, 0.30f, 1.0f };
        const float diff[4] = { 0.92f, 0.76f, 0.30f, 1.0f };
        setMaterial(amb, diff, specGloss, 36.0f);
        glColor3f(0.96f, 0.84f, 0.42f);
        glPushMatrix(); glTranslatef(-10.5f, 2.7f, -7.7f); Shapes::box(4.4f, 0.4f, 3.8f); glPopMatrix();
    }

    // 4) Double Water Slide Tower (moved further back-right)
    glBindTexture(GL_TEXTURE_2D, slideTex_);
    {
        const float amb[4]  = { 0.14f, 0.24f, 0.34f, 1.0f };
        const float diff[4] = { 0.40f, 0.84f, 0.94f, 1.0f };
        setMaterial(amb, diff, specGloss, 64.0f);

        glColor3f(0.45f, 0.88f, 0.96f);
        float px[2] = { 7.5f, 11.5f };
        float pz[2] = { -10.5f, -8.0f };
        for (float x : px) {
            for (float z : pz) {
                glPushMatrix();
                glTranslatef(x, 2.4f, z);
                Shapes::box(0.4f, 4.8f, 0.4f);
                glPopMatrix();
            }
        }
        // Top platform
        glPushMatrix(); glTranslatef(9.5f, 4.6f, -9.25f); Shapes::box(4.4f, 0.35f, 3.0f); glPopMatrix();
        // Top arch sign
        glColor3f(0.96f, 0.78f, 0.28f);
        glPushMatrix(); glTranslatef(9.5f, 5.8f, -8.0f); Shapes::box(4.4f, 0.6f, 0.35f); glPopMatrix();// Stairs
        glColor3f(0.85f, 0.92f, 0.98f);
        for (int s = 0; s < 10; ++s) {
            glPushMatrix();
            glTranslatef(9.5f, 0.25f + s * 0.44f, -13.3f + s * 0.30f);
            Shapes::box(1.8f, 0.18f, 0.34f);
            glPopMatrix();
        }

        // Slide 1 (aqua)
        glPushMatrix();
        glTranslatef(8.5f, 2.4f, -5.3f);
        glRotatef(36.0f, 1.0f, 0.0f, 0.0f);
        glColor3f(0.28f, 0.82f, 0.92f);
        Shapes::box(1.5f, 0.22f, 6.2f);
        glColor3f(0.92f, 0.96f, 0.98f);
        glPushMatrix(); glTranslatef(-0.72f, 0.28f, 0.0f); Shapes::box(0.14f, 0.38f, 6.2f); glPopMatrix();
        glPushMatrix(); glTranslatef( 0.72f, 0.28f, 0.0f); Shapes::box(0.14f, 0.38f, 6.2f); glPopMatrix();
        glPopMatrix();

        // Slide 2 (coral pink)
        glPushMatrix();
        glTranslatef(10.5f, 2.4f, -5.3f);
        glRotatef(36.0f, 1.0f, 0.0f, 0.0f);
        glColor3f(0.88f, 0.44f, 0.56f);
        Shapes::box(1.5f, 0.22f, 6.2f);
        glColor3f(0.92f, 0.96f, 0.98f);
        glPushMatrix(); glTranslatef(-0.72f, 0.28f, 0.0f); Shapes::box(0.14f, 0.38f, 6.2f); glPopMatrix();
        glPushMatrix(); glTranslatef( 0.72f, 0.28f, 0.0f); Shapes::box(0.14f, 0.38f, 6.2f); glPopMatrix();
        glPopMatrix();

        // Splash pool rim
        glColor3f(0.86f, 0.92f, 0.96f);
        glPushMatrix(); glTranslatef(9.5f, 0.22f, -0.3f); Shapes::box(4.8f, 0.44f, 0.35f); glPopMatrix();
        glPushMatrix(); glTranslatef(7.2f, 0.22f, -1.9f); Shapes::box(0.35f, 0.44f, 3.2f); glPopMatrix();
        glPushMatrix(); glTranslatef(11.8f, 0.22f, -1.9f); Shapes::box(0.35f, 0.44f, 3.2f); glPopMatrix();
    }

    // 5) Base frames for Carousel (front-left) & Pendulum (back-center)
    glBindTexture(GL_TEXTURE_2D, woodTex_);
    {
        // Carousel base platform
        glColor3f(0.26f, 0.64f, 0.78f);
        glPushMatrix();
        glTranslatef(-10.5f, 0.20f, 9.5f);
        Shapes::box(5.4f, 0.4f, 5.4f);
        glPopMatrix();

        // Pendulum A-frame legs (raised slightly so swing never clips sand)
        glColor3f(0.90f, 0.64f, 0.24f);
        glPushMatrix(); glTranslatef(-1.8f, 2.85f, -9.5f); Shapes::box(0.45f, 5.7f, 0.45f); glPopMatrix();
        glPushMatrix(); glTranslatef( 1.8f, 2.85f, -9.5f); Shapes::box(0.45f, 5.7f, 0.45f); glPopMatrix();
        glPushMatrix(); glTranslatef( 0.0f, 5.65f, -9.5f); Shapes::box(4.2f, 0.45f, 0.55f); glPopMatrix();
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);

    glEndList();
    staticListReady_ = true;
}

void Zone3::drawCoralCluster(float x, float y, float z, float scale, int seed) const {
    static const float palette[][3] = {
        { 0.16f, 0.62f, 0.34f },
        { 0.24f, 0.72f, 0.42f },
        { 0.12f, 0.50f, 0.30f },
        { 0.36f, 0.70f, 0.38f },
        { 0.20f, 0.66f, 0.58f }
    };

    const float* mainCol = palette[seed % 5];
    const float* tipCol  = palette[(seed + 2) % 5];

    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, scale);

    glColor3f(0.30f, 0.36f, 0.32f);
    glPushMatrix();
    glTranslatef(0.0f, 0.16f, 0.0f);
    Shapes::box(1.15f, 0.32f, 1.05f);
    glPopMatrix();

    for (int i = 0; i < 6; ++i) {
        float angle = i * 60.0f + seed * 23.0f;
        float tilt  = 14.0f + (i % 3) * 9.0f;
        float h     = 0.85f + ((i + seed) % 3) * 0.34f;
        float r     = 0.13f + (i % 2) * 0.04f;

        glPushMatrix();
        glRotatef(angle, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.28f, 0.26f, 0.0f);
        glRotatef(-tilt, 0.0f, 0.0f, 1.0f);
        glTranslatef(0.0f, h * 0.5f, 0.0f);

        glColor3f(mainCol[0], mainCol[1], mainCol[2]);
        Shapes::box(r, h, r);

        glPushMatrix();
        glTranslatef(0.08f, h * 0.35f, 0.0f);
        glRotatef(28.0f, 0.0f, 0.0f, 1.0f);
        glColor3f(tipCol[0], tipCol[1], tipCol[2]);
        Shapes::box(r * 0.72f, h * 0.55f, r * 0.72f);
        glPopMatrix();

        glPopMatrix();
    }glColor3f(mainCol[0], mainCol[1], mainCol[2]);
    glPushMatrix(); glTranslatef(0.0f, 0.62f, 0.0f); Shapes::box(0.64f, 0.24f, 0.64f); glPopMatrix();

    glColor3f(tipCol[0], tipCol[1], tipCol[2]);
    glPushMatrix(); glTranslatef(0.0f, 0.84f, 0.0f); Shapes::box(0.38f, 0.20f, 0.38f); glPopMatrix();

    glPopMatrix();
    glEnable(GL_TEXTURE_2D);
}

void Zone3::drawCarouselRide() const {
    float speed = 1.0f + pulseBoost_ * 0.015f;
    float angle = timeSec_ * 55.0f * speed;

    glPushMatrix();
    glTranslatef(-10.5f, 0.45f, 9.5f);
    glRotatef(angle, 0.0f, 1.0f, 0.0f);
    glScalef(1.30f, 1.30f, 1.30f);

    glColor3f(0.92f, 0.74f, 0.26f);
    glPushMatrix(); glTranslatef(0.0f, 1.7f, 0.0f); Shapes::box(0.55f, 3.4f, 0.55f); glPopMatrix();

    glColor3f(0.88f, 0.36f, 0.48f);
    glPushMatrix(); glTranslatef(0.0f, 3.55f, 0.0f); Shapes::box(4.6f, 0.42f, 4.6f); glPopMatrix();

    for (int i = 0; i < 4; ++i) {
        float a = i * 90.0f;
        float bob = std::sin(timeSec_ * 3.0f * speed + i * 1.57f) * 0.28f;

        glPushMatrix();
        glRotatef(a, 0.0f, 1.0f, 0.0f);
        glTranslatef(1.85f, 1.45f + bob, 0.0f);

        glColor3f(0.88f, 0.94f, 0.98f);
        glPushMatrix(); glTranslatef(0.0f, 1.05f, 0.0f); Shapes::box(0.10f, 2.1f, 0.10f); glPopMatrix();

        glColor3f(i % 2 == 0 ? 0.24f : 0.92f, i % 2 == 0 ? 0.78f : 0.58f, i % 2 == 0 ? 0.90f : 0.26f);
        Shapes::box(0.95f, 0.55f, 0.95f);
        glPopMatrix();
    }

    glPopMatrix();
}

void Zone3::drawPendulumRide() const {
    float speed = 1.0f + pulseBoost_ * 0.01f;
    float swing = std::sin(timeSec_ * 1.8f * speed) * 36.0f;

    glPushMatrix();
    glTranslatef(0.0f, 5.65f, -9.5f);
    glRotatef(swing, 0.0f, 0.0f, 1.0f);
    glScalef(1.25f, 1.25f, 1.25f);

    glColor3f(0.28f, 0.78f, 0.90f);
    glPushMatrix(); glTranslatef(0.0f, -1.85f, 0.0f); Shapes::box(0.24f, 3.7f, 0.24f); glPopMatrix();

    glColor3f(0.88f, 0.38f, 0.34f);
    glPushMatrix(); glTranslatef(0.0f, -3.55f, 0.0f); Shapes::box(2.2f, 0.65f, 0.95f); glPopMatrix();

    glPopMatrix();
}

void Zone3::drawFerrisWheel() const {
    const float scale = 1.25f;
    const float speed = 0.6f + pulseBoost_ * 0.01f;
    const float wheelAngle = timeSec_ * 22.0f * speed;

    const float legSpreadZ = 1.15f;
    const float legHeight  = 5.6f;
    const float hubHeight  = 5.4f;
    const float radius     = 4.0f;
    const int   numSpokes  = 8;

    glPushMatrix();
    glTranslatef(12.0f, 0.0f, 9.5f);
    glRotatef(-25.0f, 0.0f, 1.0f, 0.0f);
    glScalef(scale, scale, scale);

    glColor3f(0.26f, 0.32f, 0.38f);
    for (float side : { -legSpreadZ, legSpreadZ }) {
        glPushMatrix();
        glTranslatef(0.0f, hubHeight * 0.5f, side);
        glRotatef(15.0f, 0.0f, 0.0f, 1.0f);
        Shapes::box(0.34f, legHeight, 0.34f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, hubHeight * 0.5f, side);
        glRotatef(-15.0f, 0.0f, 0.0f, 1.0f);
        Shapes::box(0.34f, legHeight, 0.34f);
        glPopMatrix();
    }

    glTranslatef(0.0f, hubHeight, 0.0f);
    glRotatef(wheelAngle, 0.0f, 0.0f, 1.0f);

    glColor3f(0.88f, 0.70f, 0.24f);
    Shapes::box(0.68f, 0.68f, legSpreadZ * 2.4f);

    for (int i = 0; i < numSpokes; ++i) {
        const float aDeg = (360.0f / numSpokes) * i;

        glPushMatrix();
        glRotatef(aDeg, 0.0f, 0.0f, 1.0f);

        glColor3f(0.82f, 0.88f, 0.94f);
        for (float zOff : { -legSpreadZ * 0.75f, legSpreadZ * 0.75f }) {
            glPushMatrix();
            glTranslatef(radius * 0.5f, 0.0f, zOff);
            Shapes::box(radius, 0.15f, 0.15f);
            glPopMatrix();
        }

        glTranslatef(radius, 0.0f, 0.0f);
        glRotatef(-(wheelAngle + aDeg), 0.0f, 0.0f, 1.0f);

        if (i % 2 == 0) glColor3f(0.84f, 0.36f, 0.44f);
        else            glColor3f(0.24f, 0.70f, 0.82f);

        glTranslatef(0.0f, -0.55f, 0.0f);
        Shapes::box(1.0f, 0.88f, 1.3f);
        glPopMatrix();
    }

    glPopMatrix();
}void Zone3::drawKelpForest() const {
    static const float kelpColors[][3] = {
        { 0.12f, 0.54f, 0.26f },
        { 0.18f, 0.66f, 0.32f },
        { 0.26f, 0.72f, 0.36f },
        { 0.14f, 0.58f, 0.42f }
    };

    // Multi-blade organic kelp tufts along the edges of the paths
    for (int i = 0; i < 24; ++i) {
        float side = (i % 2 == 0) ? -2.35f : 2.35f;
        float z = -15.0f + (i / 2) * 2.5f;
        if (std::abs(z) < 2.5f) continue;

        float sway = std::sin(timeSec_ * 2.0f + i * 0.65f) * 9.0f;
        const float* col = kelpColors[i % 4];

        for (int b = 0; b < 3; ++b) {
            float h = 1.1f + ((i + b) % 3) * 0.55f;
            float ox = (b - 1) * 0.22f;
            float oz = ((b % 2) - 0.5f) * 0.18f;

            glPushMatrix();
            glTranslatef(side + ox, 0.0f, z + oz);
            glRotatef(sway + (b - 1) * 7.0f, 0.0f, 0.0f, 1.0f);
            glRotatef((b - 1) * 5.0f, 1.0f, 0.0f, 0.0f);
            glTranslatef(0.0f, h * 0.5f, 0.0f);

            glColor3f(col[0], col[1], col[2]);
            Shapes::box(0.14f, h, 0.08f);

            // Leafy tip
            glTranslatef(0.0f, h * 0.42f, 0.0f);
            glColor3f(col[0] * 1.15f, col[1] * 1.12f, col[2] * 1.05f);
            Shapes::box(0.24f, 0.35f, 0.06f);
            glPopMatrix();
        }
    }
}

void Zone3::drawOpaque() {
    glPushAttrib(GL_LIGHTING_BIT | GL_ENABLE_BIT | GL_CURRENT_BIT);
    applyZoneLighting();

    if (staticListReady_ && staticList_ != 0) {
        glCallList(staticList_);
    }

    const float rideAmb[4]  = { 0.18f, 0.22f, 0.26f, 1.0f };
    const float rideDiff[4] = { 0.88f, 0.90f, 0.92f, 1.0f };
    const float rideSpec[4] = { 0.65f, 0.75f, 0.85f, 1.0f };
    setMaterial(rideAmb, rideDiff, rideSpec, 48.0f);

    drawCarouselRide();
    drawPendulumRide();
    drawKelpForest();
    drawFerrisWheel();

    glPopAttrib();
}

void Zone3::drawTransparent() {
    glPushAttrib(GL_LIGHTING_BIT | GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
    applyZoneLighting();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    const float glassAmb[4]  = { 0.18f, 0.45f, 0.55f, 0.35f };
    const float glassDiff[4] = { 0.55f, 0.92f, 1.00f, 0.38f };
    const float glassSpec[4] = { 1.0f,  1.0f,  1.0f,  0.75f };
    setMaterial(glassAmb, glassDiff, glassSpec, 96.0f);

    // 1) Splash pool water surface (matched to new slide pool position)
    float ripple = std::sin(timeSec_ * 3.0f) * 0.04f;
    glPushMatrix();
    glTranslatef(9.5f, 0.34f + ripple, -1.9f);
    glColor4f(0.18f, 0.78f, 0.98f, 0.45f);
    Shapes::box(4.3f, 0.08f, 2.9f);
    glPopMatrix();

    // 2) Interactive spinning glass cube above the central reef
    float spin = timeSec_ * (45.0f + pulseBoost_);
    glPushMatrix();
    glTranslatef(0.0f, 3.8f, 0.0f);
    glRotatef(spin, 0.0f, 1.0f, 0.0f);
    glColor4f(0.60f, 0.92f, 1.00f, 0.38f);
    Shapes::box(1.6f, 1.6f, 1.6f);
    glPopMatrix();

    // 3) Rising underwater bubbles near the reef & paths
    glColor4f(0.75f, 0.95f, 1.0f, 0.34f);
    for (int i = 0; i < 14; ++i) {
        float bx = -8.0f + (i * 2.3f) - 10.0f * 0.0f;
        float bz = -6.0f + ((i * 5) % 9) * 2.2f;
        float by = std::fmod(timeSec_ * (0.9f + (i % 3) * 0.25f) + i * 0.7f, 6.5f) + 0.6f;
        float r  = 0.14f + (i % 3) * 0.07f;

        glPushMatrix();
        glTranslatef(bx, by, bz);
        Shapes::box(r, r, r);
        glPopMatrix();
    }

    glPopAttrib();
}

void Zone3::getColliders(std::vector<AABB>& out) const {
    // Central reef
    out.push_back(AABB::fromCenter({0.0f, 1.1f, 0.0f}, {2.8f, 2.2f, 2.8f}));

    // Kiosk walls (front +Z left open)
    out.push_back(AABB::fromCenter({-10.5f, 1.25f, -9.2f}, {3.8f, 1.25f, 0.3f}));
    out.push_back(AABB::fromCenter({-12.25f, 1.25f, -7.7f}, {0.3f, 1.25f, 3.0f}));
    out.push_back(AABB::fromCenter({-8.75f, 1.25f, -7.7f}, {0.3f, 1.25f, 3.0f}));// Slide tower pillars
    out.push_back(AABB::fromCenter({ 7.5f, 2.4f, -10.5f}, {0.4f, 2.4f, 0.4f}));
    out.push_back(AABB::fromCenter({11.5f, 2.4f, -10.5f}, {0.4f, 2.4f, 0.4f}));
    out.push_back(AABB::fromCenter({ 7.5f, 2.4f,  -8.0f}, {0.4f, 2.4f, 0.4f}));
    out.push_back(AABB::fromCenter({11.5f, 2.4f,  -8.0f}, {0.4f, 2.4f, 0.4f}));

    // Pendulum legs
    out.push_back(AABB::fromCenter({-1.8f, 2.85f, -9.5f}, {0.45f, 2.85f, 0.45f}));
    out.push_back(AABB::fromCenter({ 1.8f, 2.85f, -9.5f}, {0.45f, 2.85f, 0.45f}));

    // Carousel center column
    out.push_back(AABB::fromCenter({-10.5f, 1.9f, 9.5f}, {0.7f, 2.6f, 0.7f}));

    // Ferris wheel support base
    out.push_back(AABB::fromCenter({12.0f, 2.2f, 9.5f}, {1.4f, 2.2f, 2.2f}));
}

void Zone3::onInteract(const glm::vec3& localPos) {
    (void)localPos;
    pulseBoost_ = 220.0f;
}