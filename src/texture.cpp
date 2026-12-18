// Ad Maiorem Dei Gloriam!
#include <stb_image.h>
#include <iostream>
#include <utility>
#include "texture.hpp"
#include "material.hpp"

Texture::Texture(GLenum type, GLint minFilter, GLint magFilter, GLint wrapX, GLint wrapY)
    : mType{type}
{
    glGenTextures(1, &mId);
    bind();
    setFilters(minFilter, magFilter);
    setWrap(wrapX, wrapY);
    unbind();
}

Texture::Texture(Texture&& other) 
    :   mId{std::exchange(other.mId, 0)}, 
        mType{other.mType},
        mMagFilter{other.mMagFilter},
        mMinFilter{other.mMinFilter},
        mWrapX{other.mWrapX},
        mWrapY{other.mWrapY} {}


Texture::~Texture()
{
    glDeleteTextures(1, &mId);
}

void Texture::loadFromFile(const char *filename, GLuint slot)
{
    use(slot);

    int width, height, numOfChannels;
    stbi_set_flip_vertically_on_load(true);
    stbi_uc* bytes = stbi_load(filename, &width, &height, &numOfChannels, 0);
    if (!bytes)
    {
        std::cerr << "Error: Could not load texture " << filename << ". Loading placeholder texture instead.\n";

        setFilters(GL_NEAREST, GL_NEAREST);
        unsigned char fallback[] = {0, 0, 0, 255, 0, 255, 255, 0, 255, 0, 0, 0};
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glTexImage2D(mType, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, fallback);
        return;
    }

    GLenum format = GL_RED;
    if (numOfChannels == 2) format = GL_RG;
    else if (numOfChannels == 3) format = GL_RGB;
    else if (numOfChannels == 4) format = GL_RGBA;

    glTexImage2D(mType, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, bytes);
    glGenerateMipmap(mType);
    
    stbi_image_free(bytes);
}

void Texture::reserveMemory(GLint mipmapLevel, GLint internalFormat, GLsizei width, GLsizei height, GLenum format, GLenum type)
{
    bind();
    glTexImage2D(mType, mipmapLevel, internalFormat, width, height, 0, format, type, NULL);
}

void Texture::bind()
{
    glBindTexture(mType, mId);
}

void Texture::use(GLuint slot)
{
    glActiveTexture(GL_TEXTURE0 + slot);
    bind();
}

void Texture::unbind()
{
    glBindTexture(mType, 0);
}

void Texture::setFilters(GLint minFilter, GLint magFilter)
{
    mMinFilter = minFilter;
    mMagFilter = magFilter;
    glTexParameteri(mType, GL_TEXTURE_MIN_FILTER, minFilter);
    glTexParameteri(mType, GL_TEXTURE_MAG_FILTER, magFilter);
}

void Texture::setWrap(GLint wrapX, GLint wrapY)
{
    mWrapX = wrapX;
    mWrapY = wrapY;
    glTexParameteri(mType, GL_TEXTURE_WRAP_S, wrapX);
    glTexParameteri(mType, GL_TEXTURE_WRAP_T, wrapY);
}
