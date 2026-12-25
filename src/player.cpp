// Ad Maiorem Dei Gloriam!
#include "player.hpp"

#include <BulletCollision/CollisionDispatch/btCollisionObject.h>
#include <BulletDynamics/Dynamics/btRigidBody.h>
#include <LinearMath/btTransform.h>
#include <LinearMath/btVector3.h>

#include "input_manager.hpp"
#include "raycast.hpp"

void Player::setup(btDiscreteDynamicsWorld& physicsWorld)
{
    mPhysicsBody.ghostObject.setCollisionShape(&mPhysicsBody.collisionShape);
    mPhysicsBody.ghostObject.setCollisionFlags(btCollisionObject::CF_CHARACTER_OBJECT);

    mPhysicsBody.body.setJumpSpeed(mJumpForce);
    mPhysicsBody.ghostObject.setActivationState(DISABLE_DEACTIVATION);
    setPosition(mPosition);

    physicsWorld.getCollisionWorld()->getPairCache()->setInternalGhostPairCallback(&mPhysicsBody.ghostCallback);
    physicsWorld.addCollisionObject(&mPhysicsBody.ghostObject, btBroadphaseProxy::CharacterFilter, btBroadphaseProxy::StaticFilter | btBroadphaseProxy::DefaultFilter);
    physicsWorld.addAction(&mPhysicsBody.body);
}

void Player::update(float dt, InputManager& inputManager, btDiscreteDynamicsWorld& physicsWorld)
{

    syncWithPhysics();
    updateCamera(inputManager);

    mVelocity = {0.0f, mVelocity.y, 0.0f};

    if (mPhysicsBody.body.onGround())
    {
        if (inputManager.isKeyPressed(GLFW_KEY_SPACE))
        {
            mPhysicsBody.body.jump();
        }
        else if (mVelocity.y < 0.0f)
        {
            mVelocity.y = 0.0f;
        }
    }
    else
    {
        mVelocity.y += physicsWorld.getGravity().y() * dt;
    }


    glm::vec3 orientation = mCamera.getOrientation();
    orientation.y = 0.0f;
    orientation = glm::normalize(orientation);

    glm::vec3 right = mCamera.getRight();
    right.y = 0.0f;
    right = glm::normalize(right);

    if (inputManager.isKeyDown(GLFW_KEY_W)) mVelocity += orientation * mSpeed;
    if (inputManager.isKeyDown(GLFW_KEY_S)) mVelocity -= orientation * mSpeed;
    if (inputManager.isKeyDown(GLFW_KEY_D)) mVelocity += right * mSpeed;
    if (inputManager.isKeyDown(GLFW_KEY_A)) mVelocity -= right * mSpeed;

    float yvel = mPhysicsBody.body.getLinearVelocity().y();
    mPhysicsBody.body.setLinearVelocity({mVelocity.x, yvel, mVelocity.z});


    Raycast ray{mCamera.position, mCamera.getOrientation(), mMaterialGrabRange, physicsWorld};

}

void Player::updateCamera(InputManager& inputManager)
{
    glm::vec2 mouseDelta = inputManager.getMouseDelta();

    mCamera.yaw += mouseDelta.x * mSensitivity;
    mCamera.pitch -= mouseDelta.y * mSensitivity;

    if (mCamera.pitch > 89.0f) mCamera.pitch = 89.0f;
    else if (mCamera.pitch < -89.0f) mCamera.pitch = -89.0f;

}

void Player::syncWithPhysics()
{
    btVector3 physicsPosition = mPhysicsBody.ghostObject.getWorldTransform().getOrigin();
    setPosition({physicsPosition.x(), physicsPosition.y(), physicsPosition.z()});
}

void Player::setPosition(glm::vec3 position)
{
    mPosition = position;
    mCamera.position = position;
    mCamera.position.y += mPhysicsBody.body.getUp().y() * 2.0f;

    btTransform physicsTransform = mPhysicsBody.ghostObject.getWorldTransform();
    physicsTransform.setOrigin({position.x, position.y, position.z});
    mPhysicsBody.ghostObject.setWorldTransform(physicsTransform);
}
