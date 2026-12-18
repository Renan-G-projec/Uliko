// Ad Maiorem Dei Gloriam!
#pragma once

#include <vector>
#include <glad/gl.h>

class EBO
{
public:
    EBO();
    EBO(const std::vector<GLuint>& data);
    EBO(EBO&& other);
    EBO& operator=(EBO&& other);
    EBO(const EBO& other) = delete;
    ~EBO();

    void setData(const std::vector<GLuint>& data, GLenum usage = GL_STATIC_DRAW);

    void bind();
    static void unbind();

private:
    GLuint mId;
};
