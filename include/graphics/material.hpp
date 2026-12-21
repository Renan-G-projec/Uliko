// Ad Maiorem Dei Gloriam!
#pragma once

#include <BulletDynamics/Dynamics/btRigidBody.h>
#include <glad/gl.h>
#include "graphics/texture.hpp"
#include "graphics/shader.hpp"
#include "graphics/scene.hpp"

class RenderMaterial
{
public:
    RenderMaterial(const glm::vec3& color, Shader* shader)
        : mIsSolidColor{true}, mSolidColor{color}, pShader{shader}, mIsLit{false} {}
    RenderMaterial(const glm::vec3& color, Texture* specular, Shader* shader, const GLfloat specularIntensity, const GLfloat shininess) 
        : mIsSolidColor{true}, mSolidColor{color}, pSpecular{specular}, pShader{shader}, mSpecularIntensity{specularIntensity}, mShininess{shininess}, mIsLit{true} {};
    RenderMaterial(Texture* albedo, Shader* shader)
        : mIsSolidColor{false}, pAlbedo{albedo}, pShader{shader}, mIsLit{false} {}
    RenderMaterial(Texture* albedo, Texture* specular, Shader* shader, const GLfloat specularIntensity, const GLfloat shininess)
        : mIsSolidColor{false}, pAlbedo{albedo}, pSpecular{specular}, pShader{shader}, mSpecularIntensity{specularIntensity}, mShininess{shininess}, mIsLit{true} {}

    virtual void use(const Scene& scene);

    glm::vec3 getColor() const { return mIsSolidColor ? mSolidColor : glm::vec3{0.0f, 0.0f, 0.0f}; }
    Texture* getAlbedo() const { return mIsSolidColor ? nullptr : pAlbedo; }
    Texture* getSpecular() const { return mIsLit ? pSpecular : nullptr; }
    virtual Shader* getShader() const { return pShader; }
    GLfloat getSpecularIntensity() const { return mIsLit ? mSpecularIntensity : 0.0f; }
    GLfloat getShininess() const { return mIsLit ? mShininess : 0.0f; }

    bool isLit() const { return mIsLit; }
    bool isSolidColor() const { return mIsSolidColor; }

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

struct PhysicsMaterial
{
    float density = 1.0f; // kg -> meters
    float elasticity = 0.1f; // If were foing 10m/s them we should return 1m/s
};

struct GameMaterial
{
    PhysicsMaterial physicsMaterial;
    RenderMaterial renderMaterial;
};
