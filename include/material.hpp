// Ad Maiorem Dei Gloriam!
#pragma once

#include <glad/gl.h>
#include "texture.hpp"
#include "shader.hpp"
#include "scene.hpp"

class RenderMaterial 
{
public:
    RenderMaterial(Texture* albedo, Texture* specular, Shader* shader, const GLfloat specularIntensity, const GLfloat shininess)
        : albedo{albedo}, specular{specular}, shader{shader}, specularIntensity{specularIntensity}, shininess{shininess} {}
    RenderMaterial(const RenderMaterial&& other) = delete;

    virtual void use(const Scene& scene);

private:
    Texture* albedo;
    Texture* specular;
    Shader* shader;

    GLfloat specularIntensity;
    GLfloat shininess;
};
