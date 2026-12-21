// Ad Maiorem Dei Gloriam!
#pragma once

#include <BulletCollision/CollisionShapes/btCollisionShape.h>

#include "graphics/camera.hpp"
#include "graphics/transition_material.hpp"

#include "game_object.hpp"
#include "uliko_material.hpp"

class UlikoObject : public GameObject
{
public:
    UlikoObject(Model* model, const TransitionRenderMaterial& material, Shader* borderShader, float mass, btCollisionShape* shape)
        : GameObject(model, &mMaterial, mass, shape), mBaseMass{mass}, mMaterial{material}, pBorderShader{borderShader} 
    {
        mBody.setFriction(10.0f);
    };
    UlikoObject(glm::vec3 position, glm::vec3 scale, glm::vec3 rotation, Shader* borderShader, float mass, btCollisionShape* shape, Model* model, const TransitionRenderMaterial& material)
        : GameObject(position, scale, rotation, mass, shape, model, &mMaterial), mBaseMass{mass}, mMaterial{material}, pBorderShader{borderShader}
    {
        mBody.setFriction(10.0f);
    };

    virtual void update(float dt) override;
    virtual void draw(const Scene& scene, const PerspectiveCamera& camera, Shader* optionalShader = nullptr) override;
    virtual void postDraw(const Scene& scene, const PerspectiveCamera& camera) override;
    virtual void onLookRaycast() override;

    UlikoMaterial getMaterial() const { return mUlikoMaterial; }
    void setMaterial(const UlikoMaterial material, UlikoMaterialRegistry& registry);

private:
    TransitionRenderMaterial mMaterial;
    bool mShallDrawBorder {false};
    UlikoMaterial mUlikoMaterial = UlikoMaterial::UNMATERIAL;

    float mBaseMass = 0.0f;

    Shader* pBorderShader {nullptr};
};
