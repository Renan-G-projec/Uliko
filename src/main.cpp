// Ad Maiorem Dei Gloriam!

#include <assimp/vector3.h>
#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <sys/types.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "model_loader.hpp"
#include "texture.hpp"
#include "shader.hpp"
#include "mesh.hpp"
#include "camera.hpp"

#define SKY_COLOR 0.25f, 0.45f, 0.75f, 1.0f

class DebugCamera
{
public:
    DebugCamera(GLFWwindow* window, const float speed = 3.0f, const float sensitivity = 0.25f) : mWindow(window), mSpeed(speed), mSensitivity(sensitivity) 
    {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        glfwGetCursorPos(window, &(mLastMousePos.x), &(mLastMousePos.y));
    }

    void update(float dt)
    {
        auto isKeyPressed = [this](int key){return glfwGetKey(mWindow, key) == GLFW_PRESS;};
        if (isKeyPressed(GLFW_KEY_W)) mCamera.position += mCamera.getOrientation() * mSpeed * dt;
        if (isKeyPressed(GLFW_KEY_S)) mCamera.position -= mCamera.getOrientation() * mSpeed * dt;
        if (isKeyPressed(GLFW_KEY_D)) mCamera.position += mCamera.getRight() * mSpeed * dt;
        if (isKeyPressed(GLFW_KEY_A)) mCamera.position -= mCamera.getRight() * mSpeed * dt;

        double x, y;
        glfwGetCursorPos(mWindow, &x, &y);
        glm::vec2 mouseDelta{static_cast<float>(x - mLastMousePos.x), static_cast<float>(y - mLastMousePos.y)};

        mLastMousePos.x = x;
        mLastMousePos.y = y;

        mCamera.yaw += mouseDelta.x * mSensitivity;
        mCamera.pitch -= mouseDelta.y * mSensitivity;

        if (mCamera.pitch > 89.0f) mCamera.pitch = 89.0f;
        else if (mCamera.pitch < -89.0f) mCamera.pitch = -89.0f;
    }

    glm::mat4 getMatrix() const
    {
        return mCamera.getMatrix();
    }

private:
    PerspectiveCamera mCamera;
    float mSpeed, mSensitivity;
    GLFWwindow* mWindow;

    struct {
        double x, y;
    } mLastMousePos;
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

    Texture texture;
    texture.loadFromFile("assets/brick.png", 0);

    Texture metal;
    metal.loadFromFile("assets/metal.png", 1);

    Shader shader{"assets/main.vert", "assets/main.frag"};
    shader.use();
    shader.setInt("textureSlot", 0);
    shader.setInt("textureSlotSecondMaterial", 1);

    ModelLoader loader;
    Model model = loader.loadModel("assets/box.fbx");

    Mesh* mesh = model.meshes.data();

    glfwSwapInterval(1);
    float previousTime = glfwGetTime();

    glm::vec3 planeNormal = {0.0f, 1.0f, 0.0f};
    float planeScalar = 0.0f;
    bool goingUp = false;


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
        shader.setMat4("camMatrix", camera.getMatrix());
        
        shader.setVec3("plane.normal", planeNormal);
        shader.setFloat("plane.scalar", planeScalar);

        texture.use(0);
        metal.use(1);
        mesh->draw();

        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
