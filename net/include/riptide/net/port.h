#pragma once

#include <cstdint>

namespace riptide::net {

using ServerPort = std::uint16_t;

inline constexpr ServerPort DEFAULT_PORT = 25565;

} // namespace riptide::net