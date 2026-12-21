// Ad Maiorem Dei Gloriam!
#include <utility>
#include "graphics/vbo.hpp"
#include "graphics/vertex.hpp"

VBO::VBO()
{
    glGenBuffers(1, &mId);
}

VBO::VBO(const std::vector<Vertex>& data)
    : VBO()
{
    setData(data);
}

VBO::VBO(const std::vector<GLfloat>& data)
    : VBO()
{
    setData(data);
}

VBO::VBO(VBO&& other)
    : mId{std::exchange(other.mId, 0)} {};

VBO& VBO::operator=(VBO &&other)
{
    mId = std::exchange(other.mId, 0);
    return *this;
}

VBO::~VBO()
{
    glDeleteBuffers(1, &mId);
}

void VBO::setData(const std::vector<Vertex>& data, GLenum usage)
{
    bind();
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(Vertex), data.data(), usage);
}

void VBO::setData(const std::vector<GLfloat>& data, GLenum usage)
{
    bind();
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(data[0]), data.data(), usage);
}

void VBO::bind()
{
    glBindBuffer(GL_ARRAY_BUFFER, mId);
}

void VBO::unbind()
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}
