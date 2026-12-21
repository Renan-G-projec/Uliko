// Ad Maiorem Dei Gloriam!
#include "uliko_material.hpp"
#include "graphics/material.hpp"

UlikoMaterialRegistry::UlikoMaterialRegistry()
    : mMaterialShader{"assets/shaders/main.vert", "assets/shaders/main.frag"}
{
    auto registerMaterial = [&](UlikoMaterial id, PhysicsMaterial material, GLfloat specularIntensity, GLfloat shininess, const char *albedoPath, const char *specularPath)
    {
        Texture albedo{};
        Texture specular{};

        albedo.loadFromFile(albedoPath);
        specular.loadFromFile(specularPath);

        auto albedoIt = mAlbedoTextures.emplace(id, std::move(albedo)).first;
        auto specularIt = mSpecularTextures.emplace(id, std::move(specular)).first;
        
        mMaterials.emplace(id, GameMaterial{material, {&albedoIt->second, &specularIt->second, &mMaterialShader, specularIntensity, shininess}});
    };
    
    registerMaterial(UlikoMaterial::UNMATERIAL, {0.0f, 0.0f}, 1.0f, 1.0f, "assets/textures/unmaterial_albedo.jpg", "assets/textures/unmaterial_specular.jpg");
    registerMaterial(UlikoMaterial::RUBBER, {1.0f, 0.7f}, 1.0f, 1.0f, "assets/textures/rubber_albedo.png", "assets/textures/rubber_specular.png");
    registerMaterial(UlikoMaterial::LEAD, {2.0f, 0.05f}, 1.0f, 1.0f, "assets/textures/lead_albedo.png", "assets/textures/lead_specular.png");
    registerMaterial(UlikoMaterial::WOOD, {0.8f, 0.2f}, 1.0f, 1.0f, "assets/textures/wood_albedo.jpg", "assets/textures/wood_specular.jpg");
    
}
