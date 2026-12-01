// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <string>
#include <utility>
#include <vector>

#include "core/file_sys/control_metadata.h"
#include "core/file_sys/vfs/vfs.h"

namespace QtCommon {

inline std::pair<std::vector<u8>, std::string> ReadGameListControlMetadata(
    const FileSys::NACP* metadata, const FileSys::VirtualFile& icon) {
    return {icon ? icon->ReadAllBytes() : std::vector<u8>{},
            metadata ? metadata->GetApplicationName() : std::string{}};
}

} // namespace QtCommon
