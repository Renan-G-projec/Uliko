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
    scene.ambientColor.r = 0.0f;

    PointLight pointLight;
    pointLight.position = {0.0f, 4.0f, 4.0f};

    Texture texture;
    texture.loadFromFile("assets/brick.png", 0);

    Texture metal;
    metal.loadFromFile("assets/metal.png", 1);

    Shader shader{"assets/main.vert", "assets/main.frag"};

    ModelLoader loader;
    Model model = loader.loadModel("assets/box.fbx");

    Mesh* mesh = model.meshes.data();

    glfwSwapInterval(1);
    float previousTime = glfwGetTime();

    glm::vec3 planeNormal = {0.0f, 1.0f, 0.0f};
    float planeScalar = 0.0f;
    bool goingUp = false;

    VAO lightVao;
    lightVao.bind();
    VBO lightVbo{lightCubeVertices};
    lightVbo.bind();
    EBO lightEbo{lightCubeIndices};
    lightEbo.bind();
    lightVao.defineAttribute(0, 3, GL_FLOAT, sizeof(GLfloat) * 3, reinterpret_cast<void*>(0));

    Mesh lightCubeMesh{std::move(lightVao), std::move(lightVbo), std::move(lightEbo), lightCubeIndices.size()};

    Shader lightCubeShader{"assets/light_cube.vert", "assets/light_cube.frag"};

    glEnable(GL_DEPTH_TEST);
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        float dt = glfwGetTime() - previousTime;
        previousTime = glfwGetTime();

        if (goingUp)
        {
            planeScalar += dt;
            if (planeScalar >= 1.0f) goingUp = false;
        }
        else 
        {
            planeScalar -= dt;
            if (planeScalar <= -1.0f) goingUp = true;
        }
        glClearColor(SKY_COLOR);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        camera.update(dt);

        shader.use();
        shader.setInt("textureSlot", 0);
        shader.setInt("textureSlotSecondMaterial", 1);
        shader.setMat4("uModel", glm::mat4(1.0f));;
        shader.setMat4("uCamera", camera.getMatrix());
        
        shader.setVec3("plane.normal", planeNormal);
        shader.setFloat("plane.scalar", planeScalar);

        shader.setVec3("uAmbientColor", scene.ambientColor);
        shader.setFloat("uAmbientIntensity", scene.ambientIntensity);

        shader.setVec3("uPointLight.position", pointLight.position);
        shader.setVec3("uPointLight.color", pointLight.color);
        shader.setFloat("uPointLight.intensity", pointLight.intensity);
        shader.setInt("uMaterial.shininess", 64);

        texture.use(0);
        metal.use(1);
        mesh->draw();

        lightCubeShader.use();
        lightCubeShader.setMat4("uCamera", camera.getMatrix());
        lightCubeShader.setMat4("uModel", glm::translate(glm::mat4{1.0f}, glm::vec3{0.0f, 4.0f, 0.0f}));
        lightCubeShader.setVec3("uLightColor", glm::vec3(1.0f, 1.0f, 1.0f));
        lightCubeMesh.draw();

        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
