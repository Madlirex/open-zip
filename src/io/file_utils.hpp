#pragma once

#include <filesystem>
#include <vector>
#include <span>

namespace io
{
void save_file(const std::filesystem::path& path, const std::span<const uint8_t>& data);
[[nodiscard]] std::vector<uint8_t> read_file(const std::filesystem::path& path);
}
