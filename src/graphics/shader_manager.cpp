// Ad Maiorem Dei Gloriam!

#include "graphics/shader.hpp"
#include "graphics/shader_manager.hpp"

void ShaderManager::loadShader(const std::string& name, const char* vertSrc, const char* fragSrc) noexcept
{
    if (mShaders.contains(name)) return;

    mShaders.emplace(name, Shader{vertSrc, fragSrc});
}

Shader* ShaderManager::getShader(const std::string& name) noexcept
{
    if (mShaders.contains(name)) return &mShaders.find(name)->second;

    return nullptr;
}
