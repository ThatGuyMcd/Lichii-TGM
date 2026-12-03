// SPDX-License-Identifier: GPL-3.0-or-later

#include <catch2/catch_test_macros.hpp>

#include "common/settings.h"
#include "video_core/oot_network.h"

using namespace VideoCommon::OotNetwork;

TEST_CASE("Ocarina initial unsupported depth parks between distinct eligible frames",
          "[video_core][oot_network]") {
    InitialDepthRetry retry;
    for (u64 frame = 10; frame != 14; ++frame) {
        REQUIRE_FALSE(retry.IsParked(frame));
        retry.Decline(frame);
        retry.Decline(frame);
        CHECK_FALSE(retry.IsParked(frame));
    }
    for (u64 frame = 14; frame != 43; ++frame) {
        REQUIRE(retry.IsParked(frame));
    }
    REQUIRE_FALSE(retry.IsParked(43));
    retry.Decline(43);
    CHECK_FALSE(retry.IsParked(43));
    CHECK(retry.IsParked(44));
    CHECK(retry.IsParked(72));
    CHECK_FALSE(retry.IsParked(73));
}

TEST_CASE("Ocarina initial unsupported depth needs a new streak after recovery or another decline",
          "[video_core][oot_network]") {
    InitialDepthRetry retry;
    for (const u64 frame : {0, 1, 3, 4, 5}) {
        REQUIRE_FALSE(retry.IsParked(frame));
        retry.Decline(frame);
    }
    REQUIRE_FALSE(retry.IsParked(6));
    retry.Decline(6);
    REQUIRE(retry.IsParked(7));
    retry.Reset();
    CHECK_FALSE(retry.IsParked(7));
    retry.Decline(7);
    CHECK_FALSE(retry.IsParked(8));
}

TEST_CASE("Ocarina of Time tonemap shaders are recognized", "[video_core][oot_network]") {
    STATIC_REQUIRE(IsTonemapShader(0xbded5ce917183214ULL));
    STATIC_REQUIRE(IsTonemapShader(0x6cb06edf14be1d79ULL));
    STATIC_REQUIRE(IsTonemapShader(0x3ac011bd2d772994ULL));
    STATIC_REQUIRE_FALSE(IsTonemapShader(0));
    STATIC_REQUIRE_FALSE(IsTonemapShader(PrepassProgramKey));
}

TEST_CASE("Ocarina of Time network bypass follows the setting and the game",
          "[video_core][oot_network]") {
    auto& setting = Settings::values.oot_anti_aliasing;
    const auto previous = setting.GetValue();

    setting.SetValue(Settings::OotAntiAliasing::Game);
    CHECK_FALSE(BypassEnabled(ProgramId));

    setting.SetValue(Settings::OotAntiAliasing::NoSharpening);
    CHECK(BypassEnabled(ProgramId));
    CHECK_FALSE(BypassEnabled(0x0400C3F00006E000ULL));

    setting.SetValue(previous);
}
