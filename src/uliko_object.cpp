// Ad Maiorem Dei Gloriam!
#include "uliko_object.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <LinearMath/btVector3.h>

#include "graphics/material.hpp"

#include "uliko_material.hpp"

void UlikoObject::update(float dt)
{
    mMaterial.update(dt);

    btVector3 pos = mBody.getWorldTransform().getOrigin();
    mPosition = glm::vec3{pos.x(), pos.y(), pos.z()};
}

void UlikoObject::draw(const Scene& scene, const PerspectiveCamera& camera, Shader* optionalShader)
{
    GameObject::draw(scene, camera, optionalShader);
}

void UlikoObject::postDraw(const Scene &scene, const PerspectiveCamera &camera)
{
    if (pBorderShader && mShallDrawBorder && !mMaterial.isTransitioning())
    {
        glDepthMask(GL_FALSE);
        glCullFace(GL_FRONT);

        pBorderShader->use();
        pBorderShader->setMat4("uModel", getModelMatrix());
        pBorderShader->setMat4("uCamera", camera.getMatrix());
        pBorderShader->setVec3("uBorderColor", {1.0f, 1.0f, 1.0f});

        for (int meshIndex = 0; meshIndex < pModel->parts.size(); meshIndex++)
        {
            const ModelPart& part = pModel->parts[meshIndex];
            if (part.meshIndex == -1) continue;

            pModel->meshes[part.meshIndex].draw();
        }

        glDepthMask(GL_TRUE);
        glCullFace(GL_BACK);

        glEnable(GL_DEPTH_TEST);
    }

    mShallDrawBorder = false;
}

void UlikoObject::onLookRaycast()
{
    mShallDrawBorder = true;
}

void UlikoObject::setMaterial(const UlikoMaterial material, UlikoMaterialRegistry& registry)
{
    mUlikoMaterial = material;
    mMaterial.transitionTo(&registry.getData(material).renderMaterial, 0.5);

    mBody.setMassProps(mBaseMass, {0.0f, 0.0f, 0.0f});
}
