# Ad Maiorem Dei Gloriam!
cmake_minimum_required(VERSION 3.12)

project(Uliko)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetching the contents
include(FetchContent)

set(GLFW_BUILD_EXAMPLES OFF)
set(GLFW_BUILD_TESTS OFF)
set(GLFW_BUILD_DOCS OFF)
set(GLFW_BUILD_WAYLAND OFF)
fetchcontent_declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG master
)

fetchcontent_declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG master
)


fetchcontent_declare(
    bullet3
    GIT_REPOSITORY https://github.com/bulletphysics/bullet3.git
    GIT_TAG master
)

set(bullet3_BUILD_CPU_DEMOS OFF)
set(bullet3_BUILD_EXTRAS OFF)

fetchcontent_makeavailable(glfw glm bullet3)

# Actual compiling
add_executable(Uliko)

find_package(OpenGL REQUIRED)
find_package(assimp REQUIRED)

target_sources(Uliko PRIVATE
    src/main.cpp

    src/vao.cpp
    src/vbo.cpp
    src/ebo.cpp
    src/shader.cpp
    src/texture.cpp
    src/material.cpp
    src/transition_material.cpp
    src/mesh.cpp
    src/camera.cpp
    src/model_loader.cpp
    src/game_object.cpp
    src/uliko_object.cpp
    src/object_registry.cpp
    src/fbo.cpp
    src/bloom_drawer.cpp
    src/input_manager.cpp
    src/game.cpp
    src/uliko_material.cpp
    src/player.cpp
    src/model_manager.cpp
    src/shader_manager.cpp

    external/stb/stb_image.cpp
    external/glad/src/gl.c
)

target_include_directories(Uliko PRIVATE
    "include"
    "external/glad/include"
    "external/stb"
    "${bullet3_SOURCE_DIR}/src"
)

target_link_libraries(
    Uliko PRIVATE
    glfw
    glm
    assimp
    BulletDynamics
    BulletCollision
    LinearMath
    OpenGL::GL
)
