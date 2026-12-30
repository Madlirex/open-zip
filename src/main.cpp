#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <iomanip>

#include "compression/lzss.hpp"
#include "io/file_utils.hpp"

namespace {
void print_hex(const std::vector<uint8_t>& data)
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
    const std::string text {io::read_file("data/test.txt")};
    const std::vector<uint8_t> input(text.begin(), text.end());

    const auto compressed = compression::compress_lzss(input);

    std::cout << "Original size: " << input.size() << " bytes\n";
    std::cout << "Compressed size: " << compressed.size() << " bytes\n";
    print_hex(input);
    print_hex(compressed);

    const auto decompressed = compression::decompress_lzss(compressed);

    std::cout << "Sizes match? " << std::boolalpha << (input.size() == decompressed.size()) << '\n';
    const std::string decompressed_text (decompressed.begin(), decompressed.end());

    std::cout << "Content matches? " << std::boolalpha << (text == decompressed_text) << '\n';
    std::cout << decompressed_text;
}