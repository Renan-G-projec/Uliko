// Ad Maiorem Dei Gloriam!
#include "map.hpp"
#include "game_object.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "graphics/model_manager.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <new>

Map::Map(const int numTrees)
    :   GameObject(&mFloorShape),
        mNumTrees{numTrees}
{
    mObjects.reserve(numTrees);
}

Map::~Map()
{
    delete pFloorMesh;
    delete pFloorMaterial;
}

void Map::setup(btDiscreteDynamicsWorld& world, ShaderManager& shaderManager, ModelManager& modelManager)
{
    assert(shaderManager.getShader("solid_color") != nullptr && "Error: solid_color shader is not registered in shaderManager.");

    world.addRigidBody(&mBody);

    std::vector<GLfloat> floorVertices =
    {
        -100.0f, 0.0f, -100.0f, 0.0f, 1.0f, 0.0f,
        100.0f, 0.0f, -100.0f, 0.0f, 1.0f, 0.0f,
        -100.0f, 0.0f, 100.0f, 0.0f, 1.0f, 0.0f,
        100.0f, 0.0f, 100.0f, 0.0f, 1.0f, 0.0f
    };

    std::vector<GLuint> floorIndices =
    {
        0, 1, 2,
        1, 3, 2
    };

    VAO floorVao;
    floorVao.bind();

    VBO floorVbo{floorVertices};
    floorVbo.bind();

    EBO floorEbo{floorIndices};
    floorEbo.bind();

    floorVao.defineAttribute(0, 3, GL_FLOAT, 6 * sizeof(GLfloat), reinterpret_cast<void*>(0));
    floorVao.defineAttribute(1, 3, GL_FLOAT, 6 * sizeof(GLfloat), reinterpret_cast<void*>(3 * sizeof(GLfloat)));

    pFloorMaterial = new (std::nothrow) RenderMaterial({0.2f, 0.8f, 0.35f}, nullptr, shaderManager.getShader("solid_color"), 32, 32);
    pFloorMesh = new (std::nothrow) Mesh(std::move(floorVao), std::move(floorVbo), std::move(floorEbo), floorIndices.size());

    populateTrees(world, shaderManager, modelManager);
}

void Map::draw(const Scene& scene, const PerspectiveCamera& camera, Shader* optionalShader)
{
    pFloorMaterial->use(scene);
    pFloorMaterial->getShader()->setMat4("uModel", glm::mat4(1.0f));
    pFloorMaterial->getShader()->setMat4("uCamera", camera.getMatrix());
    pFloorMaterial->getShader()->setVec3("uViewerPos", camera.position);
    pFloorMesh->draw();

    for (GameObject& object : mObjects) object.draw(scene, camera, optionalShader);
}

void Map::populateTrees(btDiscreteDynamicsWorld& world, ShaderManager& shaderManager, ModelManager& modelManager)
{
    Model& model = modelManager.getModel("assets/models/tree.fbx");
    int size = std::sqrt(mNumTrees);
    int rest = mNumTrees % size;

    glm::vec3 modelBox = (model.maxBoundaries - model.minBoundaries) * glm::vec3(0.5f, 1.0f, 0.5f);
    mTreeShape.setImplicitShapeDimensions({modelBox.x, modelBox.y, modelBox.z});

    for (int x = 0; x < size; ++x)
    {
        for (int y = 0; y < size; ++y)
        {
            mObjects.emplace_back(&model, pFloorMaterial, 0.0f, &mTreeShape);
            mObjects.back().setPosition({100.0f - 200.0f * x, 0.0f, 100.0f - 200.0f * y});
            world.addRigidBody(mObjects.back().getBody());
        }
    }
}
