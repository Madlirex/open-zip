#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <iomanip>
#include <chrono>

#include "compression/lzss.hpp"
#include "io/file_utils.hpp"

namespace
{
[[maybe_unused]] void print_hex(const std::vector<uint8_t>& data)
{
    for (const uint8_t b : data)
    {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(b) << ' ';
    }
    std::cout << std::dec << '\n';
}
}

int main()
{
    const std::vector input {io::read_file("data/test.txt")};
    const std::string text(input.begin(), input.end());

    auto start = std::chrono::steady_clock::now();
    const auto compressed = compression::compress_lzss(input);
    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = end - start;

    std::cout << "Compressing took " << elapsed.count() << " seconds\n";

    std::cout << "Original size: " << input.size() << " bytes\n";
    std::cout << "Compressed size: " << compressed.size() << " bytes\n";

    start = std::chrono::steady_clock::now();
    const auto decompressed = compression::decompress_lzss(compressed);
    end = std::chrono::steady_clock::now();
    elapsed = end - start;

    std::cout << "Decompression took " << elapsed.count() << " seconds\n";

    std::cout << "Sizes match? " << std::boolalpha << (input.size() == decompressed.size()) << '\n';
    const std::string decompressed_text(decompressed.begin(), decompressed.end());

    std::cout << "Content matches? " << std::boolalpha << (text == decompressed_text) << '\n';
    std::cout << decompressed_text;
}
