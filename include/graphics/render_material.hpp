// Ad Maiorem Dei Gloriam!
#pragma once

#include <glad/gl.h>
#include "graphics/texture.hpp"
#include "graphics/shader.hpp"
#include "graphics/scene.hpp"

class RenderMaterial
{
public:
    // Ok, this is a dangerous constructor because if used before the setters can crash, so it has to be explicit
    explicit RenderMaterial() {};

    RenderMaterial(const glm::vec3& color, Shader* shader)
        : mIsSolidColor{true}, mSolidColor{color}, pShader{shader}, mIsLit{false} {}
    RenderMaterial(const glm::vec3& color, Texture* specular, Shader* shader, const GLfloat specularIntensity, const GLfloat shininess) 
        : mIsSolidColor{true}, mSolidColor{color}, pSpecular{specular}, pShader{shader}, mSpecularIntensity{specularIntensity}, mShininess{shininess}, mIsLit{true} {};
    RenderMaterial(Texture* albedo, Shader* shader)
        : mIsSolidColor{false}, pAlbedo{albedo}, pShader{shader}, mIsLit{false} {}
    RenderMaterial(Texture* albedo, Texture* specular, Shader* shader, const GLfloat specularIntensity, const GLfloat shininess)
        : mIsSolidColor{false}, pAlbedo{albedo}, pSpecular{specular}, pShader{shader}, mSpecularIntensity{specularIntensity}, mShininess{shininess}, mIsLit{true} {}

    virtual void use(const Scene& scene);

    // CHECK before if isSolidColor
    void setSolidColor(const glm::vec3& solidColor) {mSolidColor = solidColor; }
    glm::vec3 getSolidColor() const { return mIsSolidColor ? mSolidColor : glm::vec3{0.0f, 0.0f, 0.0f}; }

    // CHECK before if !isSolidColor
    void setAlbedo(Texture* albedo) {pAlbedo = albedo; }
    Texture* getAlbedo() const { return mIsSolidColor ? nullptr : pAlbedo; }

    void setShader(Shader* shader) { pShader = shader; }
    Shader* getShader() const { return pShader; }

    void setSpecular(Texture* specular) { pSpecular = specular; }
    Texture* getSpecular() const { return mIsLit ? pSpecular : nullptr; }

    void setIsLit(bool val) { mIsLit = val; }
    bool isLit() const { return mIsLit; }

    void setIsSolidColor(const bool val) { mIsSolidColor = val; }
    bool isSolidColor() const { return mIsSolidColor; }

    void setSpecularIntensity(const GLfloat intensity) { mSpecularIntensity = intensity; }
    GLfloat getSpecularIntensity() const { return mIsLit ? mSpecularIntensity : 0.0f; }

    void setShininess(GLfloat shininess) { mShininess = shininess; }
    GLfloat getShininess() const { return mIsLit ? mShininess : 0.0f; }

protected:
    bool mIsSolidColor = false;

    union {
        glm::vec3 mSolidColor;
        Texture* pAlbedo;
    };

    Texture* pSpecular {nullptr};
    Shader* pShader {nullptr};

    GLfloat mSpecularIntensity;
    GLfloat mShininess;

    bool mIsLit = true;
};