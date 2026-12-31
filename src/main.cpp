#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <iomanip>
#include <chrono>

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
    auto start = std::chrono::steady_clock::now();
    const auto archived = io::archive_dir("data");
    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = end - start;

    std::cout << "Archiving took " << elapsed.count() << " seconds\n";
    io::save_file("archive.arch", archived);
    print_hex(archived);
}
