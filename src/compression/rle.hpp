#pragma once

#include <cstdint>
#include <vector>

namespace compression
{
[[nodiscard]] std::vector<uint8_t> compress_bit_rle(const std::vector<uint8_t>& input);
[[nodiscard]] std::vector<uint8_t> decompress_bit_rle(const std::vector<uint8_t>& input);

[[nodiscard]] std::vector<uint8_t> compress_packbits(const std::vector<uint8_t>& input);
[[nodiscard]] std::vector<uint8_t> decompress_packbits(const std::vector<uint8_t>& input);
}
