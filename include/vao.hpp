// Ad Maiorem Dei Gloriam!
#pragma once

#include <glad/gl.h>

class VAO
{
public:
    VAO();
    VAO(const VAO& other) = delete;
    VAO(VAO&& other);
    VAO& operator=(VAO&& other);
    ~VAO();

    void defineAttribute(GLuint index, GLint size, GLenum type, GLsizei stride, const void *ptr);

    void bind();
    static void unbind();

private:
    GLuint mId;
};

