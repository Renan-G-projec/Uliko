// Ad Maiorem Dei Gloriam!

#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#define SKY_COLOR 0.25f, 0.45f, 0.75f, 1.0f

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

    glfwSwapInterval(1);

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        glClearColor(SKY_COLOR);
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
