// Ad Maiorem Dei Gloriam!
#pragma once

#include <glm/vec3.hpp>
#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>
#include "game_object.hpp"
#include "object_registry.hpp"
#include "uliko_object.hpp"

class Raycast
{
public:
    Raycast(const glm::vec3& position, const glm::vec3& direction, float maxDistance, const ObjectRegistry& registry, const btDiscreteDynamicsWorld& world) 
        : mRegistry{registry}
    {
        glm::vec3 target = position + (direction * maxDistance);
    
        btCollisionWorld::ClosestRayResultCallback ray{{position.x, position.y, position.z}, {target.x, target.y, target.z}};
        world.rayTest({position.x, position.y, position.z}, {target.x, target.y, target.z}, ray);

        if (ray.hasHit())
        {
            mCollided = true;
            mCollider = const_cast<btCollisionObject*>(ray.m_collisionObject);
            mPosition = {ray.m_hitPointWorld.x(), ray.m_hitPointWorld.y(), ray.m_hitPointWorld.z()};
            mNormal = {ray.m_hitNormalWorld.x(), ray.m_hitNormalWorld.y(), ray.m_hitNormalWorld.z()};

            GameObject* object = mRegistry.getObject(mCollider);
            if (object)
            {
                object->onLookRaycast();
            }

        }
    }
    
    bool collided() const { return mCollided; };
    btCollisionObject* getCollider() const { return mCollider; }
    GameObject* getObject() const { return mRegistry.getObject(getCollider()); }
    UlikoObject* getUlikoObject() const { return mRegistry.getUlikoObject(getCollider()); }

    glm::vec3 getNormal() const { return mNormal; }

private:
    const ObjectRegistry& mRegistry;

    bool mCollided{false};
    btCollisionObject* mCollider{nullptr};
    glm::vec3 mPosition{0.0f, 0.0f, 0.0f};
    glm::vec3 mNormal{0.0f, 1.0f, 0.0f};
};
