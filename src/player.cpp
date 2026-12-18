// Ad Maiorem Dei Gloriam!
#include "player.hpp"


void Player::setup(btDiscreteDynamicsWorld& physicsWorld)
{
    physicsWorld.addRigidBody(&mPhysicsBody.body);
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
        mVelocity.y += physicsWorld.getGravity().y();
    }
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
