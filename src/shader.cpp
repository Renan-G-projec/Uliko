// Ad Maiorem Dei Gloriam!
#include <fstream>
#include <iostream>
#include <glm/gtc/type_ptr.hpp>
#include "shader.hpp"

Shader::Shader()
{
    mId = glCreateProgram();
}

Shader::Shader(const char* versrc, const char* fragsrc)
    : Shader()
{
    attach(versrc, GL_VERTEX_SHADER);
    attach(fragsrc, GL_FRAGMENT_SHADER);
    link();
}

Shader::~Shader()
{
    glDeleteShader(mId);
}

void Shader::attach(const char* filename, GLenum shaderType)
{
    std::ifstream file{filename};
    if (!file.is_open())
    {
        std::cerr << "Error: Could not find shader " << filename << ".\n";
        return;
    }

    std::string src;
    std::getline(file, src, '\0');
    const char* src_cstr = src.c_str();

    GLuint shader = glCreateShader(shaderType);

    glShaderSource(shader, 1, &src_cstr, NULL);
    glCompileShader(shader);

    GLint success;
    GLchar log[512];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(shader, sizeof(log) / sizeof(log[0]), NULL, log);
        std::cerr << "Error: Could not compile the shader " << filename << "\n    -> Reason: " << log << '\n';

        glDeleteShader(shader);
        return;
    }

    glAttachShader(mId, shader);
    glDeleteShader(shader);

    file.close();
}

void Shader::use()
{
    glUseProgram(mId);
}

void Shader::link()
{
    GLint success;
    GLchar log[512];

    glLinkProgram(mId);
    glGetProgramiv(mId, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(mId, sizeof(log) / sizeof(log[0]), NULL, log);
        std::cerr << "Error: Could not link shader of id " << mId << "\n    -> Reason: " << log << '\n';
        return;
    }
}

void Shader::setFloat(const char* uniform, const float val)
{
    glUniform1f(getUniformLocation(uniform), val);
}

void Shader::setBool(const char* uniform, const bool val)
{
    glUniform1i(getUniformLocation(uniform), static_cast<GLint>(val));
}

void Shader::setInt(const char* uniform, const int val)
{
    glUniform1i(getUniformLocation(uniform), val);
}

void Shader::setVec2(const char* uniform, const glm::vec2 val)
{
    glUniform2f(getUniformLocation(uniform), val.x, val.y);
}

void Shader::setVec3(const char* uniform, const glm::vec3 val)
{
    glUniform3f(getUniformLocation(uniform), val.x, val.y, val.z);
}

void Shader::setMat4(const char* uniform, const glm::mat4 val)
{
    glUniformMatrix4fv(getUniformLocation(uniform), 1, GL_FALSE, glm::value_ptr(val));
}

GLint Shader::getUniformLocation(const char* uniform)
{
    if (mUniformCache.contains(uniform)) return mUniformCache[uniform];
    return mUniformCache[uniform] = glGetUniformLocation(mId, uniform);
}
