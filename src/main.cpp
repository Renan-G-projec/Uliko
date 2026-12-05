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

#include "model_loader.hpp"
#include "texture.hpp"
#include "material.hpp"
#include "transition_material.hpp"
#include "shader.hpp"
#include "mesh.hpp"
#include "scene.hpp"
#include "point_light.hpp"
#include "debug_camera.hpp"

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
    scene.ambientIntensity = 0.0f;

    PointLight pointLight;
    pointLight.position = {4.0f, 4.0f, 4.0f};

    Shader transitionShader{"assets/main.vert", "assets/transition.frag"};
    Shader materialShader{"assets/main.vert", "assets/main.frag"};

    ModelLoader loader;
    Model model = loader.loadModel("assets/box.fbx");

    Mesh* mesh = model.meshes.data();

    glfwSwapInterval(1);
    float previousTime = glfwGetTime();

    VAO lightVao;
    lightVao.bind();
    VBO lightVbo{lightCubeVertices};
    lightVbo.bind();
    EBO lightEbo{lightCubeIndices};
    lightEbo.bind();
    lightVao.defineAttribute(0, 3, GL_FLOAT, sizeof(GLfloat) * 3, reinterpret_cast<void*>(0));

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

    glEnable(GL_DEPTH_TEST);
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        float currentTime = glfwGetTime();
        float dt = currentTime - previousTime;
        previousTime = currentTime;

        glClearColor(SKY_COLOR);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        camera.update(dt);

        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) material.transitionTo(&woodMaterial, 20.0f);

        material.use(scene);
        material.update(currentTime);
        
        if (material.isTransitioning())
        {
            transitionShader.setMat4("uModel", glm::mat4(1.0f));;
            transitionShader.setMat4("uCamera", camera.getMatrix());
            transitionShader.setVec3("uViewerPos", camera.getPosition());

            transitionShader.setVec3("uPointLight.position", pointLight.position);
            transitionShader.setVec3("uPointLight.color", pointLight.color);
            transitionShader.setFloat("uPointLight.intensity", pointLight.intensity);
        }
        else
        {
            materialShader.setMat4("uModel", glm::mat4(1.0f));;
            materialShader.setMat4("uCamera", camera.getMatrix());
            materialShader.setVec3("uViewerPos", camera.getPosition());

            materialShader.setVec3("uPointLight.position", pointLight.position);
            materialShader.setVec3("uPointLight.color", pointLight.color);
            materialShader.setFloat("uPointLight.intensity", pointLight.intensity);
        }

        
        mesh->draw();

        lightCubeShader.use();
        lightCubeShader.setMat4("uCamera", camera.getMatrix());
        lightCubeShader.setMat4("uModel", glm::translate(glm::mat4{1.0f}, glm::vec3{4.0f, 4.0f, 4.0f}));
        lightCubeShader.setVec3("uLightColor", glm::vec3(1.0f, 1.0f, 1.0f));

        lightCubeMesh.draw();

        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
