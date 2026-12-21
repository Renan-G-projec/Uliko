// Ad Maiorem Dei Gloriam!
#pragma once

#include <unordered_map>
#include "graphics/shader.hpp"

class ShaderManager
{
public:
    ShaderManager() = default;
    ShaderManager(const ShaderManager& other) = delete;

    void loadShader(const char* name, const char* vertSrc, const char* fragSrc) noexcept;
    Shader* getShader(const char* name) noexcept;

private:
    std::unordered_map<const char*, Shader> mShaders;
};

