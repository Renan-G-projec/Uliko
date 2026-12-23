// Ad Maiorem Dei Gloriam!
#pragma once

#include <glad/gl.h>
#include <glm/vec3.hpp>

#include <BulletDynamics/Character/btKinematicCharacterController.h>
#include <BulletCollision/CollisionShapes/btBoxShape.h>
#include <BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h>
#include <BulletCollision/CollisionDispatch/btGhostObject.h>

#include "graphics/camera.hpp"
#include "input_manager.hpp"

class Player
{
public:
    Player() = default;
    Player(const Player& other) = delete;

    void setup(btDiscreteDynamicsWorld& physicsWorld);

    void update(float dt, InputManager& inputManager, btDiscreteDynamicsWorld& physicsWorld);
    // The player doesnt need to be drawn yet
    
    PerspectiveCamera& getCamera() { return mCamera; }
    void setPosition(glm::vec3 position);

private:
    PerspectiveCamera mCamera{};
    glm::vec3 mPosition {0.0f, 0.0f, 0.0f};
    glm::vec3 mVelocity {0.0f, 0.0f, 0.0f};
    float mMaterialGrabRange = 10.0f;
    float mJumpForce = 20.0f;
    float mSpeed = 0.5f;
    float mSensitivity = 0.5f;
    bool mIsOnGround = false;


    struct Body
    {
        btBoxShape collisionShape{{1.0f, 2.0f, 1.0f}};
        btGhostPairCallback ghostCallback{};
        btPairCachingGhostObject ghostObject{};
        btKinematicCharacterController body{&ghostObject, &collisionShape, 2.0f, {0.0f, 1.0f, 0.0f}};
    };
    Body mPhysicsBody{};

    void calculateOnGround(btDiscreteDynamicsWorld& physicsWorld);
    void syncWithPhysics();
    void updateCamera(InputManager& inputManager);

};
