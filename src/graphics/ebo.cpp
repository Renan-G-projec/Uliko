// Ad Maiorem Dei Gloriam!
#include <utility>
#include "graphics/ebo.hpp"

EBO::EBO()
{
    glGenBuffers(1, &mId);
}

EBO::EBO(const std::vector<GLuint>& data)
    : EBO()
{
    setData(data);
}

EBO::EBO(EBO&& other)
    : mId{std::exchange(other.mId, 0)} {}

EBO& EBO::operator=(EBO&& other)
{
    mId = std::exchange(other.mId, 0);
    return *this;
}

EBO::~EBO()
{
    glDeleteBuffers(1, &mId);
}

void EBO::setData(const std::vector<GLuint>& data, GLenum usage)
{
    bind();
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.size() * sizeof(GLuint), data.data(), usage);
}

void EBO::bind()
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mId);
}

void EBO::unbind()
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
