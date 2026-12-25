// Ad Maiorem Dei Gloriam!
#pragma once

#include "game_object.hpp"
#include "graphics/model_manager.hpp"

class BasicPlatform : public GameObject
{
public:
    BasicPlatform(glm::vec3 position, ModelManager& modelManager);

private:
    btBoxShape mShape{{0.0f, 0.0f, 0.0f}};
};
