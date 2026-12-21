// Ad Maiorem Dei Gloriam!
#pragma once

#include <vector>
#include <glad/gl.h>
#include "graphics/vertex.hpp"

class VBO
{
public:
    VBO();
    VBO(const std::vector<Vertex>& data);
    VBO(const std::vector<GLfloat>& data);
    VBO(VBO&& other);
    VBO& operator=(VBO&& other);
    VBO(const VBO& other) = delete;
    ~VBO();

    void setData(const std::vector<Vertex>& data, GLenum usage = GL_STATIC_DRAW);
    void setData(const std::vector<GLfloat>& data, GLenum usage = GL_STATIC_DRAW);
    void bind();
    static void unbind();

private:
    GLuint mId;
};
