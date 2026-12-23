// Ad Maiorem Dei Gloriam!
#include "graphics/render_material.hpp"

void RenderMaterial::use(const Scene& scene)
{
    pShader->use();
    
    if (mIsSolidColor)
    {
        pShader->setVec3("uColor", mSolidColor);
    }
    else
    {
        pAlbedo->use(0);
        pShader->setInt("uMaterial.albedo", 0);
    }

    if (mIsLit)
    {
        if (pSpecular)
        {
            pSpecular->use(1);
            pShader->setInt("uMaterial.specular", 1);
        }

        pShader->setFloat("uMaterial.specularIntensity", mSpecularIntensity);
        pShader->setFloat("uMaterial.shininess", mShininess);
        pShader->setVec3("uAmbientColor", scene.ambientColor);
        pShader->setFloat("uAmbientIntensity", scene.ambientIntensity);

        pShader->setVec3("uDirectionalLight.direction", scene.directionalLights[0].direction);
        pShader->setVec3("uDirectionalLight.color", scene.directionalLights[0].color);
        pShader->setFloat("uDirectionalLight.intensity", scene.directionalLights[0].intensity);

        pShader->setVec3("uPointLight.position", scene.pointLights[0].position);
        pShader->setVec3("uPointLight.color", scene.pointLights[0].color);
        pShader->setFloat("uPointLight.intensity", scene.pointLights[0].intensity);

        pShader->setFloat("uPointLight.constant", scene.pointLights[0].constant);
        pShader->setFloat("uPointLight.linear", scene.pointLights[0].linear);
        pShader->setFloat("uPointLight.quadratic", scene.pointLights[0].quadratic);
    }    
    
}
