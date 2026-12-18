// Ad Maiorem Dei Gloriam!
#pragma once

#include <GLFW/glfw3.h>
#include <unordered_map>

const int NUM_KEYS = 127;

class InputManager
{
public:
    InputManager() = default;
    InputManager(GLFWwindow* window);
    InputManager(const InputManager& other) = delete;

    void setWindow(GLFWwindow* window) { pWindow = window; }
    void update();

    bool isKeyPressed(int key);
    bool isKeyDown(int key);
    bool isKeyUp(int key);
    bool isKeyReleased(int key);

private:
    GLFWwindow* pWindow {nullptr};

    std::unordered_map<int, bool> mKeyState;
    std::unordered_map<int, bool> mLastFrameKeyState;
};
