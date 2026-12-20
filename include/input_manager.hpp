// Ad Maiorem Dei Gloriam!
#pragma once

#include <GLFW/glfw3.h>
#include <unordered_map>
#include <glm/vec2.hpp>

const int NUM_KEYS = 127;

class InputManager
{
public:
    InputManager() = default;
    InputManager(GLFWwindow* window);
    InputManager(const InputManager& other) = delete;

    void setWindow(GLFWwindow* window) { pWindow = window; }
    void update();

    bool isKeyPressed(const int key);
    bool isKeyDown(const int key);
    bool isKeyUp(const int key);
    bool isKeyReleased(const int key);

    void lockMouse();
    void unlockMouse();

    glm::vec2 getMousePosition() const;
    glm::vec2 getMouseDelta() const;

private:
    GLFWwindow* pWindow {nullptr};

    glm::vec2 mMouseDelta {0.0f, 0.0f};
    glm::vec2 mCurrentMousePos {0.0f, 0.0f}; 
    glm::vec2 mLastMousePos {0.0f, 0.0f};

    std::unordered_map<int, bool> mKeyState;
    std::unordered_map<int, bool> mLastFrameKeyState;
    
    glm::vec2 getMousePositionInternal();
};
