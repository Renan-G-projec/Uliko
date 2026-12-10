// Ad Maiorem Dei Gloriam!
#include "fbo.hpp"

FBO::FBO(GLsizei width, GLsizei height, GLint minFilter, GLint magFilter)
{
    glGenFramebuffers(1, &mId);
    bind();

    mColorAttachment.reserveMemory(0, GL_RGB8, width, height);
    mColorAttachment.setFilters(minFilter, magFilter);

    mColorAttachment.bind();
    glFramebufferTexture2D(GL_TEXTURE_2D, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mColorAttachment.getId(), 0);
    

    mDepthAttachment.reserveMemory(0, GL_DEPTH_COMPONENT32, width, height);
    mDepthAttachment.setFilters(minFilter, magFilter);

    mDepthAttachment.bind();
    glFramebufferTexture2D(GL_TEXTURE_2D, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, mDepthAttachment.getId(), 0);
    unbind();
}

void FBO::bind()
{
    glBindFramebuffer(GL_FRAMEBUFFER, mId);
}

void FBO::unbind()
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


