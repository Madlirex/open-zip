#pragma once

#include <cstdint>
#include <array>

namespace data
{
[[nodiscard]] constexpr std::array<uint8_t, 8> to_bytes(const uint64_t value)
{
    return {
        static_cast<uint8_t>((value >> 56) & 0xFF),
        static_cast<uint8_t>((value >> 48) & 0xFF),
        static_cast<uint8_t>((value >> 40) & 0xFF),
        static_cast<uint8_t>((value >> 32) & 0xFF),
        static_cast<uint8_t>((value >> 24) & 0xFF),
        static_cast<uint8_t>((value >> 16) & 0xFF),
        static_cast<uint8_t>((value >> 8) & 0xFF),
        static_cast<uint8_t>(value & 0xFF)
    };
}

[[nodiscard]] constexpr std::array<uint8_t, 2> to_bytes(const uint16_t value)
{
    return {
        static_cast<uint8_t>((value >> 8) & 0xFF),
        static_cast<uint8_t>(value & 0xFF)
    };
}

[[nodiscard]] constexpr uint64_t btoull(const uint8_t* bytes)
{
    return (static_cast<uint64_t>(bytes[0]) << 56) |
        (static_cast<uint64_t>(bytes[1]) << 48) |
        (static_cast<uint64_t>(bytes[2]) << 40) |
        (static_cast<uint64_t>(bytes[3]) << 32) |
        (static_cast<uint64_t>(bytes[4]) << 24) |
        (static_cast<uint64_t>(bytes[5]) << 16) |
        (static_cast<uint64_t>(bytes[6]) << 8) |
        static_cast<uint64_t>(bytes[7]);
}

[[nodiscard]] constexpr uint16_t btous(const uint8_t* bytes)
{
    return (static_cast<uint16_t>(bytes[0]) << 8) | static_cast<uint16_t>(bytes[1]);
}

[[nodiscard]] constexpr uint16_t btous(const uint8_t b0, const uint8_t b1)
{
    return (static_cast<uint16_t>(b0) << 8) | static_cast<uint16_t>(b1);
}
}
