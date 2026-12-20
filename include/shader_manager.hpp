// Ad Maiorem Dei Gloriam!
#pragma once

#include "shader.hpp"
#include <unordered_map>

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

