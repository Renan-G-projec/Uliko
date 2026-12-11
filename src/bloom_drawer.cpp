// Ad Maiorem Dei Gloriam!
#include "bloom_drawer.hpp"
#include "fbo.hpp"
#include <utility>

void BloomDrawer::clear()
{
    mMaskFbo.bind();
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    mBlurFboA.bind();
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    mBlurFboB.bind();
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    FBO::unbind();
}

void BloomDrawer::renderObject(const Scene &scene, const PerspectiveCamera &camera, GameObject &object, const glm::vec3 &color, short passes)
{
    assert(passes > 0 && "Error: Cannot render something with 0 passes");

    mMaskFbo.bind();

    object.draw(scene, camera, pMaskShader);
    
    mBlurFboA.bind();    

    mMaskFbo.getColorTexture()->use(0);
    pBlurShader->use();
    pBlurShader->setVec3("uColor", color);
    pBlurShader->setInt("uMaskTexture", 0);
    pBlurShader->setInt("uPreviousBlur", 1);

    bool horizontal = false;

    mMaskFbo.getColorTexture()->use(0);
    pBlurShader->setBool("uIsFirstPass", true);
    pBlurShader->setBool("uIsHorizontal", horizontal);

    passes--;

    mScreenRec.draw();

    FBO* currentFbo = &mBlurFboB;
    FBO* otherFbo = &mBlurFboA;

    for (short pass = passes; pass > 0; --pass)
    {
        horizontal = !horizontal;
        currentFbo->bind();
        otherFbo->getColorTexture()->use(1);

        pBlurShader->setBool("uIsFirstPass", false);
        pBlurShader->setBool("uIsHorizontal", horizontal);

        mScreenRec.draw();

        currentFbo = std::exchange(otherFbo, currentFbo);
    }

    glEnable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glBlendFunc(GL_ONE, GL_ONE);

    // Remove from bloom the mask
    glBlendEquation(GL_FUNC_REVERSE_SUBTRACT);

    pLastDrawFBO = otherFbo;
    otherFbo->bind();

    pScreenShader->use();
    pScreenShader->setInt("uBlurToDraw", 0);

    mMaskFbo.getColorTexture()->use(0);

    mScreenRec.draw();

    glBlendEquation(GL_FUNC_ADD);

    FBO::unbind();

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

void BloomDrawer::renderBloom()
{
    if (!pLastDrawFBO) return;

    glEnable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);

    pScreenShader->use();
    pScreenShader->setInt("uBlurToDraw", 0);
    pLastDrawFBO->getColorTexture()->use(0);

    mScreenRec.draw();

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}
