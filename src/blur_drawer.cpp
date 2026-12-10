// Ad Maiorem Dei Gloriam!
#include "blur_drawer.hpp"
#include "fbo.hpp"
#include "iostream"

void BlurDrawer::drawObjectAndBlur(const Scene &scene, const PerspectiveCamera &camera, GameObject &object, const glm::vec3 &color)
{
    mMaskFbo.bind();

    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    object.draw(scene, camera, pMaskShader);
    
    mBlurFbo.bind();    
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    pBlurShader->use();

    mMaskFbo.getColorTexture()->use(0);
    pBlurShader->setVec3("uColor", color);
    pBlurShader->setInt("uMaskTexture", 0);
    pBlurShader->setBool("uIsFirstPass", true);
    pBlurShader->setBool("uIsHorizontal", true);

    mScreenRec.draw();
/*
    mMaskFbo.getColorTexture()->use(0);
    mBlurFbo.getColorTexture()->use(1);
    pBlurShader->setVec3("uColor", color);
    pBlurShader->setInt("uMaskTexture", 0);
    pBlurShader->setInt("uPreviousBlur", 1);
    pBlurShader->setBool("uIsFirstPass", false);
    pBlurShader->setBool("uIsHorizontal", false);
    mScreenRec.draw();
*/

    mBlurFbo.unbind();

    glEnable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glBlendFunc(GL_ONE, GL_ONE);
    pScreenShader->use();
    mBlurFbo.getColorTexture()->use(0);
    pScreenShader->setInt("uBlurToDraw", 0);

    mScreenRec.draw();
    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
}
