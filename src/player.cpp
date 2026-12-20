// Ad Maiorem Dei Gloriam!
#include "player.hpp"
#include "BulletCollision/CollisionDispatch/btCollisionObject.h"
#include "BulletDynamics/Dynamics/btRigidBody.h"
#include "GLFW/glfw3.h"
#include "LinearMath/btTransform.h"
#include "LinearMath/btVector3.h"
#include "input_manager.hpp"
#include "object_registry.hpp"
#include "raycast.hpp"
#include "uliko_material.hpp"
#include "uliko_object.hpp"
#include <iostream>


void Player::setup(btDiscreteDynamicsWorld& physicsWorld)
{
    physicsWorld.addRigidBody(&mPhysicsBody.body);
    mPhysicsBody.body.setAngularFactor({0.0f, 0.0f, 0.0f});
    mPhysicsBody.body.setActivationState(DISABLE_DEACTIVATION);
    mPhysicsBody.body.setFriction(0.0f);
}

void Player::update(float dt, InputManager& inputManager, btDiscreteDynamicsWorld& physicsWorld, ObjectRegistry& objectRegistry, UlikoMaterialRegistry& ulikoMaterialRegistry)
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;

    calculateOnGround(physicsWorld);
    if (mIsOnGround)
    {
        if (inputManager.isKeyPressed(GLFW_KEY_SPACE))
        {
            mVelocity.y = mJumpForce;
            mIsOnGround = false;
        }
        else if (mVelocity.y < 0.0f)
        {
            mVelocity.y = 0.0f;
        }
    }
    else
    {
        mVelocity.y += physicsWorld.getGravity().y() * dt;
    }

    updateCamera(inputManager);

    glm::vec3 orientation = mCamera.getOrientation();
    orientation.y = 0.0f;

    glm::vec3 right = mCamera.getRight();
    right.y = 0.0f;

    if (inputManager.isKeyDown(GLFW_KEY_W)) mVelocity += orientation * mSpeed;
    if (inputManager.isKeyDown(GLFW_KEY_S)) mVelocity -= orientation * mSpeed;
    if (inputManager.isKeyDown(GLFW_KEY_D)) mVelocity += right * mSpeed;
    if (inputManager.isKeyDown(GLFW_KEY_A)) mVelocity -= right * mSpeed;

    mPhysicsBody.body.setLinearVelocity({mVelocity.x, mVelocity.y, mVelocity.z});

    syncWithPhysics();
    Raycast ray{mCamera.position, mCamera.getOrientation(), mMaterialGrabRange, objectRegistry, physicsWorld};
    if (ray.collided())
    {
        UlikoObject* object = ray.getUlikoObject();
        if (object && inputManager.isKeyPressed(GLFW_KEY_ENTER))
        {
            if (mHoldingMaterial == UlikoMaterial::UNMATERIAL && object->getMaterial() != UlikoMaterial::UNMATERIAL)
            {
                mHoldingMaterial = object->getMaterial();
                object->setMaterial(UlikoMaterial::UNMATERIAL, ulikoMaterialRegistry);
            }
            else if (mHoldingMaterial != UlikoMaterial::UNMATERIAL && object->getMaterial() == UlikoMaterial::UNMATERIAL)
            {
                object->setMaterial(mHoldingMaterial, ulikoMaterialRegistry);
                mHoldingMaterial = UlikoMaterial::UNMATERIAL;
            }
        }
    }
}

void Player::calculateOnGround(btDiscreteDynamicsWorld &physicsWorld)
{
    mIsOnGround = false;

    int numManifolds = physicsWorld.getDispatcher()->getNumManifolds();
    for (int i = 0; i < numManifolds; i++)
    {
        btPersistentManifold* contactManifold = physicsWorld.getDispatcher()->getManifoldByIndexInternal(i);
        btCollisionObject* objA = const_cast<btCollisionObject*>(contactManifold->getBody0());
        btCollisionObject* objB = const_cast<btCollisionObject*>(contactManifold->getBody1());

        if (objA == &mPhysicsBody.body || objB == &mPhysicsBody.body) {
            int numContacts = contactManifold->getNumContacts();
            for (int j = 0; j < numContacts; j++)
            {
                btManifoldPoint& pt = contactManifold->getContactPoint(j);
                if (pt.getDistance() < 0.05f)
                {

                    glm::vec3 normal{pt.m_normalWorldOnB.x(), pt.m_normalWorldOnB.y(), pt.m_normalWorldOnB.z()};
                    if (objB == &mPhysicsBody.body)
                        normal = -normal; 

                    if (glm::dot({0.0f, 1.0f, 0.0f}, normal) > 0.5f) 
                    {
                        mIsOnGround = true;
                        return;
                    }
                }
            }
        }
    }
}
void Player::updateCamera(InputManager& inputManager)
{
    glm::vec2 mouseDelta = inputManager.getMouseDelta();

    mCamera.yaw += mouseDelta.x * mSensitivity;
    mCamera.pitch -= mouseDelta.y * mSensitivity;

    if (mCamera.pitch > 89.0f) mCamera.pitch = 89.0f;
    else if (mCamera.pitch < -89.0f) mCamera.pitch = -89.0f;

}

void Player::syncWithPhysics()
{
    btVector3 physicsPosition = mPhysicsBody.body.getWorldTransform().getOrigin();
    setPosition({physicsPosition.x(), physicsPosition.y(), physicsPosition.z()});
}

void Player::setPosition(glm::vec3 position)
{
    mPosition = position;
    mCamera.position = position;

    btTransform physicsTransform = mPhysicsBody.body.getWorldTransform();
    physicsTransform.setOrigin({position.x, position.y, position.z});
    mPhysicsBody.body.setWorldTransform(physicsTransform);
}
