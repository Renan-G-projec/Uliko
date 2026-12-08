// Ad Maiorem Dei Gloriam!

#include "object_registry.hpp"
#include "game_object.hpp"

GameObject* ObjectRegistry::getObject(const btCollisionObject *collisionObject)
{
    return (mCollisionMetadata.contains(collisionObject) ? mCollisionMetadata[collisionObject] : nullptr);
}

GameObject* ObjectRegistry::getObject(const btCollisionObject *collisionObject) const
{
    auto obj = mCollisionMetadata.find(collisionObject);
    return obj != mCollisionMetadata.end() ? obj->second : nullptr;
}

void ObjectRegistry::registerObject(GameObject *object)
{
    mCollisionMetadata[object->getBody()] = object;
}
