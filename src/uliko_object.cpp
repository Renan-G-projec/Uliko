// Ad Maiorem Dei Gloriam!
#include "uliko_object.hpp"
#include "LinearMath/btVector3.h"

void UlikoObject::update(float dt)
{
    TransitionRenderMaterial* material = static_cast<TransitionRenderMaterial*>(pMaterial);
    material->update(dt);

    if (!material->isTransitioning())
    {
        btVector3 pos = mBody.getCenterOfMassPosition();
        mPosition = glm::vec3{pos.x(), pos.y(), pos.z()};
    }
}

void UlikoObject::draw(const Scene& scene, const PerspectiveCamera& camera)
{
    GameObject::draw(scene, camera);
}
