// Ad Maiorem Dei Gloriam!
#pragma once

#include <BulletDynamics/Dynamics/btRigidBody.h>

struct PhysicsMaterial
{
    float density = 1.0f; // kg -> meters
    float elasticity = 0.1f; // If were foing 10m/s them we should return 1m/s
};
