// Ad Maiorem Dei Gloriam!
#pragma once

#include <glm/vec3.hpp>

struct Scene 
{
    // Global lighst
    glm::vec3 ambientColor {1.0f, 1.0f, 1.0f};
    float ambientIntensity {0.25f};
};
