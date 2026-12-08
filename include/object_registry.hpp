// Ad Maiorem Dei Gloriam!
#pragma once

#include "game_object.hpp"
#include "uliko_object.hpp"
#include <unordered_map>
#include  <BulletCollision/CollisionDispatch/btCollisionObject.h>

// This class is kinda of a registry, provides metadata,
// every object shall be created here to help things like 
// taking a physics engine result and return the object 
// related to it 
class ObjectRegistry
{
public:
    ObjectRegistry() = default;
    ObjectRegistry(const ObjectRegistry& other) = delete;

    UlikoObject* getUlikoObject(const btCollisionObject* collisionObject);
    UlikoObject* getUlikoObject(const btCollisionObject* collisionObject) const;

    GameObject* getObject(const btCollisionObject* collisionObject);
    GameObject* getObject(const btCollisionObject* collisionObject) const;
    
    void registerObject(GameObject* object);
    void registerObject(UlikoObject* uliko_object);

private:
    std::unordered_map<const btCollisionObject*, GameObject*> mCollisionMetadata;
    std::unordered_map<const btCollisionObject*, UlikoObject*> mUlikoObjectMetadata;
};

