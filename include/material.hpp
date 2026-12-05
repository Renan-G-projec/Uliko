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
        : pAlbedo{albedo}, pSpecular{specular}, pShader{shader}, mSpecularIntensity{specularIntensity}, mShininess{shininess} {}

    virtual void use(const Scene& scene);

    Texture* getAlbedo() const { return pAlbedo; }
    Texture* getSpecular() const { return pSpecular; }
    virtual Shader* getShader() const { return pShader; }

    GLfloat getSpecularIntensity() const { return mSpecularIntensity; }
    GLfloat getShininess() const { return mShininess; }

protected:
    Texture* pAlbedo;
    Texture* pSpecular;
    Shader* pShader;

    GLfloat mSpecularIntensity;
    GLfloat mShininess;
};
