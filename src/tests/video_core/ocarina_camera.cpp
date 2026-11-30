// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#include <limits>
#include <numbers>

#include <catch2/catch_test_macros.hpp>

#include "video_core/ocarina_camera.h"

namespace {
VideoCommon::OcarinaCameraBuffer Camera(f32 width = 2560.0f, f32 height = 1440.0f) {
    VideoCommon::OcarinaCameraBuffer values{};
    for (size_t index = 0; index < 16; ++index) {
        values[0x30 / sizeof(f32) + index] = 100.0f + static_cast<f32>(index);
        values[0x180 / sizeof(f32) + index] = 200.0f + static_cast<f32>(index);
    }
    values[0xa8 / sizeof(f32)] = -1.0f;
    values[0xac / sizeof(f32)] = 0.0f;
    values[0x120 / sizeof(f32)] = width;
    values[0x124 / sizeof(f32)] = height;
    return values;
}

VideoCommon::OcarinaCameraMatrix PerspectiveCamera(f32 yaw, f32 x) {
    constexpr f32 near_plane = 0.1f;
    constexpr f32 far_plane = 300.0f;
    constexpr f32 depth_scale = (far_plane + near_plane) / (far_plane - near_plane);
    constexpr f32 depth_bias = -2.0f * far_plane * near_plane / (far_plane - near_plane);
    const f32 angle = yaw * std::numbers::pi_v<f32> / 180.0f;
    const f32 c = std::cos(angle);
    const f32 s = std::sin(angle);
    return {
        c, 0.0f, -s, -c * x,
        0.0f, 2.0f, 0.0f, 0.0f,
        -depth_scale * s, 0.0f, -depth_scale * c, depth_scale * s * x + depth_bias,
        -s, 0.0f, -c, s * x,
    };
}

using VideoCommon::DecodeOcarinaCamera;
using VideoCommon::OcarinaCameraIssue;
} // namespace

TEST_CASE("Ocarina camera needs only the bytes through its previous matrix",
          "[video_core][ocarina]") {
    const auto values = Camera();
    REQUIRE(sizeof(values) == 0x1c0);
    const auto camera = DecodeOcarinaCamera(values, 2560, 1440, false);
    REQUIRE(camera.issue == OcarinaCameraIssue::None);
    CHECK(camera.width == 2560);
    CHECK(camera.height == 1440);
    for (size_t index = 0; index < 16; ++index) {
        CHECK(camera.current[index] == 100.0f + static_cast<f32>(index));
        CHECK(camera.previous[index] == 200.0f + static_cast<f32>(index));
    }
}

TEST_CASE("Ocarina camera refuses a buffer missing any part of its previous matrix",
          "[video_core][ocarina]") {
    const auto values = Camera();
    for (const size_t count : {size_t{0}, size_t{0x180 / sizeof(f32)}, values.size() - 1}) {
        CHECK(DecodeOcarinaCamera(std::span{values}.first(count), 2560, 1440, false).issue ==
              OcarinaCameraIssue::ShortBuffer);
    }
}

TEST_CASE("Ocarina camera keeps scene extent and perspective checks", "[video_core][ocarina]") {
    CHECK(DecodeOcarinaCamera(Camera(1280, 720), 2560, 1440, false).issue ==
          OcarinaCameraIssue::Extent);
    CHECK(DecodeOcarinaCamera(Camera(2561, 1440), 2560, 1440, true).issue ==
          OcarinaCameraIssue::Extent);
    CHECK(DecodeOcarinaCamera(Camera(2560.5f, 1440), 2561, 1440, true).issue ==
          OcarinaCameraIssue::Extent);
    CHECK(DecodeOcarinaCamera(Camera(320, 180), 320, 180, false).issue ==
          OcarinaCameraIssue::Extent);
    for (const f32 invalid : {std::numeric_limits<f32>::quiet_NaN(),
                              std::numeric_limits<f32>::infinity(), -1.0f}) {
        CHECK(DecodeOcarinaCamera(Camera(invalid, 1440), 2560, 1440, false).issue ==
              OcarinaCameraIssue::Extent);
    }
    auto orthographic = Camera();
    orthographic[0xa8 / sizeof(f32)] = 0.0f;
    orthographic[0xac / sizeof(f32)] = 1.0f;
    CHECK(DecodeOcarinaCamera(orthographic, 2560, 1440, false).issue ==
          OcarinaCameraIssue::Projection);
}

TEST_CASE("Ocarina camera accepts DLSS padding only within the existing tolerance",
          "[video_core][ocarina]") {
    CHECK(DecodeOcarinaCamera(Camera(2276, 1280), 2288, 1280, true).issue ==
          OcarinaCameraIssue::None);
    CHECK(DecodeOcarinaCamera(Camera(2276, 1280), 2288, 1280, false).issue ==
          OcarinaCameraIssue::Extent);
    CHECK(DecodeOcarinaCamera(Camera(2276, 1280), 2292, 1280, true).issue ==
          OcarinaCameraIssue::Extent);
}

TEST_CASE("Ocarina camera pan reprojects the history actually recorded",
          "[video_core][ocarina]") {
    using VideoCommon::OcarinaClipToPreviousClip;
    using VideoCommon::SelectOcarinaHistoryMotion;
    const auto recorded = PerspectiveCamera(1.0f, 512.0f);
    const auto guest_previous = PerspectiveCamera(1.1f, 512.05f);
    const auto current = PerspectiveCamera(2.0f, 512.1f);
    REQUIRE(std::abs(guest_previous[3] - recorded[3]) > 0.001f);

    const auto motion = SelectOcarinaHistoryMotion(current, guest_previous, recorded, 40, 41);
    const auto from_recorded = OcarinaClipToPreviousClip(current, recorded);
    const auto from_guest = OcarinaClipToPreviousClip(current, guest_previous);
    REQUIRE(motion);
    REQUIRE(from_recorded);
    REQUIRE(from_guest);
    CHECK_FALSE(motion->reset);
    CHECK(motion->transform == *from_recorded);
    CHECK(motion->transform != *from_guest);
}

TEST_CASE("Ocarina camera restarts history for cuts, gaps and invalid reprojections",
          "[video_core][ocarina]") {
    using VideoCommon::OcarinaClipToPreviousClip;
    using VideoCommon::OcarinaHistoryCanReproject;
    using VideoCommon::SelectOcarinaHistoryMotion;
    const auto recorded = PerspectiveCamera(0.0f, 0.0f);
    const auto current = PerspectiveCamera(2.0f, 0.0f);
    auto invalid = recorded;
    invalid[0] = std::numeric_limits<f32>::quiet_NaN();
    SECTION("First frame or a gap in successful evaluations") {
        for (const std::optional<u64> last_frame : {std::optional<u64>{}, std::optional<u64>{39}}) {
            const auto motion = SelectOcarinaHistoryMotion(current, current, recorded, last_frame, 41);
            REQUIRE(motion);
            CHECK(motion->reset);
            CHECK(OcarinaHistoryCanReproject(motion->transform));
        }
    }
    SECTION("A turn that moves the old scene out of view") {
        const auto cut = PerspectiveCamera(90.0f, 0.0f);
        const auto cut_reprojection = OcarinaClipToPreviousClip(cut, recorded);
        REQUIRE(cut_reprojection);
        CHECK_FALSE(OcarinaHistoryCanReproject(*cut_reprojection));
        const auto motion = SelectOcarinaHistoryMotion(cut, cut, recorded, 40, 41);
        REQUIRE(motion);
        CHECK(motion->reset);
        CHECK(OcarinaHistoryCanReproject(motion->transform));
    }
    SECTION("Invalid recorded or current camera") {
        const auto motion = SelectOcarinaHistoryMotion(current, current, invalid, 40, 41);
        REQUIRE(motion);
        CHECK(motion->reset);
        CHECK_FALSE(SelectOcarinaHistoryMotion(invalid, current, recorded, 40, 41));
    }
}
