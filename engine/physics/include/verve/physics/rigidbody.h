#pragma once
#include <verve/core/math.h>

namespace verve::physics {

struct RigidBody {
    math::Vec3 position;
    math::Vec3 velocity;
    math::Vec3 acceleration;
    float mass = 1.0f;
};

} // namespace verve::physics
