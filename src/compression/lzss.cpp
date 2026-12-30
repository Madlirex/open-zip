#include "lzss.hpp"

#include <cstdint>
#include <vector>

namespace
{
constexpr uint16_t OFFSET_MASK = 0xFFF0;
constexpr uint16_t LENGTH_MASK = 0x000F;
constexpr uint16_t MAX_OFFSET = 0x1000;
constexpr size_t MIN_LENGTH = 3;
constexpr size_t MAX_LENGTH = LENGTH_MASK + MIN_LENGTH;
}

namespace compression
{
std::vector<uint8_t> compress_lzss(const std::vector<uint8_t>& input)
{
    size_t pos {0};
    uint64_t orig_size {input.size()};
    uint8_t byte_flag {0};
    int bit_count {0};

    std::vector<uint8_t> token_buffer;
    std::vector<uint8_t> compressed_output;

}
}
