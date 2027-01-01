// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#include "zones/zone1/Textures.h"
#include <cstdlib>
#include <cmath>

namespace zone1 {
GLuint makeTexture(Pattern pattern) {
    constexpr int kSize = 128;
    static unsigned char pixels[kSize * kSize];
    for (int y = 0; y < kSize; ++y)
        for (int x = 0; x < kSize; ++x) {
            int noise = std::rand() % 30;
            int v = 0;
            switch (pattern) {
            case Pattern::Rock:       // large soft blotches plus grain
                v = 190 + int(35 * std::sin(x * 0.196f) * std::sin(y * 0.147f + std::sin(x * 0.098f))) + noise;
                break;
            case Pattern::Wood:       // wavy grain lines
                v = 200 + int(40 * std::sin(y * 0.589f + 2.0f * std::sin(x * 0.098f))) + noise / 2;
                break;
            case Pattern::Stone: {    // blocks with dark joints, rows shifted
                int shifted = (x + (y / 32 % 2) * 32) % 64;
                v = (y % 32 < 3 || shifted < 3) ? 120 : 205 + noise;
                break;
            }
            case Pattern::Pineapple: {  // one bumpy diamond per tile
                int d = std::abs(x - 64) + std::abs(y - 64);
                v = d < 10 ? 120 : d > 58 ? 195 + noise : 255 - d / 2;
                break;
            }
            }
            pixels[y * kSize + x] = static_cast<unsigned char>(v > 255 ? 255 : v);
        }
    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_LUMINANCE, kSize, kSize, GL_LUMINANCE, GL_UNSIGNED_BYTE, pixels);
    return id;
}
}
