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
    WOOD
};

class UlikoMaterialRegistry
{
public:
    UlikoMaterialRegistry(); // Loads textures and shaders, materials etc
    UlikoMaterialRegistry(const UlikoMaterialRegistry& other) = delete;

    GameMaterial& getData(const UlikoMaterial material) { return mMaterials.at(material); };
    Shader* getMaterialShader() { return &mMaterialShader; }

private:
    std::unordered_map<UlikoMaterial, GameMaterial> mMaterials;
    std::unordered_map<UlikoMaterial, Texture> mAlbedoTextures;
    std::unordered_map<UlikoMaterial, Texture> mSpecularTextures;

    Shader mMaterialShader;
};
