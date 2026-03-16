#pragma once

namespace verve::ecs {

class SystemBase {
public:
    virtual ~SystemBase() = default;
    virtual void update(float dt) = 0;
};

} // namespace verve::ecs
