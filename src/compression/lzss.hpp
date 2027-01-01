#pragma once

#include <cstdint>
#include <vector>

namespace compression
{
[[nodiscard]] std::vector<uint8_t> compress_lzss(const std::vector<uint8_t>& input);
[[nodiscard]] std::vector<uint8_t> decompress_lzss(const std::vector<uint8_t>& input);
}
