// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <array>
#include <cstddef>

#include "video_core/engines/maxwell_3d.h"
#include "video_core/surface.h"

namespace Vulkan {

inline bool IsIntegerColorTarget(Tegra::RenderTargetFormat format) {
    const auto pixel_format = VideoCore::Surface::TryPixelFormatFromRenderTargetFormat(format);
    return pixel_format && VideoCore::Surface::IsPixelFormatInteger(*pixel_format);
}

class ColorBlendFormats {
public:
    static constexpr size_t NumTargets = Tegra::Engines::Maxwell3D::Regs::NumRenderTargets;
    using Formats = std::array<Tegra::RenderTargetFormat, NumTargets>;

    // Re-emit blend enables only when a format change affects integer-target masking.
    bool Update(const Formats& formats) {
        if (formats == previous_formats) {
            return false;
        }
        previous_formats = formats;
        u32 new_integer_targets = 0;
        for (size_t index = 0; index < formats.size(); ++index) {
            if (IsIntegerColorTarget(formats[index])) {
                new_integer_targets |= 1U << index;
            }
        }
        const bool changed = integer_targets != new_integer_targets;
        integer_targets = new_integer_targets;
        return changed;
    }

    bool Enable(size_t index, bool requested) const {
        return requested && (integer_targets & (1U << index)) == 0;
    }

private:
    Formats previous_formats{};
    u32 integer_targets{};
};

} // namespace Vulkan
