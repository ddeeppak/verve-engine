#pragma once
#include <verve/core/math.h>

namespace verve::physics {

struct AABB {
    math::Vec3 min;
    math::Vec3 max;
};

} // namespace verve::physics
