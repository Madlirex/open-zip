#include "archive_utils.hpp"

#include <string>
#include <vector>
#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <span>

#include "file_utils.hpp"
#include "data/byte_helpers.hpp"

namespace
{
constexpr uint16_t IS_FILE_MASK {0x8000};
constexpr uint16_t PATH_LEN_MASK = static_cast<uint16_t>(~IS_FILE_MASK);

struct ArchiveEntry
{
    std::filesystem::path rel_path;
    uint64_t file_size;
    bool is_file;
};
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
    else { entries.emplace_back(clean_dir); }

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

void extract_archive(const std::filesystem::path& root, const std::vector<uint8_t>& data)
{
    if (!fs::exists(root)) { fs::create_directories(root); }
    else if (!fs::is_directory(root))
    {
        throw std::runtime_error("[ARCHIVE] Can't extract to a file, only to a directory");
    }

    if (data.size() < 8)
        throw std::runtime_error("[ARCHIVE] Invalid data to extract");

    const size_t count = data::btoull(&data[0]);
    size_t pos {8};

    std::vector<ArchiveEntry> entries;
    entries.reserve(count);

    for (size_t i {0}; i < count; ++i)
    {
        if (pos + 2 > data.size())
            throw std::runtime_error("[ARCHIVE] Truncated entry header");

        const size_t path_info = data::btous(&data[pos]);
        const size_t path_len = path_info & PATH_LEN_MASK;
        const bool is_file = (path_info & IS_FILE_MASK) != 0;
        pos += 2;

        if (pos + path_len > data.size())
            throw std::runtime_error("[ARCHIVE] Truncated entry path");

        const std::string rel_str(reinterpret_cast<const char*>(&data[pos]), path_len);
        pos += path_len;

        uint64_t file_size {0};
        if (is_file)
        {
            if (pos + 8 > data.size())
                throw std::runtime_error("[ARCHIVE] Truncated file size");

            file_size = data::btoull(&data[pos]);
            pos += 8;
        }

        entries.push_back({.rel_path = fs::path(rel_str), .file_size = file_size, .is_file = is_file});
    }

    for (const auto& entry : entries)
    {
        const fs::path full_path = root / entry.rel_path;

        if (!entry.is_file) { fs::create_directories(full_path); }
        else
        {
            if (pos + entry.file_size > data.size())
                throw std::runtime_error("[ARCHIVE] Truncated file payload: " + entry.rel_path.string());

            save_file(full_path, std::span(data).subspan(pos, entry.file_size));
            pos += entry.file_size;
        }
    }
}
}
