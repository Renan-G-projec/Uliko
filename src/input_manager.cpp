// Ad Maiorem Dei Gloriam!
#include <GLFW/glfw3.h>
#include "input_manager.hpp"

InputManager::InputManager(GLFWwindow* window)
    : pWindow{window}
{
    mKeyState.reserve(NUM_KEYS);
    mLastFrameKeyState.reserve(NUM_KEYS);

    mCurrentMousePos = getMousePositionInternal();
    mLastMousePos = mCurrentMousePos;
}

void InputManager::update()
{
    for (const std::pair<const int, bool>& keyState : mKeyState)
    {
        mLastFrameKeyState[keyState.first] = keyState.second;
        mKeyState[keyState.first] = glfwGetKey(pWindow, keyState.first) == GLFW_PRESS;
    }

    mLastMousePos = mCurrentMousePos;
    mCurrentMousePos = getMousePositionInternal();
    mMouseDelta = mCurrentMousePos - mLastMousePos;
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

void InputManager::lockMouse()
{
    glfwSetInputMode(pWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    mCurrentMousePos = getMousePositionInternal();
    mLastMousePos = mCurrentMousePos;
    mMouseDelta = {0.0f, 0.0f};
}

void InputManager::unlockMouse()
{
    glfwSetInputMode(pWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    mCurrentMousePos = getMousePositionInternal();
    mLastMousePos = mCurrentMousePos;
    mMouseDelta = {0.0f, 0.0f};
}

glm::vec2 InputManager::getMousePositionInternal()
{
    double x, y;
    glfwGetCursorPos(pWindow, &x, &y);

    return {static_cast<float>(x), static_cast<float>(y)};
}

glm::vec2 InputManager::getMousePosition() const
{
    return mCurrentMousePos;
}

glm::vec2 InputManager::getMouseDelta() const
{
    return mMouseDelta;
}
