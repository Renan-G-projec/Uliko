// Ad Maiorem Dei Gloriam!
#include "graphics/transition_material.hpp"

void TransitionRenderMaterial::use(const Scene& scene)
{
    if (mTransitioning && pNewMaterial)
    {
        pTransitionShader->use();
        pTransitionShader->setFloat("uTime", mProgramTime);

        pTransitionShader->setVec3("uPlane.normal", mDirection);
        pTransitionShader->setFloat("uPlane.scalar", mProgress);
        pTransitionShader->setFloat("uTime", mProgramTime);

        pTransitionShader->setVec3("uMaterialOverlayColor", mTransitionOverlayColor);
        pTransitionShader->setFloat("uMaterialOverlayColorIntesity", mTransitionOverlayIntensity);

        pTransitionShader->setVec3("uTransitionBorderColor", mBorderColor);
        pTransitionShader->setFloat("uTransitionBorderSize", mBorderSize);
        
        pAlbedo->use(0);
        pSpecular->use(1);

        pNewMaterial->getAlbedo()->use(2);
        pNewMaterial->getSpecular()->use(3);

        pTransitionShader->setInt("uOldMaterial.albedo", 0);
        pTransitionShader->setInt("uOldMaterial.specular", 1);
        pTransitionShader->setFloat("uOldMaterial.specularIntensity", mSpecularIntensity);
        pTransitionShader->setFloat("uOldMaterial.shininess", mShininess);

        pTransitionShader->setInt("uNewMaterial.albedo", 2);
        pTransitionShader->setInt("uNewMaterial.specular", 3);
        pTransitionShader->setFloat("uNewMaterial.specularIntensity", pNewMaterial->getSpecularIntensity());
        pTransitionShader->setFloat("uNewMaterial.shininess", pNewMaterial->getShininess());

        pTransitionShader->setVec3("uAmbientColor", scene.ambientColor);
        pTransitionShader->setFloat("uAmbientIntensity", scene.ambientIntensity);


        pTransitionShader->setVec3("uPointLight.position", scene.pointLights[0].position);
        pTransitionShader->setVec3("uPointLight.color", scene.pointLights[0].color);
        pTransitionShader->setFloat("uPointLight.intensity", scene.pointLights[0].intensity);
    }
    else 
    {
        RenderMaterial::use(scene);
    }
}

void TransitionRenderMaterial::update(const float dt)
{
    mProgramTime += dt;

    if (mTransitioning)
    {
        mTimerToTransition -= dt;
    }

    mProgress = 1.0f - (mTimerToTransition / mTimeToTransition);

    if (mTransitioning && mTimerToTransition < 0.0f)
    {
        pAlbedo = pNewMaterial->getAlbedo();
        pSpecular = pNewMaterial->getSpecular();
        pShader = pNewMaterial->getShader();

        mSpecularIntensity = pNewMaterial->getSpecularIntensity();
        mShininess = pNewMaterial->getShininess();

        mTransitioning = false;
    }
}

bool TransitionRenderMaterial::transitionTo(RenderMaterial* material, float timeToTransition)
{
    if (mTransitioning || !material) return false;

    mProgress = 0.0f;
    mTimeToTransition = timeToTransition;
    mTimerToTransition = mTimeToTransition;
    mTransitioning = true;

    pNewMaterial = material;

    return true;
}
