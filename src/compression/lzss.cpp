#include "lzss.hpp"

#include <cstdint>
#include <vector>
#include <array>

namespace
{
constexpr uint16_t OFFSET_MASK = 0xFFF0;
constexpr uint16_t LENGTH_MASK = 0x000F;
constexpr uint16_t MAX_OFFSET = 0x1000;
constexpr size_t MIN_LENGTH = 3;
constexpr size_t MAX_LENGTH = LENGTH_MASK + MIN_LENGTH;

constexpr std::array<uint8_t, 8> to_bytes(const uint64_t value)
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

constexpr std::array<uint8_t, 2> to_bytes(const uint16_t value)
{
    return {
        static_cast<uint8_t>((value >> 8) & 0xFF),
        static_cast<uint8_t>(value & 0xFF)
    };
}
}

namespace compression
{
std::vector<uint8_t> compress_lzss(const std::vector<uint8_t>& input)
{
    size_t pos {0};
    const uint64_t orig_size {input.size()};
    uint8_t byte_flag {0};
    int bit_count {0};

    std::vector<uint8_t> token_buffer;
    std::vector<uint8_t> compressed_output;

    while (pos < orig_size) {}

    return compressed_output;
}
}
