// Ad Maiorem Dei Gloriam!
#include "game.hpp"

#include <iostream>
#include <new>

#include <glm/glm.hpp>
#include <BulletCollision/BroadphaseCollision/btDbvtBroadphase.h>
#include <BulletCollision/CollisionDispatch/btCollisionDispatcher.h>
#include <BulletDynamics/ConstraintSolver/btSequentialImpulseConstraintSolver.h>
#include <BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h>

#include "graphics/bloom_drawer.hpp"
#include "graphics/material.hpp"
#include "graphics/transition_material.hpp"

#include "game_object.hpp"
#include "input_manager.hpp"
#include "object_registry.hpp"
#include "uliko_material.hpp"
#include "uliko_object.hpp"

Game::Game(glm::ivec2 screensize)
    : mScreensize{screensize}
{};

Game::~Game()
{
    // If anyoone is reading this, i know i should use smart pointers, but it is not needed at this scope and im too lazy today :p
    std::cout << "Game: Unloading floor...\n";
    delete pFloorMesh;

    std::cout << "Game: Unloading general dependencies...\n";
    delete pBloomDrawer;
    delete pScreenMesh;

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

bool Game::loadMaterials()
{
    std::cout << "Game: Loading Materials...\n";
    pMaterialRegistry = new (std::nothrow) UlikoMaterialRegistry();

    bool success = pMaterialRegistry != nullptr;
    return success;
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
    mShaderManager.loadShader("untextured", "assets/shaders/untextured.vert", "assets/shaders/untextured.frag");
    mShaderManager.loadShader("border", "assets/shaders/border.vert", "assets/shaders/border.frag");
    mShaderManager.loadShader("transition", "assets/shaders/main.vert", "assets/shaders/transition.frag");

    bool success = 
        mShaderManager.getShader("default") && 
        mShaderManager.getShader("untextured") && 
        mShaderManager.getShader("border") &&
        mShaderManager.getShader("transition");

    return success;
}

bool Game::loadFloor()
{
    std::cout << "Game: Loading floor...\n";

    mPhysicsWorld.world->addRigidBody(&mFloorBody);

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

    pFloorMesh = new (std::nothrow) Mesh(std::move(floorVao), std::move(floorVbo), std::move(floorEbo), floorIndices.size());
    return pFloorMesh;
};

void Game::drawFloor()
{
    Shader* pUntexturedShader = mShaderManager.getShader("untextured");
    pUntexturedShader->use();
    pUntexturedShader->setMat4("uModel", glm::mat4{1.0f});
    pUntexturedShader->setMat4("uCamera", mPlayer.getCamera().getMatrix());
    pUntexturedShader->setVec3("uViewerPos", mPlayer.getCamera().position);
    pUntexturedShader->setVec3("uColor", {0.0f, 0.7f, 0.2f});

    pUntexturedShader->setFloat("uMaterial.specularIntensity", 32);
    pUntexturedShader->setFloat("uMaterial.shininess", 32);
    
    pUntexturedShader->setVec3("uAmbientColor", mScene.ambientColor);
    pUntexturedShader->setFloat("uAmbientIntensity", mScene.ambientIntensity);

    pUntexturedShader->setVec3("uDirectionalLight.direction", mScene.directionalLights[0].direction);
    pUntexturedShader->setVec3("uDirectionalLight.color", mScene.directionalLights[0].color);
    pUntexturedShader->setFloat("uDirectionalLight.intensity", mScene.directionalLights[0].intensity);

    pUntexturedShader->setVec3("uPointLight.position", mScene.pointLights[0].position);
    pUntexturedShader->setVec3("uPointLight.color", mScene.pointLights[0].color);
    pUntexturedShader->setFloat("uPointLight.intensity", mScene.pointLights[0].intensity);

    pUntexturedShader->setFloat("uPointLight.constant", mScene.pointLights[0].constant);
    pUntexturedShader->setFloat("uPointLight.linear", mScene.pointLights[0].linear);
    pUntexturedShader->setFloat("uPointLight.quadratic", mScene.pointLights[0].quadratic);
    pFloorMesh->draw();
};

bool Game::loadObjects()
{
    std::cout << "Game: Loading Objects...\n";
    pObjectRegistry = new (std::nothrow) ObjectRegistry{};

    TransitionRenderMaterial material{pMaterialRegistry->getData(UlikoMaterial::UNMATERIAL).renderMaterial, mShaderManager.getShader("transition"), {0.0f, 1.0f, 0.0f}};
    Model& boxModel = mModelManager.getModel("assets/models/box.fbx");
    UlikoObject *newObj = &mUlikoObjects.emplace_back(glm::vec3{10.0f, 10.0f, 10.0f}, glm::vec3{1.0f, 1.0f, 1.0f}, glm::vec3{0.0f, 0.0f, 0.0f}, mShaderManager.getShader("border"), 0.5f, &mBoxShape, &boxModel, material);

    glm::vec3 boxSize = boxModel.maxBoundaries - boxModel.minBoundaries;
    mBoxShape.setImplicitShapeDimensions({boxSize.x, boxSize.y, boxSize.z});
    pObjectRegistry->registerObject(newObj);

    newObj->setMaterial(UlikoMaterial::WOOD, *pMaterialRegistry);
    
    mPhysicsWorld.world->addRigidBody(newObj->getBody());
    
    return pObjectRegistry != nullptr;
}

void Game::draw()
{
    glClearColor(0.4f, 0.5f, 0.85f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    drawFloor();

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

    mPlayer.update(dt, *pInputManager, *mPhysicsWorld.world, *pObjectRegistry, *pMaterialRegistry);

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
    if (!loadWindow()) return;
    if (!loadOpenGL()) return;
    if (!configurePhysics()) return;
    if (!loadMaterials()) return;
    if (!loadInputs()) return;
    if (!loadGeneralDependencies()) return;
    if (!loadShaders()) return;
    if (!loadFloor()) return;
    if (!loadObjects()) return;

    float lastFrameTime = glfwGetTime();

    mScene.directionalLights.emplace_back();
    mScene.directionalLights[0].direction = glm::normalize(glm::vec3{1.0f, 1.0f, 1.0f});
    mScene.pointLights.emplace_back();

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
