cmake_minimum_required(VERSION 3.20)
project(UnderwaterWorld C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------- Libraries (all local, no internet needed) ----------
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/glfw)

find_package(OpenGL REQUIRED)

# ---------- Our code ----------
# Every .cpp under src/ is picked up automatically, so nobody has to
# edit this file when adding a new class (avoids merge conflicts).
# After adding or removing a file: Tools > CMake > Reload CMake Project.
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(app ${PROJECT_SOURCES})

target_include_directories(app PRIVATE
        src
        third_party/glm)

target_link_libraries(app PRIVATE glfw OpenGL::GL OpenGL::GLU)

# Assets are loaded relative to this folder, wherever the program is run from.
target_compile_definitions(app PRIVATE ASSET_DIR="${CMAKE_SOURCE_DIR}/assets")
