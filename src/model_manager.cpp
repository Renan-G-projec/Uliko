// Ad Maiorem Dei Gloriam!
#pragma once

#include "model_manager.hpp"
#include "model_loader.hpp"

Model& ModelManager::getModel(const char* path) noexcept
{
    if (mModels.contains(path)) return mModels.at(path);

    ModelLoader loader;
    auto pair = mModels.emplace(path, std::move(loader.loadModel(path)));

    return pair.first->second;
}
