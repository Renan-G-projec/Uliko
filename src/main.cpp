// Ad Maiorem Dei Gloriam!

#include <assimp/vector3.h>
#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <sys/types.h>
#include <glm/gtc/matrix_transform.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>

#include "BulletCollision/BroadphaseCollision/btDbvtBroadphase.h"
#include "BulletCollision/BroadphaseCollision/btDispatcher.h"
#include "BulletCollision/CollisionDispatch/btDefaultCollisionConfiguration.h"
#include "BulletCollision/CollisionShapes/btBoxShape.h"
#include "BulletCollision/CollisionShapes/btStaticPlaneShape.h"
#include "BulletDynamics/ConstraintSolver/btSequentialImpulseConstraintSolver.h"
#include "BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h"
#include "BulletDynamics/Dynamics/btRigidBody.h"
#include "camera.hpp"
#include "fbo.hpp"
#include "raycast.hpp"
#include "model_loader.hpp"
#include "texture.hpp"
#include "uliko_object.hpp"
#include "material.hpp"
#include "transition_material.hpp"
#include "shader.hpp"
#include "mesh.hpp"
#include "scene.hpp"
#include "light.hpp"
#include "debug_camera.hpp"
#include "object_registry.hpp"

#define SKY_COLOR 0.25f, 0.45f, 0.75f, 1.0f

std::vector<GLfloat> lightCubeVertices = 
{
    -0.1f, -0.1f, -0.1f,
    0.1f, -0.1f, -0.1f, 
    0.1f, 0.1f, -0.1f, 
    -0.1f,0.1f, -0.1f, 

    -0.1f, -0.1f, 0.1f,
    0.1f, -0.1f, 0.1f, 
    0.1f, 0.1f, 0.1f, 
    -0.1f,0.1f, 0.1f, 
};

std::vector<GLuint> lightCubeIndices =
{
    // Back i think
    0, 1, 2,
    2, 3, 0,

    // Left
    0, 4, 3,
    4, 7, 3,

    // This should be bottom
    0, 1, 4,
    1, 5, 4,

    // This one Right
    1, 2, 6,
    1, 6, 5,

    // Top
    7, 6, 3,
    6, 2, 3,

    // This the front
    4, 5, 6,
    6, 7, 4,
};

std::vector<GLfloat> textureVertices =
{
    -1.0f, -1.0f,  0.0f,  0.0f, 0.0f,
     1.0f, -1.0f,  0.0f,  1.0f, 0.0f,
    -1.0f,  1.0f,  0.0f,  0.0f, 1.0f,
     1.0f,  1.0f,  0.0f,  1.0f, 1.0f
};

std::vector<GLuint> textureIndices = 
{
    0, 1, 2,
    2, 1, 3
};

int main()
{

    constexpr int width = 1280;
    constexpr int height = 720;

    if (glfwInit() != GLFW_TRUE)
    {
        std::cerr << "Error: Could not initialize GLFW\n";
        return 1;
    }

    GLFWwindow *window = glfwCreateWindow(width, height, "Uliko", NULL, NULL);
    if (!window)
    {
        std::cerr << "Error: Could not initialize window\n";
        return 2;
    }
    glfwMakeContextCurrent(window);

    gladLoadGL(glfwGetProcAddress);

    DebugCamera camera{window};

    Scene scene;
    scene.ambientIntensity = 0.1f;

    PointLight pointLight;
    pointLight.position = {4.0f, 4.0f, 4.0f};

    scene.pointLights.push_back(pointLight);

    Shader transitionShader{"assets/main.vert", "assets/transition.frag"};
    Shader materialShader{"assets/main.vert", "assets/main.frag"};

    ModelLoader loader;
    Model model = loader.loadModel("assets/box.fbx");

    glfwSwapInterval(1);
    float previousTime = glfwGetTime();

    VAO lightVao;
    lightVao.bind();
    VBO lightVbo{lightCubeVertices};
    lightVbo.bind();
    EBO lightEbo{lightCubeIndices};
    lightEbo.bind();
    lightVao.defineAttribute(0, 3, GL_FLOAT, sizeof(GLfloat) * 3, reinterpret_cast<void*>(0));
    int collisionCount = 0;

    Mesh lightCubeMesh{std::move(lightVao), std::move(lightVbo), std::move(lightEbo), lightCubeIndices.size()};

    Shader lightCubeShader{"assets/light_cube.vert", "assets/light_cube.frag"};

    Texture metal;
    metal.loadFromFile("assets/metal.png");

    Texture metalSpecular;
    metalSpecular.loadFromFile("assets/metal_specular.png");

    RenderMaterial metalMaterial{&metal, &metalSpecular, &materialShader, 16, 256};

    Texture wood;
    wood.loadFromFile("assets/wood.png");
    
    Texture woodSpecular;
    woodSpecular.loadFromFile("assets/wood_specular.png");

    RenderMaterial woodMaterial{&wood, &woodSpecular, &materialShader, 1, 32};

    TransitionRenderMaterial material{metalMaterial, &transitionShader, glm::vec3{0.0f, 1.0f, 0.0f}};
    
    btDefaultCollisionConfiguration collisionConfiguration = btDefaultCollisionConfiguration();
    btCollisionDispatcher dispatcher{btCollisionDispatcher(&collisionConfiguration)};
    btDbvtBroadphase broadphase{};
    btSequentialImpulseConstraintSolver solver{};

    btDiscreteDynamicsWorld physicsWorld{&dispatcher, &broadphase, &solver, &collisionConfiguration};
    physicsWorld.setGravity({0.0f, -9.80665f, 0.0f});

    btStaticPlaneShape floorShape{{0.0f, 1.0f, 0.0f}, -2.0f};
    btRigidBody floor{0, nullptr, &floorShape};
    physicsWorld.addRigidBody(&floor);

    btBoxShape boxShape{{0.8f, 0.8f, 0.8f}};
    Shader borderShader {"assets/border.vert", "assets/border.frag"};
    
    Shader textureShader {"assets/texture_rec.vert", "assets/texture_rec.frag"};
    VAO textureVao;
    textureVao.bind();
    VBO textureVbo{textureVertices};
    textureVao.bind();
    EBO textureEbo{textureIndices};
    textureEbo.bind();
    textureVao.defineAttribute(0, 3, GL_FLOAT, sizeof(GLfloat) * 5, reinterpret_cast<void*>(0));
    textureVao.defineAttribute(1, 2, GL_FLOAT, sizeof(GLfloat) * 5, reinterpret_cast<void*>(3 * sizeof(GLfloat)));

    Mesh textureQuad{std::move(textureVao), std::move(textureVbo), std::move(textureEbo), textureIndices.size()};

    ObjectRegistry registry;

    std::vector<UlikoObject> boxes;
    boxes.reserve(100);
    for (int boxIdx = 0; boxIdx < 100; ++boxIdx)
    {
        boxes.push_back(UlikoObject{{boxIdx / 10.0 * 2.0f, 10.0f, boxIdx % 10 * 2.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, &borderShader, 1.0f, &boxShape, &model, material});
        physicsWorld.addRigidBody(boxes[boxIdx].getBody());
        registry.registerObject(&(boxes[boxIdx]));
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    PerspectiveCamera other;
    other.pitch = -89.0f;
    other.position.y = 14;

    FBO fbo{1280, 720};

    fbo.bind();
    fbo.clear();
    for (auto& box : boxes)
    {
        box.draw(scene, other);
    }
    fbo.unbind();

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        float currentTime = glfwGetTime();
        float dt = currentTime - previousTime;
        previousTime = currentTime;

        glClearColor(SKY_COLOR);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        camera.update(dt);

        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) material.transitionTo(&woodMaterial,500.0f);
        physicsWorld.stepSimulation(dt);

        Raycast ray{camera.getPosition(), camera.getStruct().getOrientation(), 10.0f, registry, physicsWorld};
        if (ray.collided())
        {
            std::cout << "Collided " << collisionCount << "!\n";
            collisionCount++;
            if (collisionCount % 100 == 0)
            {
                if (ray.getUlikoObject()) {
                    std::cout << "should change\n";
                }
            }
        }
        
        for (auto& box : boxes)
        {
            box.update(dt);
            box.draw(scene, camera.getStruct());
        }

        for (auto& box : boxes)
        {
            box.postDraw(scene, camera.getStruct());
        }

        lightCubeShader.use();
        lightCubeShader.setMat4("uCamera", camera.getMatrix());
        lightCubeShader.setMat4("uModel", glm::translate(glm::mat4{1.0f}, glm::vec3{4.0f, 4.0f, 4.0f}));
        lightCubeShader.setVec3("uLightColor", glm::vec3(1.0f, 1.0f, 1.0f));

        lightCubeMesh.draw();

        textureShader.use();
        textureShader.setInt("uTexture", 0);
        fbo.getColorTexture()->use(0);

        textureQuad.draw();

        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
