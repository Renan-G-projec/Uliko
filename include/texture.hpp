// Ad Maiorem Dei Gloriam!
#pragma once

#include <glad/gl.h>

class Texture
{
public:
    Texture(GLenum type = GL_TEXTURE_2D, GLint minFilter = GL_LINEAR, GLint magFilter = GL_LINEAR, GLint wrapX = GL_REPEAT, GLint wrapY = GL_REPEAT);
    Texture(Texture&& other);
    Texture(const Texture &other) = delete;
    ~Texture();

    void loadFromFile(const char* filename, GLuint slot = 0);
    void reserveMemory(GLint mipmapLevel, GLint internalFormat, GLsizei width, GLsizei height, GLenum format = GL_RGB, GLenum type = GL_UNSIGNED_BYTE);
    void setFilters(GLint minFilter = GL_LINEAR, GLint magFilter = GL_LINEAR);
    void setWrap(GLint wrapX = GL_REPEAT, GLint wrapY = GL_REPEAT);

    void bind();
    void use(GLuint slot = 0);
    void unbind();

    GLuint getId() const { return mId; }

private:
    GLuint mId;
    GLenum mType;
    GLint mMinFilter;
    GLint mMagFilter;
    GLint mWrapX;
    GLint mWrapY;
};
