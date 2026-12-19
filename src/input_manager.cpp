// Ad Maiorem Dei Gloriam!
#include <GLFW/glfw3.h>
#include <iostream>
#include "input_manager.hpp"

InputManager::InputManager(GLFWwindow* window)
    : pWindow{window}
{
    mKeyState.reserve(NUM_KEYS);
    mLastFrameKeyState.reserve(NUM_KEYS);
}

void InputManager::update()
{
    for (const std::pair<const int, bool>& keyState : mKeyState)
    {
        mLastFrameKeyState[keyState.first] = keyState.second;
        mKeyState[keyState.first] = glfwGetKey(pWindow, keyState.first) == GLFW_PRESS;
    }
}

bool InputManager::isKeyDown(const int key)
{
    const auto it = mKeyState.find(key);
    if (it == mKeyState.end())
    {
        mKeyState[key] = glfwGetKey(pWindow, key) == GLFW_PRESS;
        mLastFrameKeyState[key] = false;
    }

    return mKeyState[key];
}

bool InputManager::isKeyUp(const int key)
{
    return !isKeyDown(key);
}

bool InputManager::isKeyReleased(const int key)
{
    return isKeyUp(key) && mLastFrameKeyState[key];
}

bool InputManager::isKeyPressed(const int key)
{
    return isKeyDown(key) && !mLastFrameKeyState[key];
}
