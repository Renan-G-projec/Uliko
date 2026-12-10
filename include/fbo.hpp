// Ad Maiorem Dei Gloriam!
#pragma once

#include <glad/gl.h>
#include "texture.hpp"

class FBO
{
    FBO(GLsizei width, GLsizei height);
    FBO(const FBO& other) = delete;
    FBO(FBO&& other);
    ~FBO();

    void bind();
    static void unbind(); // Binds to default screen

    Texture* getTexture();

private:
    GLuint mId;
    Texture mTexture;
};
