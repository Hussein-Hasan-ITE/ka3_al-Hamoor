// OWNER: P2 (zone1)
// AI-ASSISTED: yes - Claude. Review pending: Baraa.
#pragma once
#include "core/GL.h"

namespace zone1 {
// Textures painted by code, so no image files or loader are needed.
// They are grey patterns: glColor3f still chooses the surface color.
enum class Pattern { Rock, Wood, Stone, Pineapple };
GLuint makeTexture(Pattern pattern);   // call outside glNewList
}
