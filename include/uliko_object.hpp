// Ad Maiorem Dei Gloriam!
#pragma once

#include "BulletCollision/CollisionShapes/btCollisionShape.h"
#include "camera.hpp"
#include "transition_material.hpp"
#include "game_object.hpp"

class UlikoObject : public GameObject
{
public:
    UlikoObject(Model* model, const TransitionRenderMaterial& material, Shader* borderShader, float mass, btCollisionShape* shape)
        : GameObject(model, &mMaterial, mass, shape), mMaterial{material}, pBorderShader{borderShader} {};
    UlikoObject(glm::vec3 position, glm::vec3 scale, glm::vec3 rotation, Shader* borderShader, float mass, btCollisionShape* shape, Model* model, const TransitionRenderMaterial& material)
        : GameObject(position, scale, rotation, mass, shape, model, &mMaterial), mMaterial{material}, pBorderShader{borderShader} {}


    virtual void update(float dt) override;
    virtual void draw(const Scene& scene, const PerspectiveCamera& camera, Shader* optionalShader = nullptr) override;
    virtual void postDraw(const Scene& scene, const PerspectiveCamera& camera) override;
    virtual void onLookRaycast() override;

private:
    TransitionRenderMaterial mMaterial;
    bool mShallDrawBorder {false};

    Shader* pBorderShader {nullptr};

};
