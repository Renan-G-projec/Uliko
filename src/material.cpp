// Ad Maiorem Dei Gloriam!
#include "material.hpp"

void RenderMaterial::use(const Scene& scene)
{
    shader->use();
    
    albedo->use(0);
    specular->use(1);

    shader->setInt("uMaterial.albedo", 0);
    shader->setInt("uMaterial.specular", 1);
    shader->setFloat("uMaterial.specularIntensity", specularIntensity);
    shader->setFloat("uMaterial.shininess", shininess);
    shader->setVec3("uAmbientColor", scene.ambientColor);
    shader->setFloat("uAmbientIntensity", scene.ambientIntensity);
}
