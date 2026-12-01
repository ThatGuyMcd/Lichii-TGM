// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#include <algorithm>
#include <memory>
#include <string_view>
#include <vector>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include "core/file_sys/vfs/vfs_vector.h"
#include "qt_common/game_list/control_metadata.h"

TEST_CASE("Game library rows keep each available part of installed control metadata",
          "[game_list_control_metadata]") {
    const bool have_metadata = GENERATE(false, true);
    const bool have_icon = GENERATE(false, true);
    CAPTURE(have_metadata, have_icon);

    constexpr std::string_view application_name = "Synthetic Library Game";
    std::vector<u8> metadata_bytes(sizeof(FileSys::RawNACP));
    std::ranges::copy(application_name, metadata_bytes.begin());
    const auto metadata = have_metadata ? std::make_unique<FileSys::NACP>(
                                             std::make_shared<FileSys::VectorVfsFile>(
                                                 std::move(metadata_bytes)))
                                        : nullptr;

    const std::vector<u8> icon_bytes{0x01, 0x04, 0x09};
    const auto icon = have_icon ? std::make_shared<FileSys::VectorVfsFile>(icon_bytes) : nullptr;

    const auto [found_icon, found_name] = QtCommon::ReadGameListControlMetadata(metadata.get(), icon);
    CHECK(found_icon == (have_icon ? icon_bytes : std::vector<u8>{}));
    CHECK(found_name == (have_metadata ? application_name : std::string_view{}));
}
