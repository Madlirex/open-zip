#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace io
{
void save_file(const std::filesystem::path& path, const std::vector<uint8_t>& data);
[[nodiscard]] std::vector<uint8_t> read_file(const std::filesystem::path& path);
}
