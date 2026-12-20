// Ad Maiorem Dei Gloriam!
#pragma once

#include "model_loader.hpp"
#include <unordered_map>

class ModelManager
{
public:
    ModelManager() = default;
    ModelManager(const ModelManager& other) = delete;
    
    Model& getModel(const char* path) noexcept;

private:
    std::unordered_map<const char*, Model> mModels;
};
