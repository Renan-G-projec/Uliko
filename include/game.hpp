// Ad Maiorem Dei Gloriam!
#pragma once

#include "game_object.hpp"
#include "uliko_object.hpp"
#include "scene.hpp"
#include "bloom_drawer.hpp"
#include "input_manager.hpp"

#include <GLFW/glfw3.h>

#include <vector>

class Game
{
public:
    Game(GLFWwindow *window);
    Game(const Game& other) = delete;

    void run();

private:
    void loadOpenGL();
    void configurePhysics();
    void loadShaders();
    void initMaterials();
    void loadScreenRect();

    void update(float dt);
    void draw();

    GLFWwindow* pWindow;

    InputManager mInputManager;
    BloomDrawer mBloomDrawer;
    Scene mScene;

    std::vector<GameObject> mObjects;
    std::vector<UlikoObject> mUlikoObjects;

};
