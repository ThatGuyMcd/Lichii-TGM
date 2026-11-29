// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#include <filesystem>
#include "data_manager.h"
#include "common/assert.h"
#include "common/fs/path_util.h"
#include <fmt/format.h>

namespace FrontendCommon::DataManager {

namespace fs = std::filesystem;

const fs::path GetDataDir(DataDir dir, const std::string &user_id)
{
    const fs::path nand_dir = Common::FS::GetEdenPath(Common::FS::EdenPath::NANDDir);
    const fs::path save_dir = Common::FS::GetEdenPath(Common::FS::EdenPath::SaveDir);

    switch (dir) {
    case DataDir::Saves:
        return save_dir / "user" / "save" / "0000000000000000" / user_id;
    case DataDir::UserNand:
        return nand_dir / "user" / "Contents" / "registered";
    case DataDir::SysNand:
        // NB: do NOT delete save
        // that contains profile data and other stuff
        return nand_dir / "system" / "Contents" / "registered";
    case DataDir::Mods:
        return Common::FS::GetEdenPath(Common::FS::EdenPath::LoadDir);
    case DataDir::Shaders:
        return Common::FS::GetEdenPath(Common::FS::EdenPath::ShaderDir);
    default:
        UNIMPLEMENTED();
    }

    return "";
}

const std::string GetDataDirString(DataDir dir, const std::string &user_id)
{
    const auto path = GetDataDir(dir, user_id);
    std::filesystem::create_directories(path);
    return Common::FS::PathToUTF8String(path);
}

u64 ClearDir(DataDir dir, const std::string &user_id)
{
    fs::path data_dir = GetDataDir(dir, user_id);
    std::error_code ec;
    u64 result = fs::remove_all(data_dir, ec);
    // mkpath at the end just so it actually exists
    fs::create_directories(data_dir, ec);
    return result;
}

std::string ReadableBytesSize(u64 size) noexcept {
    std::array<std::string_view, 6> const units{"B", "KB", "MB", "GB", "TB", "PB"};
    u64 const base = 1000;
    if (size == 0)
        return "0 B";
    auto const digit_groups = std::min<u64>(u64(std::log10(size) / std::log10(base)), u64(units.size()));
    return fmt::format("{:.1f} {}", size / std::pow(base, digit_groups), units[digit_groups]);
}

u64 DataDirSize(DataDir dir)
{
    const fs::path data_dir = GetDataDir(dir);
    u64 size = 0;

    std::error_code traversal_error;
    for (fs::recursive_directory_iterator it{data_dir, fs::directory_options::skip_permission_denied,
                                             traversal_error},
         end;
         !traversal_error && it != end; it.increment(traversal_error)) {
        std::error_code entry_error;
        if (!it->is_regular_file(entry_error)) {
            continue;
        }
        const auto bytes = it->file_size(entry_error);
        if (!entry_error) {
            size += bytes;
        }
    }

    return size;
}

} // namespace FrontendCommon::DataManager
