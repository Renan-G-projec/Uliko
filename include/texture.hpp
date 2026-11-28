// Ad Maiorem Dei Gloriam!
#pragma ONCE

#include <glad/gl.h>

class Texture
{
public:
    Texture(GLenum type = GL_TEXTURE_2D);
    Texture(const Texture &other) = delete;
    ~Texture();

    void loadFromFile(const char* filename);
    void setFilters(GLint minFilter = GL_LINEAR, GLint magFilter = GL_LINEAR);
    void setWrap(GLint wrapX = GL_REPEAT, GLint wrapY = GL_REPEAT);

    void use();
    void use(GLuint slot);

private:
    GLuint mId;
    GLenum mType;
};
