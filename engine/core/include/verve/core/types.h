#pragma once
#include <cstdint>
#include <cstddef>

namespace verve {

using EntityID    = std::uint32_t;
using ComponentID = std::uint32_t;

constexpr EntityID INVALID_ENTITY = 0;

} // namespace verve
