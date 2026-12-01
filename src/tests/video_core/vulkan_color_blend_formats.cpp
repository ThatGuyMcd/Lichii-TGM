// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#include <catch2/catch_test_macros.hpp>

#include "video_core/renderer_vulkan/vk_color_blend_formats.h"

using Tegra::RenderTargetFormat;
using Vulkan::ColorBlendFormats;
using Vulkan::IsIntegerColorTarget;

TEST_CASE("Fixed blending distinguishes integer and normalized attachments",
          "[vulkan_color_blend_formats]") {
    CHECK(IsIntegerColorTarget(RenderTargetFormat::R8_UINT));
    CHECK(IsIntegerColorTarget(RenderTargetFormat::R32_SINT));
    CHECK_FALSE(IsIntegerColorTarget(RenderTargetFormat::R8_UNORM));
    CHECK_FALSE(IsIntegerColorTarget(RenderTargetFormat::R32_FLOAT));
    CHECK_FALSE(IsIntegerColorTarget(RenderTargetFormat::NONE));
}

TEST_CASE("Format-only target changes re-emit dynamic blending when needed",
          "[vulkan_color_blend_formats]") {
    ColorBlendFormats policy;
    ColorBlendFormats::Formats formats{};
    formats[0] = RenderTargetFormat::R8_UNORM;
    formats[7] = RenderTargetFormat::R32_FLOAT;
    CHECK_FALSE(policy.Update(formats));
    CHECK(policy.Enable(0, true));
    CHECK_FALSE(policy.Enable(7, false));

    formats[0] = RenderTargetFormat::R8_UINT;
    CHECK(policy.Update(formats));
    CHECK_FALSE(policy.Enable(0, true));
    CHECK(policy.Enable(7, true));
    CHECK_FALSE(policy.Update(formats));

    formats[0] = RenderTargetFormat::R32_SINT;
    CHECK_FALSE(policy.Update(formats));
    CHECK_FALSE(policy.Enable(0, true));

    formats[0] = RenderTargetFormat::R32_FLOAT;
    formats[7] = RenderTargetFormat::R32_UINT;
    CHECK(policy.Update(formats));
    CHECK(policy.Enable(0, true));
    CHECK_FALSE(policy.Enable(7, true));

    formats[7] = RenderTargetFormat::NONE;
    CHECK(policy.Update(formats));
    CHECK(policy.Enable(7, true));
}
