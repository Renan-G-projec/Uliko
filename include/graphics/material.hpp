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
