#pragma once

#include <vector>
#include <cstdint>
#include <filesystem>

namespace io
{
[[nodiscard]] std::vector<uint8_t> archive_dir(const std::filesystem::path& dir);
void extract_archive(const std::filesystem::path& root, const std::vector<uint8_t>& data);
}
