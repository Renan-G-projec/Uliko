// Ad Maiorem Dei Gloriam!
#pragma once

#include "material.hpp"
#include "shader.hpp"
#include "texture.hpp"
#include <unordered_map>

enum class UlikoMaterial
{
    UNMATERIAL,
    RUBBER,
    LEAD,
    GLASS,
    WOOD
};

class UlikoMaterialRegistry
{
public:
    UlikoMaterialRegistry(); // Loads textures and shaders, materials etc

    GameMaterial getData(const UlikoMaterial material);

private:
    std::unordered_map<UlikoMaterial, GameMaterial> mMaterials;
    std::unordered_map<UlikoMaterial, Shader> mShaders;
    std::unordered_map<UlikoMaterial, Texture> mAlbedoTextures;
    std::unordered_map<UlikoMaterial, Texture> mSpecularTextures;
};
