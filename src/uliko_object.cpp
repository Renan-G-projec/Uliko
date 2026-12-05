// Ad Maiorem Dei Gloriam!
#include "uliko_object.hpp"

void UlikoObject::update(float dt)
{
    TransitionRenderMaterial* material = static_cast<TransitionRenderMaterial*>(pMaterial);
    material->update(dt);
}

void UlikoObject::draw(const Scene& scene, const PerspectiveCamera& camera)
{
    GameObject::draw(scene, camera);
}
