#include "rle.hpp"

#include <cstdint>
#include <stdexcept>
#include <vector>

#include "data/byte_helpers.hpp"


namespace compression
{
std::vector<uint8_t> compress_bit_rle(const std::vector<uint8_t>& input)
{
    const uint64_t size = input.size();

    std::vector<uint8_t> compressed;
    compressed.reserve(size + sizeof(uint64_t));

    const auto size_bytes = data::to_bytes(size);
    compressed.insert(compressed.end(), size_bytes.begin(), size_bytes.end());

    if (input.empty())
        return compressed;

    uint8_t expected_bit {0};
    uint8_t streak {0};
    size_t pos {0};

    for (size_t i{0}; i < size; ++i)
    {
        while (pos < 8)
        {
            if (expected_bit == ((input[i] >> (7 - pos)) & 1) && streak < 255)
            {
                ++streak;
                ++pos;
            }
            else
            {
                expected_bit ^= 1;
                compressed.push_back(streak);
                streak = 0;
            }
        }
        pos = 0;
    }

    compressed.push_back(streak);

    return compressed;
}

std::vector<uint8_t> decompress_bit_rle(const std::vector<uint8_t>& input)
{
    if (input.size() < 8)
        throw std::runtime_error("[RLE] Input data is too short to decompress");

    const uint64_t size = data::btoull(&input[0]);

    std::vector<uint8_t> decompressed;
    decompressed.reserve(size);

    uint8_t buffer {0};
    uint8_t pos {0};
    uint8_t curr {0};

    for (size_t idx {0}; idx < size; ++idx)
    {
        const uint8_t value = input[idx];
        for (uint8_t i {0}; i < value; ++i)
        {
            if (decompressed.size() >= size)
                throw std::runtime_error("[RLE] Decompressed data exceeds expected size");

            buffer |= static_cast<uint8_t>((curr & 1) << (7 - pos));
            ++pos;

            if (pos >= 8)
            {
                decompressed.push_back(buffer);
                buffer = 0;
                pos = 0;
            }
        }
        curr ^= 1;
    }

    if (pos != 0 || decompressed.size() != size)
        throw std::runtime_error("[RLE] Truncated or corrupted RLE stream");

    return decompressed;
}
}
