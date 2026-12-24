// Ad Maiorem Dei Gloriam!
#include "graphics/texture_manager.hpp"

Texture* TextureManager::getTexture(const std::string &path)
{
    auto it = mTextures.find(path);
    if (it != mTextures.end()) return &it->second;

    Texture* newTexture = &mTextures.emplace(path, Texture{}).first->second;
    newTexture->loadFromFile(path.c_str());
    return newTexture;
}
