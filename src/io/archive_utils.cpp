#include "archive_utils.hpp"

#include <string>
#include <vector>
#include <cstdint>
#include <filesystem>
#include <stdexcept>

#include "file_utils.hpp"
#include "data/byte_helpers.hpp"

namespace
{
constexpr uint16_t IS_FILE_MASK {0x8000};
constexpr uint16_t PATH_LEN_MASK = static_cast<uint16_t>(~IS_FILE_MASK);
}

namespace io
{
namespace fs = std::filesystem;

std::vector<uint8_t> archive_dir(const std::filesystem::path& dir)
{
    if (!fs::exists(dir))
        throw std::runtime_error("[ARCHIVE] Invalid path to archive: " + dir.string());

    std::vector<fs::directory_entry> entries;
    const fs::path clean_dir = fs::weakly_canonical(dir);

    if (fs::is_directory(clean_dir))
    {
        for (const auto& entry : fs::recursive_directory_iterator(clean_dir))
        {
            if (entry.is_regular_file() || entry.is_directory())
                entries.push_back(entry);
        }
    }
    else
    {
        entries.emplace_back(clean_dir);
    }

    size_t dict_bytes {8};
    size_t payload_bytes {0};
    for (const auto& entry : entries)
    {
        const std::string rel = fs::relative(entry.path(), clean_dir.parent_path()).generic_string();

        if (rel.size() > PATH_LEN_MASK)
            throw std::runtime_error("[ARCHIVE] File path size exceeds " + std::to_string(PATH_LEN_MASK) + " bytes");

        dict_bytes += 2 + rel.size();
        if (entry.is_regular_file())
        {
            dict_bytes += 8;
            payload_bytes += entry.file_size();
        }
    }

    std::vector<uint8_t> archive;
    archive.reserve(dict_bytes + payload_bytes);

    const auto count = data::to_bytes(entries.size());
    archive.insert(archive.end(), count.begin(), count.end());

    for (const auto& entry : entries)
    {
        const auto rel = fs::relative(entry, clean_dir.parent_path()).generic_string();
        const uint16_t path_size = static_cast<uint16_t>(rel.size()) | (entry.is_directory() ? 0 : IS_FILE_MASK);
        const auto path_bytes = data::to_bytes(path_size);

        archive.insert(archive.end(), path_bytes.begin(), path_bytes.end());
        archive.insert(archive.end(), rel.begin(), rel.end());

        if (entry.is_regular_file())
        {
            const auto size = data::to_bytes(entry.file_size());
            archive.insert(archive.end(), size.begin(), size.end());
        }
    }

    for (const auto& entry : entries)
    {
        if (entry.is_directory()) continue;
        const auto bytes = read_file(entry);
        archive.insert(archive.end(), bytes.begin(), bytes.end());
    }

    return archive;
}
}
