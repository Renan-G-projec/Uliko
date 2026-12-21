// Ad Maiorem Dei Gloriam!
#pragma once

#include <glm/vec3.hpp>
#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>

#include "BulletCollision/CollisionShapes/btCollisionShape.h"
#include "graphics/material.hpp"
#include "graphics/model_loader.hpp"
#include "graphics/camera.hpp"
#include "graphics/scene.hpp"

class GameObject
{
public:
    // Constructs a static shaped object
    GameObject(btCollisionShape* shape) 
        : GameObject(nullptr, nullptr, 0.0f, shape) {};

    GameObject(Model* model, RenderMaterial* material, float mass, btCollisionShape* shape)
        : pModel{model}, pMaterial{material}, mBody{mass, nullptr, shape} 
    {
        btTransform transform;
        transform.setIdentity();
        transform.setOrigin({mPosition.x, mPosition.y, mPosition.z});
        btDefaultMotionState* motionState = new btDefaultMotionState(transform);
        mBody.setMotionState(motionState);
        mBody.setWorldTransform(transform);
    }
    GameObject(glm::vec3 position, glm::vec3 scale, glm::vec3 rotation, float mass, btCollisionShape* shape, Model* model, RenderMaterial* material)
        : mPosition{position}, mScale{scale}, mRotation{rotation}, mBody{mass, nullptr, shape}, pModel{model}, pMaterial{material}
    {
        btTransform transform;
        transform.setIdentity();
        transform.setOrigin({mPosition.x, mPosition.y, mPosition.z});
        btDefaultMotionState* motionState = new btDefaultMotionState(transform);
        mBody.setMotionState(motionState);
        mBody.setWorldTransform(transform);
    }
    virtual void update(float dt);
    virtual void draw(const Scene& scene, const PerspectiveCamera& camera, Shader* optionalShader = nullptr);
    virtual void postDraw(const Scene& scene, const PerspectiveCamera& camera) {};
    virtual void onLookRaycast() {};

    void setMaterial(RenderMaterial* material) { pMaterial = material; }
    glm::mat4 getModelMatrix() const;

    glm::vec3 getPosition() const { return mPosition; }
    void setPosition(glm::vec3 position);

    btRigidBody* getBody() { return &mBody; };
    const btRigidBody* getBody() const { return &mBody; }

protected:
    glm::vec3 mPosition{0.0f, 0.0f, 0.0f};
    glm::vec3 mScale{1.0f, 1.0f, 1.0f};
    glm::vec3 mRotation{0.0f, 0.0f, 0.0f};
    btRigidBody mBody;

    Model* pModel{nullptr};
    RenderMaterial* pMaterial{nullptr};
};
