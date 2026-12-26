# Libraries (committed to Git so everyone builds offline)

Copy these folders here from your working OpenGL project (or download once):

```text
third_party/
├── glfw/          ← glfw-3.4 source; glfw/CMakeLists.txt must exist
└── glm/
    └── glm/       ← glm/glm.hpp must exist
```

Planned (P1 adds when textures start):

```text
└── stb/
    └── stb_image.h   ← single-header image loader for core/Texture
```

The course requires all used libraries to be inside the submitted repository.
