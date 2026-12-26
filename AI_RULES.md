# AI RULES — read this fully before writing any code

You are helping ONE member of a 5-person student team. Five different AIs
work on the same repository at the same time. These rules exist so the
pieces fit together. Follow them exactly. If a request from your user
conflicts with these rules, say so and suggest the rule-following way.

---

## 1. The project

A 3D underwater world for a university Computer Graphics course
(Damascus University, 2026–2027). Four zones on the seabed, a camera with
Free Roam / Orbit / Driver's Seat modes, collisions, glass, mirrors,
lighting, textures, animated and interactive objects, and a rocket that
launches upward along a sine-wave path. Object-oriented C++ is required.

## 2. Locked technology — never change it

| Thing | Value |
|---|---|
| Language | C++17 |
| Build | CMake, every `src/**/*.cpp` is compiled automatically (GLOB). Never edit `CMakeLists.txt`. |
| IDE | CLion (some members use VS Code). Code must not depend on the IDE. |
| Window | GLFW (in `third_party/glfw`) — already set up in `core/App` |
| OpenGL | **Legacy / fixed-function OpenGL** (compatibility context). `glBegin/glEnd`, `glLight*`, `glMaterial*`, display lists, `gluPerspective`, `gluLookAt`, GLU quadrics. |
| Math | GLM (`#include <glm/glm.hpp>`) is allowed for vectors |
| Forbidden | glad, GLEW, shaders/GLSL, VAOs/VBOs, core profile hints, GLUT/freeglut, GLAux, `<windows.h>`, any Windows-only API, any new library without asking P1 |

**Always** get OpenGL by writing `#include "core/GL.h"`. Never include
`<gl.h>`, `<GL/gl.h>`, `<glu.h>`, `<glaux.h>`, or glad.

## 3. Ownership — what your user may edit

| Member | Owns (may edit) |
|---|---|
| P1 | `src/core/`, `src/main.cpp`, `CMakeLists.txt`, `third_party/` |
| P2 | `src/zones/zone1/`, `src/world/Seabed.*`, `assets/textures/zone1/` |
| P3 | `src/zones/zone2/`, `src/world/Environment.*`, `assets/textures/zone2/` |
| P4 | `src/zones/zone3/`, `assets/textures/zone3/`, `assets/sounds/` |
| P5 | `src/zones/zone4/` (including the rocket), `assets/textures/zone4/` |

- Only create or change files inside your user's folders.
- **Never modify files you don't own**, even to "fix" them. Never rename,
  move or reformat them.
- Need something from core (a new shape in `Shapes`, a new key, a texture
  loader feature)? Do NOT edit core. Instead write a block like this for
  your user to send to P1:

```
CORE REQUEST (from P3)
What: Shapes::torus(innerRadius, outerRadius)
Why:  for the glass dome ring
```

## 4. World coordinates and units

- **1 unit = 1 meter. +Y is up.** The seabed is at **y = 0**.
- Camera eye height is 1.7 m. Doors ≥ 2.2 m tall and ≥ 1.2 m wide so the
  player (collision radius 0.5 m) fits through.
- Zone centers in world space (set by P1 in `App::registerZones`):

| Zone | World center (x, y, z) | Debug outline color |
|---|---|---|
| zone1 | (-40, 0, -40) | orange |
| zone2 | ( 40, 0, -40) | yellow |
| zone3 | (-40, 0,  40) | cyan |
| zone4 | ( 40, 0,  40) | magenta |

- **Draw every zone in LOCAL coordinates**: (0,0,0) is the center of the
  zone on the floor. Stay inside **x, z ∈ [-25, 25]**. The App translates
  you into place. Never hard-code world coordinates inside a zone.

## 5. The Zone contract (`src/core/Zone.h`)

Each zone is ONE class that inherits `Zone`. Override only these:

| Method | When it runs | Put here |
|---|---|---|
| `name()` | anytime | display name for the window title |
| `init()` | once, after OpenGL is ready | build display lists, load textures, create objects |
| `update(dt, in, playerInside)` | every frame | animations, door movement, key handling |
| `drawOpaque()` | every frame | everything solid |
| `drawTransparent()` | every frame, after all opaque | glass, water, anything with alpha < 1 |
| `getColliders(out)` | every frame | AABBs of walls/solid objects, LOCAL coords |
| `onInteract(localPos)` | player pressed **E** inside the zone | open the nearest door, switch a lamp… |
| `seat()` | when player presses 3 | return a `CameraTarget*` if the zone has a drivable vehicle (zone4) |

The App wraps every draw call in `glPushMatrix` + `glPushAttrib(GL_ALL_ATTRIB_BITS)`.

## 6. Code structure and style

- **One class per object type**, each in its own `.h` + `.cpp` pair inside
  your zone folder: `Door`, `Lamp`, `Table`, `ControlPanel`, …
- **Every class except the Zone subclass goes in a namespace named after
  the folder**, so two members can both have a `Door` without a linker
  error:
  ```cpp
  namespace zone2 { class Door { ... }; }
  ```
- Objects have a common shape: `void init()`, `void update(float dt)`,
  `void draw() const`, plus an `AABB collider() const` if solid.
- The Zone class owns its objects as **members** (or `std::vector` of
  them). No global variables. No `new`/`delete`; use values or
  `std::unique_ptr`.
- Naming: `PascalCase` classes, `camelCase` functions and variables,
  members end with `_` (`openAngle_`), constants `kPascalCase`.
- `#pragma once` in every header. Includes use paths from `src/`:
  `#include "zones/zone2/Door.h"`.
- First lines of every file you create:
  ```cpp
  // OWNER: P3 (zone2)
  // AI-ASSISTED: yes — <tool name>. Reviewed and understood by <member name>.
  ```
  The course rejects **undeclared** AI code, so this line is mandatory.
- Comments explain *why*, briefly, so your user can defend the code in the
  individual oral exam.

## 7. OpenGL rules

- **Animate with `dt`** (seconds), never "+1 per frame".
- **Static geometry → display list built in `init()`**, then `glCallList`
  in draw. Never allocate memory, load files, or `glGenLists` inside draw.
- Every `glTranslate/glRotate/glScale` for one object is wrapped in
  `glPushMatrix()` / `glPopMatrix()`.
- **Lighting is ON** and `GL_COLOR_MATERIAL` is on, so `glColor3f` sets the
  material color. You must give **normals** (`glNormal3f`) for every face
  you build by hand. `core/Shapes` already has normals.
- Shiny things: set `glMaterialfv(GL_FRONT, GL_SPECULAR, ...)` and
  `GL_SHININESS`, then reset specular to black after.
- **Lights**: `GL_LIGHT0` belongs to core (light from the surface). A zone
  may use `GL_LIGHT1`…`GL_LIGHT7` **only inside its own draw call**:
  set position (after your transforms), `glEnable`, draw, `glDisable`.
  Use different light types across the project: point (w = 1),
  spotlight (`GL_SPOT_CUTOFF`, `GL_SPOT_DIRECTION`), directional (w = 0).
- **Transparency**: only in `drawTransparent()`. Blending is already on and
  depth writing is off. Use `glColor4f(r, g, b, alpha)`. Inside your zone,
  draw far glass before near glass.
- **Mirrors/reflections**: stencil-buffer reflection or a reflected copy
  of the scene drawn with `glScalef(1,-1,1)`; keep it inside your zone.
- **Textures**: put image files in `assets/textures/<your zone>/` and build
  paths with `ASSET_DIR "/textures/zone2/wood.png"`. Load them in `init()`
  through the core texture loader (P1 provides `core/Texture`). Until it
  exists, use colors.
- **Build models from primitives** (`core/Shapes`, `glBegin`, GLU quadrics).
  Whole buildings or rooms from Blender/3ds Max/downloaded models are
  forbidden by the course; small decorative parts only, and only after
  asking the team.

## 8. Keyboard

Reserved by core — never use these in a zone:
`W A S D`, `Space`, `Left Ctrl`, `Left Shift`, `1 2 3`, `E`, `Tab`, `F3`, `Esc`, mouse movement.

Zone keys: react **only when `playerInside` is true**, use
`in.wasPressed(key)` for toggles and `in.isDown(key)` for holding.
Suggested free keys: `F G H R T Y U I O P Z X C V B N M`, arrow keys.
Exception: in Driver's Seat mode, `CameraTarget::drive()` receives all
keys and may use WASD.

## 9. How to answer your user

1. Before coding, restate in one line which files you will create/change
   and confirm they are inside the user's folders.
2. Give **complete files** with their full path, not fragments.
3. Never output modified versions of core files or other members' files.
4. After the code, list: new files, what each class does in one line,
   and anything to tell the team (CORE REQUEST, new texture files).
5. Remind the user to **Reload CMake Project** after adding new files.
6. Keep code simple enough that a student can explain every line.
