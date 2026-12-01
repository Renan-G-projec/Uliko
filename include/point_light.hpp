// Ad Maiorem Dei Gloriam!
#pragma once

#include <glm/vec3.hpp>
#include <glad/gl.h>

struct PointLight
{
    glm::vec3 position {0.0f, 0.0f, 0.0f};
    glm::vec3 color {1.0f, 1.0f, 1.0f};
    GLfloat intensity {0.25f};
};
