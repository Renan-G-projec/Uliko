// Ad Maiorem Dei Gloriam!
#pragma once

#include <string>
#include <unordered_map>
#include "graphics/texture.hpp"

class TextureManager
{
public:
    TextureManager() = default;
    TextureManager(const TextureManager& other) = delete;
    
    Texture* getTexture(const std::string& path);

private:
    std::unordered_map<std::string, Texture> mTextures;
};

