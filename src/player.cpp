// Ad Maiorem Dei Gloriam!
#include "player.hpp"
#include "BulletDynamics/Dynamics/btRigidBody.h"
#include "LinearMath/btTransform.h"
#include "LinearMath/btVector3.h"


void Player::setup(btDiscreteDynamicsWorld& physicsWorld)
{
    physicsWorld.addRigidBody(&mPhysicsBody.body);
    mPhysicsBody.body.setAngularFactor({0.0f, 0.0f, 0.0f});
}

void Player::update(float dt, InputManager& inputManager, btDiscreteDynamicsWorld& physicsWorld)
{
    calculateOnGround(physicsWorld);
    if (mIsOnGround)
    {
        mVelocity.y = 0.0f;
    }
    else
    {
        mVelocity.y += physicsWorld.getGravity().y() * dt;
    }

    btTransform trans;
    mPhysicsBody.motionState.getWorldTransform(trans); // ou getWorldTransform()
    trans.setOrigin(trans.getOrigin() + btVector3{mVelocity.x * dt, mVelocity.y * dt, mVelocity.z * dt});
    mPhysicsBody.motionState.setWorldTransform(trans);
    mPhysicsBody.body.setWorldTransform(trans);
    syncWithPhysics();
}

void Player::calculateOnGround(btDiscreteDynamicsWorld &physicsWorld)
{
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
                if (pt.getDistance() < 0.f)
                {

                    glm::vec3 normal{pt.m_normalWorldOnB.x(), pt.m_normalWorldOnB.y(), pt.m_normalWorldOnB.z()};
                    if (objB == &mPhysicsBody.body)
                        normal = -normal; 

                    if (glm::dot({0.0f, 1.0f, 0.0f}, normal) > 0.5f) 
                    {
                        mIsOnGround = true;
                    }
                    else
                    {
                        mIsOnGround = false;
                    }
                }
            }
        }
    }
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
