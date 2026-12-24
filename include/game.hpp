// Ad Maiorem Dei Gloriam!
#pragma once

#include <vector>

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>

#include "graphics/model_manager.hpp"
#include "graphics/shader_manager.hpp"
#include "graphics/bloom_drawer.hpp"
#include "graphics/scene.hpp"

#include "game_object.hpp"
#include "map.hpp"
#include "player.hpp"
#include "input_manager.hpp"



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
    bool loadInputs();
    bool loadGeneralDependencies();
    bool loadShaders();
    bool loadObjects();

    void update(float dt);
    void draw();

    GLFWwindow* pWindow {nullptr};

    PhysicsWorld mPhysicsWorld;

    glm::ivec2 mScreensize;
    Mesh* pScreenMesh {nullptr};
    Map mMap;

    // Ok so it needs to be a pointer because c++ doesnt let we instantiate those after the constructor and opengl is onlu loaded later
    InputManager* pInputManager {nullptr};
    BloomDrawer* pBloomDrawer {nullptr};

    ShaderManager mShaderManager;
    TextureManager mTextureManager;
    ModelManager mModelManager{mTextureManager, mShaderManager};

    Scene mScene;
    btBoxShape mBoxShape{{0.5f, 0.5f, 0.5f}};

    std::vector<GameObject*> mObjects;

    Player mPlayer;

};
