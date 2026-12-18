// Ad Maiorem Dei Gloriam!
#include "game.hpp"
#include "BulletCollision/BroadphaseCollision/btDbvtBroadphase.h"
#include "BulletCollision/CollisionDispatch/btCollisionDispatcher.h"
#include "BulletDynamics/ConstraintSolver/btSequentialImpulseConstraintSolver.h"
#include "BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h"
#include "GLFW/glfw3.h"
#include "bloom_drawer.hpp"
#include "game_object.hpp"
#include "input_manager.hpp"
#include "uliko_material.hpp"
#include "uliko_object.hpp"
#include <iostream>

Game::Game(glm::ivec2 screensize)
    : mScreensize{screensize}
{};

Game::~Game()
{
    // If anyoone is reading this, i know i should use smart pointers, but it is not needed at this scope and im too lazy today :p
    std::cout << "Game: Unloading general dependencies...\n";
    delete pScreenShader;
    delete pScreenMesh;
    delete pBloomDrawer;

    std::cout << "Game: Deleting Inputs...\n";
    delete pInputManager;

    std::cout << "Game: Deleting materials...\n";
    delete pMaterialRegistry;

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

void Game::loadWindow()
{
    std::cout << "Game: Creating window...\n";

    constexpr int width = 1280;
    constexpr int height = 720;

    if (glfwInit() != GLFW_TRUE)
    {
        std::cerr << "Error: Could not initialize GLFW\n";
    }

    GLFWwindow *window = glfwCreateWindow(width, height, "Uliko", NULL, NULL);
    if (!window)
    {
        std::cerr << "Error: Could not initialize window\n";
    }

    pWindow = window;
}

void Game::loadOpenGL()
{
    std::cout << "Game: Creating opengGL context...\n";

    glfwMakeContextCurrent(pWindow);

    gladLoadGL(glfwGetProcAddress);
}

void Game::loadGeneralDependencies()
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

    pScreenMesh = new Mesh(std::move(screenVao), std::move(screenVbo), std::move(screenEbo), screenIndices.size());

    pScreenShader = new Shader("assets/shaders/screen.vert", "assets/shaders/screen.frag");

    pBloomDrawer = new BloomDrawer(mScreensize, *pScreenMesh, pScreenShader, "assets/shaders/blur_mask.vert", "assets/shaders/blur_mask.frag", "assets/shaders/screen.vert", "assets/shaders/blur.frag");
}

void Game::configurePhysics()
{
    std::cout << "Game: Configuring physics...\n";
    
    mPhysicsWorld.config = new btDefaultCollisionConfiguration();
    mPhysicsWorld.dispatcher = new btCollisionDispatcher(mPhysicsWorld.config);
    mPhysicsWorld.broadphase = new btDbvtBroadphase{};
    mPhysicsWorld.solver = new btSequentialImpulseConstraintSolver();

    mPhysicsWorld.world = new btDiscreteDynamicsWorld{mPhysicsWorld.dispatcher, mPhysicsWorld.broadphase, mPhysicsWorld.solver, mPhysicsWorld.config};
}

void Game::loadMaterials()
{
    std::cout << "Game: Loading Materials...\n";
    pMaterialRegistry = new UlikoMaterialRegistry();
}

void Game::loadInputs()
{
    std::cout << "Game: Loading inputs...\n";
    pInputManager = new InputManager(pWindow);
}

void Game::draw()
{
    for (GameObject& object : mObjects)
    {
        object.draw(mScene, mPlayer.getCamera());
    }

    for (UlikoObject& object : mUlikoObjects)
    {
        object.draw(mScene, mPlayer.getCamera());
    }

    for (GameObject& object : mObjects)
    {
        object.postDraw(mScene, mPlayer.getCamera());
    }

    for (UlikoObject& object : mUlikoObjects)
    {
        object.postDraw(mScene, mPlayer.getCamera());
    }

    glfwSwapBuffers(pWindow);
};

void Game::update(float dt) 
{
    glfwPollEvents();
    pInputManager->update();
    mPhysicsWorld.world->stepSimulation(dt);

    mPlayer.update(dt, *pInputManager, *mPhysicsWorld.world);

    for (GameObject& object : mObjects)
    {
        object.update(dt);
    }

    for (UlikoObject& object : mUlikoObjects)
    {
        object.update(dt);
    }

};

void Game::run()
{
    loadWindow();
    loadOpenGL();
    configurePhysics();
    loadMaterials();
    loadInputs();
    loadGeneralDependencies();

    float lastFrameTime = glfwGetTime();

    while (!glfwWindowShouldClose(pWindow))
    {
        float currentFrameTime = glfwGetTime();
        float dt = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;

        update(dt);
        draw();
    }
}
