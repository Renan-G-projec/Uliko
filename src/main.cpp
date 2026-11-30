// Ad Maiorem Dei Gloriam!

#include <assimp/vector3.h>
#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <sys/types.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "texture.hpp"
#include "shader.hpp"
#include "mesh.hpp"
#include "camera.hpp"

#define SKY_COLOR 0.25f, 0.45f, 0.75f, 1.0f

std::vector<Vertex> vertices = 
{
    {-0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 2.0f, 0.0f},
    {-0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 3.0f},
    {0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 2.0f, 3.0f}
};

std::vector<GLuint> indices =
{
    0, 1, 2,
    1, 3, 2
};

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

Mesh loadModel(const char* filepath)
{
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(filepath, aiProcess_Triangulate);

    std::vector<Vertex> meshVertices;
    std::vector<GLuint> meshIndices;

    for (int vertexIndex = 0; vertexIndex < scene->mMeshes[0]->mNumVertices; ++vertexIndex)
    {
        aiVector3D aiVertex = scene->mMeshes[0]->mVertices[vertexIndex];
        aiVector3D aiNormal = scene->mMeshes[0]->mNormals[vertexIndex];
        aiVector3D aiUVW = scene->mMeshes[0]->mTextureCoords[0][vertexIndex];

        meshVertices.emplace_back(aiVertex.x, aiVertex.y, aiVertex.z, aiNormal.x, aiNormal.y, aiNormal.z, aiUVW.x, aiUVW.y);
    }

    for (int faceIndex = 0; faceIndex < scene->mMeshes[0]->mNumFaces; ++faceIndex)
    {
        for (int index = 0; index < scene->mMeshes[0]->mFaces[faceIndex].mNumIndices; ++index) 
        {
            meshIndices.emplace_back(scene->mMeshes[0]->mFaces[faceIndex].mIndices[index]);
        }
    }

    return Mesh{std::move(meshVertices), std::move(meshIndices)};
}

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
    texture.setFilters();
    texture.loadFromFile("assets/brick.png");

    Shader shader{"assets/main.vert", "assets/main.frag"};
    shader.use();
    shader.setInt("textureSlot", 0);

    Mesh mesh = loadModel("assets/box.fbx");

    glfwSwapInterval(1);
    float previousTime = glfwGetTime();

    glEnable(GL_DEPTH_TEST);
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        float dt = glfwGetTime() - previousTime;
        previousTime = glfwGetTime();

        glClearColor(SKY_COLOR);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        camera.update(dt);
        shader.setMat4("camMatrix", camera.getMatrix());
        mesh.draw();

        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
