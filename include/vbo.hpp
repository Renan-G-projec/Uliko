// Ad Maiorem Dei Gloriam!
#pragma ONCE

#include <vector>
#include <glad/gl.h>

class VBO
{
public:
    VBO();
    VBO(const std::vector<GLfloat>& data);
    VBO(const VBO& other) = delete;
    ~VBO();

    void setData(const std::vector<GLfloat>& data, GLenum usage = GL_STATIC_DRAW);
    void bind();
    static void unbind();

private:
    GLuint mId;
};
