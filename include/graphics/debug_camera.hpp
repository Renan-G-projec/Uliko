// Ad Maiorem Dei Gloriam!

#include <GLFW/glfw3.h>
#include "graphics/camera.hpp"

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

    glm::vec3 getPosition() const
    {
        return mCamera.position;
    }

    PerspectiveCamera& getStruct() { return mCamera; }

private:
    PerspectiveCamera mCamera;
    float mSpeed, mSensitivity;
    GLFWwindow* mWindow;

    struct {
        double x, y;
    } mLastMousePos;
};


