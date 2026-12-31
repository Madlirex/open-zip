#include <iostream>
#include <vector>
#include <cstdint>
#include <iomanip>
#include <chrono>

#include "compression/lzss.hpp"
#include "io/archive_utils.hpp"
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
    const auto archived = io::archive_dir("data");
    std::cout << archived.size() << std::endl;

    const auto compressed = compression::compress_lzss(archived);
    io::save_file("archive.arch", compressed);

    const auto decompressed = compression::decompress_lzss(io::read_file("archive.arch"));
    io::extract_archive("extracted", decompressed);

    const auto text1 = io::read_file("data/test.txt");
    const auto text2 = io::read_file("extracted/data/test.txt");

    std::cout << std::boolalpha << (text1 == text2) << std::endl;
}
