#pragma once

#include <filesystem>
#include <string>

namespace io
{
void save_file(const std::filesystem::path& path, std::string_view text);
[[nodiscard]] std::string read_file(const std::filesystem::path& path);
}
