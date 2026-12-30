#include "lzss.hpp"

#include <cstdint>
#include <vector>
#include <array>
#include <stdexcept>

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

constexpr uint64_t btoull(const uint8_t* bytes)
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

constexpr uint16_t btous(const uint8_t b0, const uint8_t b1)
{
    return (static_cast<uint16_t>(b0) << 8) | static_cast<uint16_t>(b1);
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

    const auto header {to_bytes(orig_size)};
    std::vector compressed_output(header.begin(), header.end());

    while (pos < orig_size)
    {
        size_t best_offset {0};
        size_t best_length {0};

        const size_t window_start {pos > MAX_OFFSET ? pos - MAX_OFFSET : 0};
        for (size_t i {window_start}; i < pos; ++i)
        {
            size_t current_length {0};
            while (pos + current_length < orig_size && current_length < MAX_LENGTH && input[i + current_length] == input
                [pos + current_length]) { ++current_length; }

            if (current_length > best_length)
            {
                best_length = current_length;
                best_offset = pos - i;
            }
        }

        if (best_length >= MIN_LENGTH)
        {
            byte_flag |= static_cast<uint8_t>(1 << (7 - bit_count));
            for (const uint16_t packed {
                     static_cast<uint16_t>(((best_offset - 1) << 4) | (best_length - MIN_LENGTH & LENGTH_MASK))
                 }; const auto byte : to_bytes(packed)) { token_buffer.push_back(byte); }
            pos += best_length;
        }
        else
        {
            token_buffer.push_back(input[pos]);
            ++pos;
        }
        ++bit_count;

        if (bit_count == 8)
        {
            compressed_output.push_back(byte_flag);
            compressed_output.insert(compressed_output.end(), token_buffer.begin(), token_buffer.end());
            token_buffer.clear();
            byte_flag = 0;
            bit_count = 0;
        }
    }

    if (bit_count > 0)
    {
        compressed_output.push_back(byte_flag);
        compressed_output.insert(compressed_output.end(), token_buffer.begin(), token_buffer.end());
    }

    return compressed_output;
}

std::vector<uint8_t> decompress_lzss(const std::vector<uint8_t>& input)
{
    if (input.size() < 8) { throw std::runtime_error("[LZSS] Input data is too short to decompress"); }

    size_t pos {8};
    const uint64_t orig_size {btoull(input.data())};

    uint8_t byte_flag {0};
    int bit_index {8};

    std::vector<uint8_t> decompressed_output;
    decompressed_output.reserve(orig_size);

    while (decompressed_output.size() < orig_size && pos < input.size())
    {
        if (bit_index > 7)
        {
            byte_flag = input[pos++];
            bit_index = 0;
            if (pos >= input.size()) { throw std::runtime_error("[LZSS] Unexpected end of stream"); }
        }

        if ((byte_flag >> (7 - bit_index)) & 1)
        {
            if (pos + 1 >= input.size()) { throw std::runtime_error("[LZSS] Truncated match token"); }

            const uint16_t packed {btous(input[pos], input[pos + 1])};
            const size_t offset {static_cast<size_t>((packed & OFFSET_MASK) >> 4) + 1};
            const size_t length {static_cast<size_t>(packed & LENGTH_MASK) + MIN_LENGTH};

            if (offset > decompressed_output.size()) { throw std::runtime_error("[LZSS] Invalid match offset"); }

            size_t copy_start {decompressed_output.size() - offset};
            for (size_t i {0}; i < length; ++i)
            {
                decompressed_output.push_back(decompressed_output[copy_start + i]);
            }

            pos += 2;
        }
        else
        {
            decompressed_output.push_back(input[pos]);
            ++pos;
        }
        ++bit_index;
    }

    if (decompressed_output.size() != orig_size)
    {
        throw std::runtime_error("[LZSS] Decompressed size does not match header");
    }

    return decompressed_output;
}
}
