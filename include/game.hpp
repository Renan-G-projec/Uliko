// Ad Maiorem Dei Gloriam!
#pragma once

#include "BulletCollision/BroadphaseCollision/btDbvtBroadphase.h"
#include "BulletCollision/CollisionDispatch/btCollisionConfiguration.h"
#include "BulletCollision/CollisionDispatch/btCollisionDispatcher.h"
#include "BulletCollision/CollisionShapes/btBoxShape.h"
#include "BulletCollision/CollisionShapes/btStaticPlaneShape.h"
#include "BulletDynamics/ConstraintSolver/btSequentialImpulseConstraintSolver.h"
#include "BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h"
#include "game_object.hpp"
#include "model_manager.hpp"
#include "object_registry.hpp"
#include "player.hpp"
#include "shader_manager.hpp"
#include "uliko_object.hpp"
#include "scene.hpp"
#include "bloom_drawer.hpp"
#include "input_manager.hpp"
#include "uliko_material.hpp"

#include <GLFW/glfw3.h>

#include <vector>

struct PhysicsWorld 
{
    btCollisionConfiguration* config {nullptr};
    btCollisionDispatcher* dispatcher {nullptr};
    btDbvtBroadphase* broadphase {nullptr};
    btSequentialImpulseConstraintSolver* solver {nullptr};

    btDiscreteDynamicsWorld* world {nullptr};
};

class Game
{
public:
    Game(glm::ivec2 screensize = {1280, 720});
    Game(const Game& other) = delete;
    ~Game();

    void run();

private:
    bool loadWindow();
    bool loadOpenGL();
    bool configurePhysics();
    bool loadMaterials();
    bool loadInputs();
    bool loadGeneralDependencies();
    bool loadShaders();
    bool loadFloor();
    bool loadObjects();

    void drawFloor();

    void update(float dt);
    void draw();

    GLFWwindow* pWindow {nullptr};

    PhysicsWorld mPhysicsWorld;

    glm::ivec2 mScreensize;
    Mesh* pScreenMesh {nullptr};

    Mesh* pFloorMesh {nullptr};
    btStaticPlaneShape mFloorShape{{0.0f, 1.0f, 0.0f}, 0.0f};
    btRigidBody mFloorBody {0.0f, nullptr, &mFloorShape};

    // Ok so it needs to be a pointer because c++ doesnt let we instantiate those after the constructor and opengl is onlu loaded later
    UlikoMaterialRegistry* pMaterialRegistry {nullptr};
    ObjectRegistry* pObjectRegistry {nullptr};
    InputManager* pInputManager {nullptr};
    BloomDrawer* pBloomDrawer {nullptr};

    ShaderManager mShaderManager;
    ModelManager mModelManager;

    Scene mScene;
    btBoxShape mBoxShape{{0.5f, 0.5f, 0.5f}};

    std::vector<GameObject> mObjects;
    std::vector<UlikoObject> mUlikoObjects;

    Player mPlayer;

};
