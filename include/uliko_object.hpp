// Ad Maiorem Dei Gloriam!
#pragma once

#include "transition_material.hpp"
#include "game_object.hpp"

class UlikoObject : public GameObject
{
public:
    UlikoObject(Model* model, TransitionRenderMaterial* material)
        : GameObject(model, material) {};
    UlikoObject(glm::vec3 position, glm::vec3 scale, glm::vec3 rotation, Model* model, TransitionRenderMaterial* material)
        : GameObject(position, scale, rotation, model, material) {}

    virtual void update(float dt) override;
    virtual void draw(const Scene& scene, const PerspectiveCamera& camera) override;

};
