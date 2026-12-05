// Ad Maiorem Dei Gloriam!
#pragma once

#include "BulletCollision/CollisionShapes/btCollisionShape.h"
#include "transition_material.hpp"
#include "game_object.hpp"

class UlikoObject : public GameObject
{
public:
    UlikoObject(Model* model, TransitionRenderMaterial* material, float mass, btCollisionShape* shape)
        : GameObject(model, material, mass, shape) {};
    UlikoObject(glm::vec3 position, glm::vec3 scale, glm::vec3 rotation, float mass, btCollisionShape* shape, Model* model, TransitionRenderMaterial* material)
        : GameObject(position, scale, rotation, mass, shape, model, material) {}

    virtual void update(float dt) override;
    virtual void draw(const Scene& scene, const PerspectiveCamera& camera) override;

};
