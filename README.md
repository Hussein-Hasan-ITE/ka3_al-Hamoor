# Underwater World — Computer Graphics Project 2026–2027

Legacy OpenGL + GLFW, C++17, CMake. Five members, four zones.

## Setup (everyone, once)

1. Clone the repository and open the folder in CLion (or VS Code with the
   CMake Tools extension).
2. Make sure `third_party/glfw` and `third_party/glm` exist (see
   `third_party/README.md`).
3. **Tools > CMake > Reset Cache and Reload Project**, then Run `app`.

You should see blue water, a sand floor, a grid, a **red X axis** and a
**blue Z axis** through the center, and four colored squares, one per zone,
each with a marker box and a spinning glass cube.

### Controls

| Key | Action |
|---|---|
| Mouse | Look around (Tab frees/captures the mouse) |
| W A S D | Move (in Orbit mode: pan) |
| Space / Left Ctrl | Up / down |
| Left Shift | Move 3× faster |
| 1 / 2 / 3 | Free roam / Orbit / Driver's seat |
| Scroll | Zoom (Orbit) |
| E | Interact with the zone you are standing in |
| F3 | Toggle debug view (grid, axes, zone outlines, red collision boxes) |
| Esc | Quit |

The window title shows the camera mode, current zone and position.

## Who does what

| Member | Main work | Also owns |
|---|---|---|
| **P1** | Core engine: window, camera (3 modes), input, collision, shared shapes, texture loader, lighting setup, merging, final report and video | `src/core`, `CMakeLists.txt`, `third_party` |
| **P2** | Zone 1 | Seabed terrain outside the zones (rocks, sand, trenches): `src/world/Seabed` |
| **P3** | Zone 2 | Underwater atmosphere: water color, fog, light rays, bubbles: `src/world/Environment` |
| **P4** | Zone 3 | Sounds that change by zone (extra requirement) |
| **P5** | Zone 4 | Rocket launch pad + rocket on a sine-wave path; the drivable vehicle (Driver's seat) |

### What each zone is

| Zone | Option 1: research lab | Option 2: fantasy town |
|---|---|---|
| zone1 | Central control room (screens, gauges, controls) | Houses (pineapple house, rock house); one with full interior |
| zone2 | Glass biology dome (spherical glass, sea life inside) | Restaurant + square (kitchen, tables, cashier) |
| zone3 | Shipwreck / sunken submarine (inside + outside, mechanical parts) | Amusement park and coral reef (water rides) |
| zone4 | Launch & dive platform (equipment, spotlights) + rocket | Harbor with moving boats + rocket |

### Every zone owner must deliver

- [ ] Built by hand from primitives, with an **interior** that you can walk into
- [ ] At least one **interactive** part (E key or zone key): door, curtain, lamp…
- [ ] At least one **animation** (door opening, rotating part, moving object)
- [ ] At least one **light** of its own (point, spot, or directional; vary across zones)
- [ ] **Glass / transparent** surfaces (windows, dome, tanks)
- [ ] **Textures** on main surfaces (after P1 adds `core/Texture`)
- [ ] **Colliders** for walls and big objects (check with F3)
- [ ] Classes for objects (OOP), display lists for static geometry
- [ ] One mirror/reflective surface somewhere in the project (agree who)
- [ ] 2+ screenshots of your zone and your part of the report

## Rules for your AI

Every member's AI must follow **`AI_RULES.md`**.

- **Claude Code**: reads `CLAUDE.md` automatically, which loads `AI_RULES.md`.
- **Cursor / Codex / other agents**: read `AGENTS.md`, which points to it.
- **Claude.ai, ChatGPT, Gemini (chat)**: create a Project and add
  `AI_RULES.md` and `src/core/Zone.h` as project files/instructions, or
  paste them at the start of every new chat.

### Kick-off message to paste into your AI

```
I am P3 in this team. I own src/zones/zone2/ and src/world/Environment.*.
Our project uses Option 1, so zone2 is the glass biology dome.
Follow AI_RULES.md strictly. Attached: AI_RULES.md, src/core/Zone.h,
src/core/Shapes.h, src/zones/zone2/Zone2.h and Zone2.cpp.
First task: <describe what you want>.
```

## Git workflow

1. `main` always builds. Nobody pushes directly to `main` except P1.
2. Each member works on a branch: `p2-zone1`, `p3-zone2`, …
3. Commit only files inside the folders you own.
4. `git pull origin main` into your branch at least once a day.
5. Open a Pull Request; P1 merges it after checking that it builds and
   runs.
6. Need a core change? Send P1 a `CORE REQUEST` (format in `AI_RULES.md`).
7. Log AI help in `AI_USAGE.md`.

## Schedule (discussion is in the first week of January 2027)

| Date | Milestone |
|---|---|
| Dec 26–27 | P1 pushes this skeleton; everyone builds it and sees the axes |
| Dec 27–30 | Zones: shells, interiors, colliders, lights. P1: textures, Driver's seat test with P5 |
| Dec 31 | Everything merged into `main`; fix what breaks |
| Jan 1 | Feature freeze. Polish, screenshots (10+) |
| Jan 2–3 | PDF report, demo video (≤ 5 min), final GitHub push |

Everyone must understand their own code: **the discussion and the grade are individual.**

## Project layout

```text
src/
├── main.cpp
├── core/            P1 — App, Camera, Input, Zone, Collision, Shapes, DebugDraw
├── world/           Seabed (P2), Environment (P3)
└── zones/
    ├── zone1/       P2
    ├── zone2/       P3
    ├── zone3/       P4
    └── zone4/       P5 (+ rocket)
assets/
├── textures/zone1..zone4/
└── sounds/
third_party/         glfw, glm (committed)
```

## P1 to-do after the skeleton

- [ ] `core/Texture` (stb_image in `third_party/stb`)
- [ ] Test Driver's seat with P5's vehicle
- [ ] Sound library for P4 (e.g. miniaudio, single header) if the team does sounds
- [ ] Report template (sections per member) and video script
