// Ad Maiorem Dei Gloriam!
#include "game.hpp"
#include "BulletCollision/BroadphaseCollision/btDbvtBroadphase.h"
#include "BulletCollision/CollisionDispatch/btCollisionDispatcher.h"
#include "BulletDynamics/ConstraintSolver/btSequentialImpulseConstraintSolver.h"
#include "BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h"
#include "uliko_material.hpp"
#include <iostream>

Game::Game(glm::ivec2 screensize)
    : mScreensize{screensize}
{};

Game::~Game()
{
    std::cout << "Game: Destroying window and opengGL context...\n";
    glfwDestroyWindow(pWindow);
    glfwTerminate();

    std::cout << "Game: Deleting materials...\n";
    delete pMaterialRegistry;

    std::cout << "Game: Deleting physics structures...\n";
    delete mPhysicsWorld.world;
    delete mPhysicsWorld.solver;
    delete mPhysicsWorld.broadphase;
    delete mPhysicsWorld.dispatcher;
    delete mPhysicsWorld.config;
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

void Game::configurePhysics()
{
    std::cout << "Game: Configuring physics...\n";
    
    mPhysicsWorld.config = new btDefaultCollisionConfiguration();
    mPhysicsWorld.dispatcher = new btCollisionDispatcher(mPhysicsWorld.config);
    mPhysicsWorld.broadphase = new btDbvtBroadphase{};
    mPhysicsWorld.solver = new btSequentialImpulseConstraintSolver();

    mPhysicsWorld.world = new btDiscreteDynamicsWorld{mPhysicsWorld.dispatcher, mPhysicsWorld.broadphase, mPhysicsWorld.solver, mPhysicsWorld.config};
}

void Game::loadOpenGL()
{
    std::cout << "Game: Creating opengGL context...\n";

    glfwMakeContextCurrent(pWindow);

    gladLoadGL(glfwGetProcAddress);
}

void Game::loadMaterials()
{
    std::cout << "Game: Loading Materials...\n";
    pMaterialRegistry = new UlikoMaterialRegistry();
}

void Game::run()
{
    loadWindow();
    loadOpenGL();
    configurePhysics();
    loadMaterials();
}
