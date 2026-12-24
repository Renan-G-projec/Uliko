// Ad Maiorem Dei Gloriam!
#pragma once

#include <unordered_map>
#include "graphics/model_loader.hpp"

class ModelManager
{
public:
    ModelManager(TextureManager& textureManager, ShaderManager& shaderManager) 
        :   rTextureManager{textureManager}, rShaderManager{shaderManager}
    {}
    ModelManager(const ModelManager& other) = delete;
    
    Model* getModel(const std::string& path) noexcept;

private:
    std::unordered_map<std::string, Model> mModels;

    TextureManager& rTextureManager;
    ShaderManager& rShaderManager;
};
