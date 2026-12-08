// Ad Maiorem Dei Gloriam!

#include "object_registry.hpp"
#include "game_object.hpp"
#include "uliko_object.hpp"

UlikoObject* ObjectRegistry::getUlikoObject(const btCollisionObject *collisionObject)
{
    return (mUlikoObjectMetadata.contains(collisionObject) ? mUlikoObjectMetadata[collisionObject] : nullptr);
}

UlikoObject* ObjectRegistry::getUlikoObject(const btCollisionObject *collisionObject) const
{
    auto obj = mUlikoObjectMetadata.find(collisionObject);
    return obj != mUlikoObjectMetadata.end() ? obj->second : nullptr;
}


GameObject* ObjectRegistry::getObject(const btCollisionObject *collisionObject)
{
    auto obj = mCollisionMetadata.find(collisionObject);
    return obj != mCollisionMetadata.end() ? obj->second : getUlikoObject(collisionObject);
}

GameObject* ObjectRegistry::getObject(const btCollisionObject *collisionObject) const
{
    auto obj = mCollisionMetadata.find(collisionObject);
    return obj != mCollisionMetadata.end() ? obj->second : getUlikoObject(collisionObject);
}

void ObjectRegistry::registerObject(GameObject *object)
{
    UlikoObject* obj = dynamic_cast<UlikoObject*>(object);
    if (obj)
    {
        registerObject(obj);
        return;
    }
    
    mCollisionMetadata[object->getBody()] = object;
}

void ObjectRegistry::registerObject(UlikoObject *object)
{
    mUlikoObjectMetadata[object->getBody()] = object;
}
