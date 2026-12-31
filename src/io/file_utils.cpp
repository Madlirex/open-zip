#include "file_utils.hpp"

#include <filesystem>
#include <span>
#include <stdexcept>
#include <fstream>
#include <string>

namespace io
{
namespace fs = std::filesystem;

void save_file(const std::filesystem::path& path, const std::span<const uint8_t>& data)
{
    if (path.has_parent_path()) { fs::create_directories(path.parent_path()); }

    std::ofstream file(path, std::ios::binary);
    if (!file) { throw std::runtime_error("Failed to open file for writing: " + path.string()); }

    file.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));

    if (!file) { throw std::runtime_error("Failed while writing to file: " + path.string()); }
}

std::vector<uint8_t> read_file(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::binary | std::ios::ate);

    if (!file) { throw std::runtime_error("Failed to open file for reading: " + path.string()); }

    const auto size = file.tellg();
    if (size < 0) { throw std::runtime_error("Failed to determine size of file: " + path.string()); }

    std::vector<uint8_t> content(size);
    file.seekg(0, std::ios::beg);

    if (!content.empty() && !file.read(reinterpret_cast<char*>(content.data()), size))
    {
        throw std::runtime_error("Failed while reading file: " + path.string());
    }

    return content;
}
}
