// SPDX-FileCopyrightText: Copyright 2026 Lichii-TGM contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include <array>
#include <bitset>
#include <map>
#include <optional>
#include <span>

#include <catch2/catch_test_macros.hpp>

#include "common/settings.h"
#include "video_core/dirty_flags.h"
#include "video_core/texture_cache/image_info.h"
#include "video_core/texture_cache/render_targets.h"

namespace {
using namespace VideoCommon;
using VideoCore::Surface::SurfaceType;
using Maxwell = Tegra::Engines::Maxwell3D::Regs;

constexpr GPUVAddr Color0 = 0x10000;
constexpr GPUVAddr Color1 = 0x20000;
constexpr GPUVAddr Zeta = 0x30000;
constexpr ImageViewId View0{1};
constexpr ImageViewId View1{2};
constexpr ImageViewId DepthView{3};

struct Fixture {
    struct ImageBase {
        ImageInfo info;
        GPUVAddr gpu_addr;
    };
    struct ImageViewBase {
        ImageId image_id;
        GPUVAddr gpu_addr;
        Extent3D size;
    };
    struct Engine {
        Maxwell regs{};
        struct {
            std::bitset<256> flags;
        } dirty;
    } engine;
    Engine* maxwell3d = &engine;
    RenderTargets render_targets;
    std::map<ImageId, ImageBase> slot_images;
    std::map<ImageViewId, ImageViewBase> slot_image_views;
    std::array<std::optional<bool>, 3> invalidated;
    std::array<ImageId, NUM_RT> rt_image_id{};
    ImageId rt_depth_image_id;
    u32 rt_active_mask{};
    u64 render_targets_serial{};
    bool is_rescaling{};
    bool clearing_render_targets{};
    u32 clear_layer_count{};
    std::optional<u32> clear_target_slot;

    Fixture() {
        auto& regs = engine.regs;
        regs.rt_control.count.Assign(2);
        regs.rt_control.target0.Assign(0);
        regs.rt_control.target1.Assign(1);
        for (const auto& [i, address] : {std::pair{0, Color0}, std::pair{1, Color1}}) {
            regs.rt[i].address_low = static_cast<u32>(address);
            regs.rt[i].format = Tegra::RenderTargetFormat::A8B8G8R8_UNORM;
            regs.rt[i].width = 64;
            regs.rt[i].height = 64;
            Bind(ImageViewId{static_cast<u32>(i + 1)}, address, PixelFormat::A8B8G8R8_UNORM);
        }
        regs.zeta_enable = 1;
        regs.zeta.address_low = static_cast<u32>(Zeta);
        regs.zeta_size.width = 64;
        regs.zeta_size.height = 64;
        regs.surface_clip.width.Assign(64);
        regs.surface_clip.height.Assign(64);
        Bind(DepthView, Zeta, PixelFormat::D24_UNORM_S8_UINT);
        render_targets.color_buffer_ids[0] = View0;
        render_targets.color_buffer_ids[1] = View1;
        render_targets.depth_buffer_id = DepthView;
    }

    void Bind(ImageViewId view, GPUVAddr address, PixelFormat format) {
        ImageInfo info;
        info.format = format;
        info.type = ImageType::e2D;
        info.size = {64, 64, 1};
        slot_images.emplace(view, ImageBase{info, address});
        slot_image_views.emplace(view, ImageViewBase{view, address, info.size});
    }

    void SetColorClear(u32 slot) {
        auto& surface = engine.regs.clear_surface;
        surface.raw = 0;
        surface.RT.Assign(slot);
        surface.R.Assign(1);
        surface.G.Assign(1);
        surface.B.Assign(1);
        surface.A.Assign(1);
    }

    void InvalidatePaddedDepthTargetForResolution() {}
    bool RescaleRenderTargets() { return false; }
    void PrepareImageView(ImageViewId id, bool, bool drop) {
        if (id) {
            invalidated[id.index - 1] = drop;
        }
    }

    void CheckInvalidation(bool color0, bool color1, bool depth, u32 layers = 1) {
        for (const bool dirty : {false, true}) {
            invalidated.fill(std::nullopt);
            engine.dirty.flags[Dirty::RenderTargets] = dirty;
            UpdateRenderTargets(true, layers);
            CHECK(invalidated == std::array<std::optional<bool>, 3>{color0, color1, depth});
            CHECK_FALSE(clearing_render_targets);
            CHECK(clear_layer_count == 0);
        }
    }

#include "texture_clear_targets.inc"
};
} // namespace

TEST_CASE("Shared clear preparation keeps guest data on untouched or partial targets",
          "[video_core][texture_clear_targets]") {
    Fixture f;
    auto& regs = f.engine.regs;
    f.SetColorClear(0);
    f.CheckInvalidation(true, false, false);
    f.SetColorClear(1);
    f.CheckInvalidation(false, true, false);
    regs.clear_surface.A.Assign(0);
    f.CheckInvalidation(false, false, false);
    f.SetColorClear(0);
    f.CheckInvalidation(false, false, false, 0);
    regs.clear_surface.layer.Assign(1);
    f.CheckInvalidation(false, false, false);
    f.SetColorClear(0);
    regs.rt_control.target0.Assign(1);
    f.CheckInvalidation(false, false, false);
    regs.rt_control.target0.Assign(0);
    f.slot_images.at(View0).info.type = ImageType::e3D;
    f.CheckInvalidation(false, false, false);
}

TEST_CASE("A packed depth and stencil clear only drops an upload with both aspects intact",
          "[video_core][texture_clear_targets]") {
    Fixture f;
    auto& regs = f.engine.regs;
    regs.clear_surface.Z.Assign(1);
    f.CheckInvalidation(false, false, false);
    f.slot_images.at(DepthView).info.format = PixelFormat::D32_FLOAT;
    f.CheckInvalidation(false, false, true);
    f.slot_images.at(DepthView).info.format = PixelFormat::D24_UNORM_S8_UINT;
    regs.clear_surface.S.Assign(1);
    regs.stencil_front_mask = 0;
    f.CheckInvalidation(false, false, false);
    regs.stencil_front_mask = 0x7F;
    f.CheckInvalidation(false, false, false);
    regs.stencil_front_mask = 0xFF;
    f.CheckInvalidation(false, false, true);
    // Keep the existing surface-clip policy when another attachment is smaller.
    regs.rt[0].height = 32;
    f.CheckInvalidation(false, false, true);
    regs.surface_clip.height.Assign(32);
    f.CheckInvalidation(false, false, false);
}

TEST_CASE("A clear may skip a join upload only for a fully overwritten named attachment",
          "[video_core][texture_clear_targets]") {
    Fixture f;
    f.SetColorClear(1);
    f.engine.regs.rt[0].address_low = static_cast<u32>(Color1);
    f.clearing_render_targets = true;
    f.clear_layer_count = 1;
    const auto& info = f.slot_images.at(View1).info;
    CHECK_FALSE(f.JoinOverwrittenByClear(info, Color1, {}));
    f.clear_target_slot = 0;
    CHECK_FALSE(f.JoinOverwrittenByClear(info, Color1, {}));
    f.clear_target_slot = 1;
    CHECK(f.JoinOverwrittenByClear(info, Color1, {}));
    f.engine.regs.zeta_size.width = 32;
    CHECK_FALSE(f.JoinOverwrittenByClear(info, Color1, {}));
}
