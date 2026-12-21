// Ad Maiorem Dei Gloriam!
#pragma once

#include <unordered_map>
#include "graphics/shader.hpp"

class ShaderManager
{
public:
    ShaderManager() = default;
    ShaderManager(const ShaderManager& other) = delete;

    void loadShader(const std::string& name, const char* vertSrc, const char* fragSrc) noexcept;
    Shader* getShader(const std::string& name) noexcept;

private:
    std::unordered_map<std::string, Shader> mShaders;
};

