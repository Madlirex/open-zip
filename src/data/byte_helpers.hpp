#pragma once

#include <cstdint>
#include <array>

namespace data
{
[[nodiscard]] constexpr std::array<uint8_t, 8> to_bytes(uint64_t value);
[[nodiscard]] constexpr std::array<uint8_t, 2> to_bytes(uint16_t value);

[[nodiscard]] constexpr uint64_t btoull(const uint8_t* bytes);
[[nodiscard]] constexpr uint16_t btous(const uint8_t* bytes);
[[nodiscard]] constexpr uint16_t btous(uint8_t b0, uint8_t b1);
}
