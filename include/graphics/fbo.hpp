// Ad Maiorem Dei Gloriam!
#pragma once

#include <glad/gl.h>
#include "graphics/texture.hpp"

class FBO
{
public:
    FBO(GLsizei width, GLsizei height, bool hasDepthBuffer = true, GLint minFilter = GL_LINEAR, GLint magFilter = GL_LINEAR);
    FBO(const FBO& other) = delete;
    FBO(FBO&& other); // To implement;
    ~FBO();

    void bind();
    static void unbind(); // Binds to default screen
    
    void clear();

    Texture* getColorTexture() { return &mColorAttachment; }

private:
    GLuint mId;
    Texture mColorAttachment;
    Texture mDepthAttachment;
};
