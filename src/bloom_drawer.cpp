// Ad Maiorem Dei Gloriam!
#include "graphics/bloom_drawer.hpp"
#include "graphics/fbo.hpp"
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

void BloomDrawer::renderObject(const Scene &scene, const PerspectiveCamera &camera, GameObject &object, const glm::vec4 &color, short passes)
{
    assert(passes > 0 && "Error: Cannot render something with 0 passes");

    mMaskFbo.bind();

    object.draw(scene, camera, &mMaskShader);
    
    mBlurFboA.bind();    

    mMaskFbo.getColorTexture()->use(0);
    mBlurShader.use();
    mBlurShader.setVec4("uColor", color);
    mBlurShader.setInt("uMaskTexture", 0);
    mBlurShader.setInt("uPreviousBlur", 1);

    bool horizontal = false;

    float step = glm::min(0.005f, 0.005f * 1 / (object.getPosition() - camera.position).length());

    mMaskFbo.getColorTexture()->use(0);
    mBlurShader.setFloat("uStep", step);
    mBlurShader.setBool("uIsFirstPass", true);
    mBlurShader.setBool("uIsHorizontal", horizontal);

    passes--;

    mScreenRec.draw();

    FBO* currentFbo = &mBlurFboB;
    FBO* otherFbo = &mBlurFboA;

    glEnable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);

    for (short pass = passes; pass > 0; --pass)
    {
        horizontal = !horizontal;
        step *= 0.9;
        currentFbo->bind();
        otherFbo->getColorTexture()->use(1);

        mBlurShader.setFloat("uStep", step);
        mBlurShader.setBool("uIsFirstPass", false);
        mBlurShader.setBool("uIsHorizontal", horizontal);

        mScreenRec.draw();

        currentFbo = std::exchange(otherFbo, currentFbo);
    }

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
