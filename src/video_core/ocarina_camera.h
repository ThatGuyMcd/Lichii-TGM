// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <span>

#include "common/common_types.h"

namespace VideoCommon {

// The last field used is the previous view-projection matrix at 0x180, ending at 0x1c0.
inline constexpr size_t OcarinaCameraBytes = 0x1c0;
using OcarinaCameraBuffer = std::array<f32, OcarinaCameraBytes / sizeof(f32)>;
using OcarinaCameraMatrix = std::array<f32, 16>;

enum class OcarinaCameraIssue { None, ShortBuffer, Extent, Projection };

struct OcarinaCamera {
    OcarinaCameraIssue issue{OcarinaCameraIssue::ShortBuffer};
    u32 width{}, height{};
    OcarinaCameraMatrix current{}, previous{};
};

inline OcarinaCamera DecodeOcarinaCamera(std::span<const f32> values, u32 target_width,
                                        u32 target_height, bool allow_padding) {
    OcarinaCamera camera;
    if (values.size_bytes() < OcarinaCameraBytes) {
        return camera;
    }
    const f32 width = values[0x120 / sizeof(f32)];
    const f32 height = values[0x124 / sizeof(f32)];
    camera.issue = OcarinaCameraIssue::Extent;
    if (!std::isfinite(width) || !std::isfinite(height) || width < 640.0f || height < 360.0f ||
        static_cast<f64>(width) > target_width || static_cast<f64>(height) > target_height) {
        return camera;
    }
    camera.width = static_cast<u32>(width);
    camera.height = static_cast<u32>(height);
    // DLSS Balanced draws 2276x1280 into 2288x1280 (QuincyForbes' f7d0938b5b).
    // Only DLSS accepts that padding, with the existing limit of 15 pixels per dimension.
    if (static_cast<f32>(camera.width) != width || static_cast<f32>(camera.height) != height ||
        target_width - camera.width >= 16 || target_height - camera.height >= 16 ||
        (!allow_padding && (camera.width != target_width || camera.height != target_height))) {
        return camera;
    }
    camera.issue = OcarinaCameraIssue::Projection;
    if (values[0xa8 / sizeof(f32)] != -1.0f || values[0xac / sizeof(f32)] != 0.0f) {
        return camera;
    }
    std::copy_n(values.begin() + 0x30 / sizeof(f32), 16, camera.current.begin());
    std::copy_n(values.begin() + 0x180 / sizeof(f32), 16, camera.previous.begin());
    camera.issue = OcarinaCameraIssue::None;
    return camera;
}

/// Row-major transform from current clip space into the supplied previous camera's clip space.
inline std::optional<OcarinaCameraMatrix> OcarinaClipToPreviousClip(
    const OcarinaCameraMatrix& current, const OcarinaCameraMatrix& previous) {
    std::array<std::array<f64, 8>, 4> rows{};
    for (size_t i = 0; i < 4; ++i) {
        std::copy_n(current.begin() + i * 4, 4, rows[i].begin());
        rows[i][i + 4] = 1.0;
    }
    for (size_t col = 0; col < 4; ++col) {
        const auto pivot = std::max_element(
            rows.begin() + col, rows.end(),
            [col](const auto& a, const auto& b) { return std::abs(a[col]) < std::abs(b[col]); });
        std::swap(rows[col], *pivot);
        const f64 divisor = rows[col][col];
        if (!std::isfinite(divisor) || std::abs(divisor) < 1e-10) {
            return std::nullopt;
        }
        for (f64& value : rows[col]) {
            value /= divisor;
        }
        for (size_t row = 0; row < 4; ++row) {
            if (row == col) {
                continue;
            }
            const f64 scale = rows[row][col];
            for (size_t i = 0; i < 8; ++i) {
                rows[row][i] -= scale * rows[col][i];
            }
        }
    }
    OcarinaCameraMatrix result{};
    for (size_t row = 0; row < 4; ++row) {
        for (size_t col = 0; col < 4; ++col) {
            f64 value{};
            for (size_t i = 0; i < 4; ++i) {
                value += previous[row * 4 + i] * rows[i][col + 4];
            }
            result[row * 4 + col] = static_cast<f32>(value);
        }
    }
    if (!std::ranges::all_of(result, [](f32 value) { return std::isfinite(value); })) {
        return std::nullopt;
    }
    return result;
}

struct OcarinaHistoryMotion {
    OcarinaCameraMatrix transform;
    bool reset;
};

/// A cut can put part of the far plane behind the old camera or more than half a screen away.
inline bool OcarinaHistoryCanReproject(const OcarinaCameraMatrix& motion) {
    for (const f64 x : {-1.0, 1.0}) {
        for (const f64 y : {-1.0, 1.0}) {
            // The motion shader uses [-1, 1] clip depth, so the far plane is z = 1.
            const f64 w = motion[12] * x + motion[13] * y + motion[14] + motion[15];
            if (!(w > 1e-6)) {
                return false;
            }
            const f64 old_x = (motion[0] * x + motion[1] * y + motion[2] + motion[3]) / w;
            const f64 old_y = (motion[4] * x + motion[5] * y + motion[6] + motion[7]) / w;
            if (!(std::abs(old_x - x) <= 1.0 && std::abs(old_y - y) <= 1.0)) {
                return false;
            }
        }
    }
    return true;
}

// Reproject into the camera used for the actual history. Fall back to the guest's own previous
// camera only when restarting that history.
inline std::optional<OcarinaHistoryMotion> SelectOcarinaHistoryMotion(
    const OcarinaCameraMatrix& current, const OcarinaCameraMatrix& guest_previous,
    const OcarinaCameraMatrix& recorded_camera, std::optional<u64> last_frame, u64 frame) {
    if (last_frame && frame == *last_frame + 1) {
        const auto motion = OcarinaClipToPreviousClip(current, recorded_camera);
        if (motion && OcarinaHistoryCanReproject(*motion)) {
            return OcarinaHistoryMotion{*motion, false};
        }
    }
    const auto motion = OcarinaClipToPreviousClip(current, guest_previous);
    if (!motion) {
        return std::nullopt;
    }
    return OcarinaHistoryMotion{*motion, true};
}

} // namespace VideoCommon
