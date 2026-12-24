// Ad Maiorem Dei Gloriam!
#pragma once

#include "graphics/model_manager.hpp"
#include "graphics/model_loader.hpp"

Model* ModelManager::getModel(const std::string& path) noexcept
{
    auto it = mModels.find(path);
    
    if (it != mModels.end()) return &it->second;

    ModelLoader loader;
    std::optional<Model> model = loader.loadModel(path, rTextureManager, rShaderManager);
    if (!model.has_value()) return nullptr;
    auto pair = mModels.emplace(path, std::move(model.value()));

    return &pair.first->second;
}
