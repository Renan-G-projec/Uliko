// Ad Maiorem Dei Gloriam!
#include <utility>
#include "graphics/vao.hpp"

VAO::VAO()
{
    glGenVertexArrays(1, &mId);
}

VAO::VAO(VAO&& other)
    : mId{std::exchange(other.mId, 0)} {}

VAO& VAO::operator=(VAO&& other)
{
    mId = std::exchange(other.mId, 0);
    return *this;
}

VAO::~VAO()
{
    glDeleteVertexArrays(1, &mId);
}

void VAO::defineAttribute(GLuint index, GLint size, GLenum type, GLsizei stride, const void *ptr)
{
    glVertexAttribPointer(index, size, type, GL_FALSE, stride, ptr);
    glEnableVertexAttribArray(index);
}

void VAO::bind()
{
    glBindVertexArray(mId);
}

void VAO::unbind()
{
    glBindVertexArray(0);
}
