// Ad Maiorem Dei Gloriam!

#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "texture.hpp"
#include "shader.hpp"
#include "vao.hpp"
#include "vbo.hpp"
#include "ebo.hpp"
#include "camera.hpp"

#define SKY_COLOR 0.25f, 0.45f, 0.75f, 1.0f

GLfloat vertices[] = 
{
    -0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.0f, 0.0f, 3.0f,
    -0.5f, 0.5f, 0.0f, 2.0f, 0.0f,
    0.5f, 0.5f, 0.0f, 2.0f, 3.0f
};

GLuint indices[] =
{
    0, 1, 2,
    1, 3, 2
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

    PerspectiveCamera camera;
    camera.position = {0.0f, 0.0f, 10.0f};

    Texture texture;
    texture.setFilters();
    texture.loadFromFile("assets/brick.png");

    VAO vao;
    VBO vbo;
    EBO ebo;

    vao.bind();

    vbo.bind();
    vbo.setData(std::vector<GLfloat>(vertices, vertices + sizeof(vertices) / sizeof(vertices[0])));

    ebo.bind();
    ebo.setData(std::vector<GLuint>(indices, indices + sizeof(indices) / sizeof(indices[0])));

    vao.defineAttribute(0, 3, GL_FLOAT, sizeof(GLfloat) * 5, (void*)0);
    vao.defineAttribute(1, 2, GL_FLOAT, sizeof(GLfloat) * 5, (void*)(sizeof(GLfloat) * 3));

    Shader shader{"assets/main.vert", "assets/main.frag"};
    shader.use();
    shader.setInt("textureSlot", 0);
    shader.setMat4("camMatrix", camera.getMatrix());

    glfwSwapInterval(1);
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        glClearColor(SKY_COLOR);
        glClear(GL_COLOR_BUFFER_BIT);

        glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(indices[0]), GL_UNSIGNED_INT, NULL);

        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
