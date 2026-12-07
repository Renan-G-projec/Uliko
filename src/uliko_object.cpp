// Ad Maiorem Dei Gloriam!
#include "uliko_object.hpp"
#include "LinearMath/btVector3.h"

void UlikoObject::update(float dt)
{
    mMaterial.update(dt);

    if (!mMaterial.isTransitioning())
    {
        btVector3 pos = mBody.getWorldTransform().getOrigin();
        mPosition = glm::vec3{pos.x(), pos.y(), pos.z()};
    }
}

void UlikoObject::draw(const Scene& scene, const PerspectiveCamera& camera)
{
    GameObject::draw(scene, camera);
    mShallDrawBorder = false;
}

void UlikoObject::onLookRaycast()
{
    mShallDrawBorder = true;
}

