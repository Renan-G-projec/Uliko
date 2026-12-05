// Ad Maiorem Dei Gloriam!
#pragma once

#include <glm/vec3.hpp>
#include "material.hpp"
#include "model_loader.hpp"
#include "camera.hpp"
#include "scene.hpp"

class GameObject
{
public:
    GameObject(Model* model, RenderMaterial* material)
        : pModel{model}, pMaterial{material} {}
    GameObject(glm::vec3 position, glm::vec3 scale, glm::vec3 rotation, Model* model, RenderMaterial* material)
        : mPosition{position}, mScale{scale}, mRotation{rotation}, pModel{model}, pMaterial{material} {}

    virtual void update(float dt);
    virtual void draw(const Scene& scene, const PerspectiveCamera& camera);

    void setMaterial(RenderMaterial* material) { pMaterial = material; }
    glm::mat4 getModelMatrix() const;

protected:
    glm::vec3 mPosition{0.0f, 0.0f, 0.0f};
    glm::vec3 mScale{1.0f, 1.0f, 1.0f};
    glm::vec3 mRotation{0.0f, 0.0f, 0.0f};

    Model* pModel{nullptr};
    RenderMaterial* pMaterial{nullptr};
};
