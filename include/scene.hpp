// Ad Maiorem Dei Gloriam!
#pragma once

#include <glad/gl.h>
#include <glm/vec3.hpp>

struct Scene 
{
    // Global lighst
    glm::vec3 ambientColor {1.0f, 1.0f, 1.0f};
    GLfloat ambientIntensity {0.25f};
};
