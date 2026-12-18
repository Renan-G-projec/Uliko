// Ad Maiorem Dei Gloriam!
#pragma once

#include "BulletCollision/BroadphaseCollision/btDbvtBroadphase.h"
#include "BulletCollision/CollisionDispatch/btCollisionConfiguration.h"
#include "BulletCollision/CollisionDispatch/btCollisionDispatcher.h"
#include "BulletDynamics/ConstraintSolver/btSequentialImpulseConstraintSolver.h"
#include "BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h"
#include "game_object.hpp"
#include "player.hpp"
#include "uliko_object.hpp"
#include "scene.hpp"
#include "bloom_drawer.hpp"
#include "input_manager.hpp"
#include "uliko_material.hpp"

#include <GLFW/glfw3.h>

#include <vector>

struct PhysicsWorld 
{
    btCollisionConfiguration* config;
    btCollisionDispatcher* dispatcher;
    btDbvtBroadphase* broadphase;
    btSequentialImpulseConstraintSolver* solver;

    btDiscreteDynamicsWorld* world;
};

class Game
{
public:
    Game(glm::ivec2 screensize = {1280, 720});
    Game(const Game& other) = delete;
    ~Game();

    void run();

private:
    void loadWindow();
    void loadOpenGL();
    void configurePhysics();
    void loadMaterials();
    void loadInputs();
    void loadGeneralDependencies();
    void loadShaders();
    void loadScreenRect();

    void update(float dt);
    void draw();

    GLFWwindow* pWindow {nullptr};

    PhysicsWorld mPhysicsWorld;

    glm::ivec2 mScreensize;
    Mesh* pScreenMesh;
    Shader* pScreenShader;

    // Ok so it needs to be a pointer because c++ doesnt let we instantiate those after the constructor and opengl is onlu loaded later
    UlikoMaterialRegistry* pMaterialRegistry;
    InputManager* pInputManager;
    BloomDrawer* pBloomDrawer;

    Scene mScene;

    std::vector<GameObject> mObjects;
    std::vector<UlikoObject> mUlikoObjects;

    Player mPlayer;

};
