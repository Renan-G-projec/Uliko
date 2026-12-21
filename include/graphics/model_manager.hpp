// Ad Maiorem Dei Gloriam!
#pragma once

#include <unordered_map>
#include "graphics/model_loader.hpp"

class ModelManager
{
public:
    ModelManager() = default;
    ModelManager(const ModelManager& other) = delete;
    
    Model& getModel(const char* path) noexcept;

private:
    std::unordered_map<const char*, Model> mModels;
};
