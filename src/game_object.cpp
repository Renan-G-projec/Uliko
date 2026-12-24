// Ad Maiorem Dei Gloriam!
#include "game_object.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

glm::mat4 GameObject::getModelMatrix() const
{
    glm::mat4 model{1.0f};

    model = glm::translate(model, mPosition);
    model = glm::rotate(model, glm::radians(mRotation.x), glm::vec3{1.0f, 0.0f, 0.0f});
    model = glm::rotate(model, glm::radians(mRotation.y), glm::vec3{0.0f, 1.0f, 0.0f});
    model = glm::rotate(model, glm::radians(mRotation.z), glm::vec3{0.0f, 0.0f, 1.0f});
    model = glm::scale(model, mScale);

    return model;
}

void GameObject::setup(btDiscreteDynamicsWorld& world)
{
    btTransform worldTransform{};
    worldTransform.setIdentity();
    worldTransform.setOrigin({mPosition.x, mPosition.y, mPosition.z});
    mMotionState.setWorldTransform(worldTransform);
    world.addRigidBody(&mBody);
}

void GameObject::draw(const Scene& scene, const PerspectiveCamera& camera, Shader* optionalShader)
{
    if (!pModel) return; 
    for (int meshIndex = 0; meshIndex < pModel->parts.size(); meshIndex++)
    {
        const ModelPart& part = pModel->parts[meshIndex];
        if (part.meshIndex == -1) continue;

        if (optionalShader)
        {
            optionalShader->use();
            optionalShader->setMat4("uModel", getModelMatrix());
            optionalShader->setMat4("uCamera", camera.getMatrix());
            optionalShader->setVec3("uViewerPos", camera.position);
            pModel->meshes[part.meshIndex].draw();
            continue;
        }
        else if (pMaterial)
        {
            pMaterial->use(scene);

            pMaterial->getShader()->setMat4("uModel", getModelMatrix());
            pMaterial->getShader()->setMat4("uCamera", camera.getMatrix());
            pMaterial->getShader()->setVec3("uViewerPos", camera.position);
            pModel->meshes[part.meshIndex].draw();
            continue;
        }

        pModel->materials[part.materialIndex].use(scene);
        
        pModel->materials[part.materialIndex].getShader()->setMat4("uModel", getModelMatrix());
        pModel->materials[part.materialIndex].getShader()->setMat4("uCamera", camera.getMatrix());
        pModel->materials[part.materialIndex].getShader()->setVec3("uViewerPos", camera.position);

        pModel->meshes[part.meshIndex].draw();

    }
};

void GameObject::update(float dt) {}

glm::vec3 GameObject::getPosition() const
{
    btTransform worldTransform;
    mMotionState.getWorldTransform(worldTransform);

    btVector3& position = worldTransform.getOrigin();
    return glm::vec3{position.x(), position.y(), position.z()};
}

void GameObject::setPosition(glm::vec3 position)
{
    mPosition = position;

    btTransform transform;
    transform.setOrigin({mPosition.x, mPosition.y, mPosition.z});

    mBody.setWorldTransform(transform);
}

