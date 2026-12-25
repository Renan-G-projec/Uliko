// Ad Maiorem Dei Gloriam!
#include "objects/basic_platform.hpp"
#include "iostream"
BasicPlatform::BasicPlatform(glm::vec3 position, ModelManager& modelManager)
    : GameObject(position, glm::vec3{20.0f, 20.0f, 20.0f}, glm::vec3{0.0f}, 0.0f, &mShape, nullptr)
{
    pModel = modelManager.getModel("assets/models/block-grass-low.obj");

    glm::vec3 dimensions = (pModel->maxBoundaries - pModel->minBoundaries) * mScale / 2.0f;

    mShape.setImplicitShapeDimensions({dimensions.x , dimensions.y * 2.0f, dimensions.z});
}