// Ad Maiorem Dei Gloriam!
#pragma once

#include <vector>

#include <BulletCollision/CollisionShapes/btCollisionShape.h>
#include <BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h>

#include "game_object.hpp"
#include "graphics/render_material.hpp"
#include "graphics/model_manager.hpp"
#include "graphics/shader_manager.hpp"

class Map : GameObject
{
public:
    Map(const int numTrees = 10);

    Map(const Map& other) = delete;

    ~Map();

    virtual void update(float dt) override {};
    virtual void draw(const Scene& scene, const PerspectiveCamera& camera, Shader* optionalShader = nullptr) override;

    void setup(btDiscreteDynamicsWorld& world, ShaderManager& shaderManager, ModelManager& ModelManager);

private:
    btStaticPlaneShape mFloorShape {{0.0f, 1.0f, 0.0f}, 0.0f};
    RenderMaterial* pFloorMaterial {nullptr};
    Mesh* pFloorMesh {nullptr};
    
    const int mNumTrees;
    std::vector<GameObject> mObjects;
    btBoxShape mTreeShape {{0.0f, 0.0f, 0.0f}};

    void populateTrees(btDiscreteDynamicsWorld& world, ShaderManager& shaderManager, ModelManager& modelManager);
};

