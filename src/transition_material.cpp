// Ad Maiorem Dei Gloriam!
#include "transition_material.hpp"

void TransitionRenderMaterial::use(const Scene& scene)
{
    pShader->use();
    pShader->setFloat("uTime", mTime);

    pShader->setVec3("uPlane.normal", mDirection);
    pShader->setFloat("uPlane.scalar", mProgress);
    pShader->setFloat("uTime", mTime);
    
    pAlbedo->use(0);
    pSpecular->use(1);

    pNewMaterial->getAlbedo()->use(2);
    pNewMaterial->getAlbedo()->use(3);

    pShader->setInt("uOldMaterial.albedo", 0);
    pShader->setInt("uOldMaterial.specular", 1);
    pShader->setFloat("uOldMaterial.specularIntensity", mSpecularIntensity);
    pShader->setFloat("uOldMaterial.shininess", mShininess);

    pShader->setInt("uNewMaterial.albedo", 2);
    pShader->setInt("uNewMaterial.specular", 3);
    pShader->setFloat("uNewMaterial.specularIntensity", pNewMaterial->getSpecularIntensity());
    pShader->setFloat("uNewMaterial.shininess", pNewMaterial->getShininess());

    pShader->setVec3("uAmbientColor", scene.ambientColor);
    pShader->setFloat("uAmbientIntensity", scene.ambientIntensity);
}

void TransitionRenderMaterial::update(const float time)
{
    mTime = time;
}
