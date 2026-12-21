// Ad Maiorem Dei Gloriam!
#include "graphics/fbo.hpp"
#include "graphics/texture.hpp"
#include <iostream>


FBO::FBO(GLsizei width, GLsizei height, bool hasDepthAttachment, GLint minFilter, GLint magFilter)
{
    glGenFramebuffers(1, &mId);
    bind();

    mColorAttachment.reserveMemory(0, GL_RGBA8, width, height, GL_RGBA);
    mColorAttachment.setFilters(minFilter, magFilter);

    mColorAttachment.bind();
    glGenerateMipmap(GL_TEXTURE_2D);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mColorAttachment.getId(), 0);
    

    if (hasDepthAttachment)
    { 
        mDepthAttachment.reserveMemory(0, GL_DEPTH_COMPONENT32, width, height, GL_DEPTH_COMPONENT, GL_FLOAT);
        mDepthAttachment.setFilters(minFilter, magFilter);

        mDepthAttachment.bind();
        glGenerateMipmap(GL_TEXTURE_2D);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, mDepthAttachment.getId(), 0);
    }

    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cerr << "Error: Could not attach framebuffer. Error " << status << '\n';
    }
    
    unbind();
}

FBO::~FBO()
{
    glDeleteFramebuffers(1, &mId);
}

void FBO::bind()
{
    glBindFramebuffer(GL_FRAMEBUFFER, mId);
}

void FBO::unbind()
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void FBO::clear()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

