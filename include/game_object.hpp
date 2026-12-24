// Ad Maiorem Dei Gloriam!
#pragma once

#include <glm/vec3.hpp>
#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>

#include "BulletCollision/CollisionShapes/btCollisionShape.h"
#include "graphics/render_material.hpp"
#include "graphics/model_loader.hpp"
#include "graphics/camera.hpp"
#include "graphics/scene.hpp"

class GameObject
{
public:
    // Constructs a static shaped object
    GameObject(btCollisionShape* shape) 
        : GameObject(nullptr, 0.0f, shape, nullptr) {};

    GameObject(Model* model, float mass, btCollisionShape* shape, RenderMaterial* optionalMaterial = nullptr)
        : pModel{model}, mBody{mass, &mMotionState, shape}, pMaterial{optionalMaterial}
    {}
    GameObject(glm::vec3 position, glm::vec3 scale, glm::vec3 rotation, float mass, btCollisionShape* shape, Model* model, RenderMaterial* optionalMaterial = nullptr)
        : mPosition{position}, mScale{scale}, mRotation{rotation}, pModel{model}, mBody{mass, &mMotionState, shape}, pMaterial{optionalMaterial}
    {}
    virtual void setup(btDiscreteDynamicsWorld& world);
    virtual void update(float dt);
    virtual void draw(const Scene& scene, const PerspectiveCamera& camera, Shader* optionalShader = nullptr);
    virtual void postDraw(const Scene& scene, const PerspectiveCamera& camera) {};

    void setMaterial(RenderMaterial* material) { pMaterial = material; }
    glm::mat4 getModelMatrix() const;

    void setPosition(glm::vec3 position);
    glm::vec3 getPosition() const;

    btRigidBody* getBody() { return &mBody; };
    const btRigidBody* getBody() const { return &mBody; }

protected:
    glm::vec3 mPosition{0.0f, 0.0f, 0.0f};
    glm::vec3 mScale{1.0f, 1.0f, 1.0f};
    glm::vec3 mRotation{0.0f, 0.0f, 0.0f};
    btDefaultMotionState mMotionState{};
    btRigidBody mBody;

    Model* pModel{nullptr};
    RenderMaterial* pMaterial{nullptr};
};
