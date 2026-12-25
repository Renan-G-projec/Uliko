// Ad Maiorem Dei Gloriam!
#include "game.hpp"

#include <iostream>
#include <new>

#include <glm/glm.hpp>
#include <BulletCollision/BroadphaseCollision/btDbvtBroadphase.h>
#include <BulletCollision/CollisionDispatch/btCollisionDispatcher.h>
#include <BulletDynamics/ConstraintSolver/btSequentialImpulseConstraintSolver.h>
#include <BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h>

#include "BulletCollision/CollisionShapes/btBoxShape.h"
#include "graphics/bloom_drawer.hpp"
#include "graphics/render_material.hpp"

#include "game_object.hpp"
#include "objects/basic_platform.hpp"
#include "input_manager.hpp"

Game::Game(glm::ivec2 screensize)
    : mScreensize{screensize}
{};

Game::~Game()
{
    // If anyoone is reading this, i know i should use smart pointers, but it is not needed at this scope and im too lazy today :p

    std::cout << "Game: Unloading general dependencies...\n";
    delete pBloomDrawer;
    delete pScreenMesh;

    std::cout << "Game: Deleting Inputs...\n";
    delete pInputManager;

    std::cout << "Game: Deleting physics structures...\n";
    delete mPhysicsWorld.world;
    delete mPhysicsWorld.solver;
    delete mPhysicsWorld.broadphase;
    delete mPhysicsWorld.dispatcher;
    delete mPhysicsWorld.config;

    std::cout << "Game: Destroying window and opengGL context...\n";
    glfwDestroyWindow(pWindow);
    glfwTerminate();
}

bool Game::loadWindow()
{
    std::cout << "Game: Creating window...\n";

    if (glfwInit() != GLFW_TRUE)
    {
        std::cerr << "Error: Could not initialize GLFW\n";
        return false;
    }

    GLFWwindow *window = glfwCreateWindow(mScreensize.x, mScreensize.y, "Uliko", NULL, NULL);
    if (!window)
    {
        std::cerr << "Error: Could not initialize window\n";
        return false;
    }
    glfwSwapInterval(true);

    pWindow = window;
    return true;
}

bool Game::loadOpenGL()
{
    std::cout << "Game: Creating opengGL context...\n";

    glfwMakeContextCurrent(pWindow);

    bool success = gladLoadGL(glfwGetProcAddress);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    return success;
}

bool Game::loadGeneralDependencies()
{
    std::cout << "Game: Loading General Dependencies...\n";

    // std::array would be better but a microoptimization (?)
    std::vector<GLfloat> screenVertices =
    {
        -1.0f, -1.0f,
        1.0f, -1.0f,
        -1.0f, 1.0f,
        1.0f, 1.0f,
    };

    std::vector<GLuint> screenIndices = 
    {
        0, 1, 2,
        2, 1, 3
    };

    VAO screenVao;
    screenVao.bind();
    VBO screenVbo{screenVertices};
    screenVbo.bind();
    EBO screenEbo{screenIndices};
    screenEbo.bind();

    // The shader only needs vec2
    screenVao.defineAttribute(0, 2, GL_FLOAT, 2 * sizeof(GLfloat), NULL);

    pScreenMesh = new (std::nothrow) Mesh(std::move(screenVao), std::move(screenVbo), std::move(screenEbo), screenIndices.size());

    mShaderManager.loadShader("screen_shader", "assets/shaders/screen.vert", "assets/shaders/screen.frag");

    pBloomDrawer = new (std::nothrow) BloomDrawer(mScreensize, *pScreenMesh, mShaderManager.getShader("screen_shader"), "assets/shaders/blur_mask.vert", "assets/shaders/blur_mask.frag", "assets/shaders/screen.vert", "assets/shaders/blur.frag");

    bool success = (pScreenMesh && pBloomDrawer);
    return success;
}

bool Game::configurePhysics()
{
    std::cout << "Game: Configuring physics...\n";
    
    // In fail, all of the unnalocated will be nullptr, which is safe to delete anyways
    // std::nothrow cannot be used in some bullet classes as they overload new
    mPhysicsWorld.config = new (std::nothrow) btDefaultCollisionConfiguration();
    if (!mPhysicsWorld.config) return false;

    mPhysicsWorld.dispatcher = new (std::nothrow) btCollisionDispatcher(mPhysicsWorld.config);
    if (!mPhysicsWorld.dispatcher) return false;
    
    mPhysicsWorld.broadphase = new (std::nothrow) btDbvtBroadphase{};
    if (!mPhysicsWorld.broadphase) return false;

    mPhysicsWorld.solver = new btSequentialImpulseConstraintSolver();
    if (!mPhysicsWorld.solver) return false;

    mPhysicsWorld.world = new btDiscreteDynamicsWorld{mPhysicsWorld.dispatcher, mPhysicsWorld.broadphase, mPhysicsWorld.solver, mPhysicsWorld.config};
    if (!mPhysicsWorld.world) return false;

    mPhysicsWorld.world->setGravity({0.0f, -9.8f, 0.0f});

    return true;
}

bool Game::loadInputs()
{
    std::cout << "Game: Loading inputs...\n";
    pInputManager = new (std::nothrow) InputManager(pWindow);

    bool success = pInputManager != nullptr;
    return success;
}

bool Game::loadShaders()
{
    std::cout << "Game: Loading Shaders...\n";

    mShaderManager.loadShader("default", "assets/shaders/main.vert", "assets/shaders/main.frag");
    mShaderManager.loadShader("solid_color", "assets/shaders/untextured.vert", "assets/shaders/untextured.frag");
    mShaderManager.loadShader("border", "assets/shaders/border.vert", "assets/shaders/border.frag");
    mShaderManager.loadShader("transition", "assets/shaders/main.vert", "assets/shaders/transition.frag");

    bool success = 
        mShaderManager.getShader("default") && 
        mShaderManager.getShader("solid_color") && 
        mShaderManager.getShader("border") &&
        mShaderManager.getShader("transition");

    return success;
}

bool Game::loadObjects()
{
    std::cout << "Game: Loading Objects...\n";
    
    mObjects.emplace_back(new BasicPlatform({0.0f, 0.0f, 12.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({2.0f, 0.0f, -5.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({-3.0f, 0.0f, 1.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({10.0f, 0.0f, -18.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({20.0f, -1.0f, 19.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({-21.0f, -5.0f, -1.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({-2.0f, -1.0f, 7.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({-10.0f, -2.0f, 3.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({-9.0f, 0.0f, -20.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({4.0f, 0.0f, -19.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({0.0f, -1.0f, 13.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({2.0f, -3.0f, 30.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);
    mObjects.emplace_back(new BasicPlatform({-9.0f, -4.0f, 1.0f,}, mModelManager));
    mObjects.back()->setup(*mPhysicsWorld.world);

    return true;
}

void Game::draw()
{
    glClearColor(0.4f, 0.5f, 0.85f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    mMap.draw(mScene, mPlayer.getCamera());

    for (GameObject* object : mObjects)
    {
        object->draw(mScene, mPlayer.getCamera());
    }


    for (GameObject* object : mObjects)
    {
        object->postDraw(mScene, mPlayer.getCamera());
    }

    glfwSwapBuffers(pWindow);
};

void Game::update(float dt) 
{
    glfwPollEvents();
    pInputManager->update();
    mPhysicsWorld.world->stepSimulation(dt);

    mPlayer.update(dt, *pInputManager, *mPhysicsWorld.world);

    for (GameObject* object : mObjects)
    {
        object->update(dt);
    }
};

void Game::run()
{
    if (!loadWindow()) return;
    if (!loadOpenGL()) return;
    if (!configurePhysics()) return;
    if (!loadInputs()) return;
    if (!loadGeneralDependencies()) return;
    if (!loadShaders()) return;
    if (!loadObjects()) return;

    mMap.setup(*mPhysicsWorld.world, mShaderManager, mModelManager);
    float lastFrameTime = glfwGetTime();

    mScene.directionalLights.emplace_back();
    mScene.directionalLights[0].color = glm::vec3(1.0f) * 0.2f;
    mScene.directionalLights[0].direction = glm::normalize(glm::vec3{10.0f, -1.0f, 10.0f});
    mScene.directionalLights[0].intensity = 0.1f;

    mScene.pointLights.emplace_back();
    mScene.pointLights[0].position.y += 10;

    mPlayer.setup(*mPhysicsWorld.world);
    mPlayer.setPosition({0.0f, 50.0f, 0.0f});

    pInputManager->lockMouse();

    while (!glfwWindowShouldClose(pWindow))
    {
        float currentFrameTime = glfwGetTime();
        float dt = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;

        update(dt);
        draw();
    }
}
