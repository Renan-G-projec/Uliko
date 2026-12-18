// Ad Maiorem Dei Gloriam!
#pragma once

#include <glad/gl.h>
#include <string>
#include <unordered_map>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec2.hpp>

class Shader
{
public:
    Shader();
    Shader(const char *versrc, const char *fragsrc);

    Shader(Shader&& other);
    Shader(const Shader& other) = delete;
    ~Shader();

    void use();

    void attach(const char* filename, GLenum shaderType);
    void link();

    void setFloat(const char* uniform, const float val);
    void setBool(const char* uniform, const bool val);
    void setInt(const char* uniform, const int val);
    void setVec4(const char* uniform, const glm::vec4& val);
    void setVec3(const char* uniform, const glm::vec3& val);
    void setVec2(const char* uniform, const glm::vec2& val);
    void setMat4(const char* uniform, const glm::mat4& val);

private:
    std::unordered_map<const char*, GLint> mUniformCache;
    
    GLuint mId;

    GLint getUniformLocation(const char* uniform);

    #ifndef NDEBUG
        std::vector<std::string> mShaderSources;
    #endif
};
