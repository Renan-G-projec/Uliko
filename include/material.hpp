// Ad Maiorem Dei Gloriam!
#pragma once

#include <glad/gl.h>
#include "texture.hpp"
#include "shader.hpp"
#include "scene.hpp"

class RenderMaterial 
{
public:
    RenderMaterial(Texture* albedo, Shader* shader, const GLfloat shininess)
        : albedo{albedo}, shader{shader}, shininess{shininess} {}
    RenderMaterial(const RenderMaterial&& other) = delete;

    virtual void use(const Scene& scene);

private:
    Texture* albedo;
    Shader* shader;

    GLfloat shininess;
};
