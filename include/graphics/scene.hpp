// Ad Maiorem Dei Gloriam!
#pragma once

#include <vector>
#include <glad/gl.h>
#include <glm/vec3.hpp>

#include "graphics/light.hpp"

struct Scene 
{
    // Global lighst
    glm::vec3 ambientColor {1.0f, 1.0f, 1.0f};
    GLfloat ambientIntensity {0.25f};

    std::vector<DirectionalLight> directionalLights;
    std::vector<PointLight> pointLights;
};
