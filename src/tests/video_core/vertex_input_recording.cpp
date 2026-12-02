// SPDX-FileCopyrightText: Copyright 2026 Lichii-TGM contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <functional>
#include <memory>
#include <new>
#include <span>
#include <utility>
#include <vector>

#include <boost/container/static_vector.hpp>
#include <catch2/catch_test_macros.hpp>
#include <vulkan/vulkan_core.h>

#include "video_core/renderer_vulkan/vk_state_tracker.h"
#include "video_core/vertex_input_cache.h"

namespace {
using Maxwell = Tegra::Engines::Maxwell3D::Regs;
constexpr size_t NUM_VERTEX_BUFFERS = Maxwell::NumVertexArrays;

namespace Dirty {
using VideoCommon::Dirty::VertexBuffers;
using Vulkan::Dirty::VertexAttribute0;
using Vulkan::Dirty::VertexBinding0;
using Vulkan::Dirty::VertexInput;
} // namespace Dirty

struct Device {
    bool extended_dynamic_state{};

    bool IsExtExtendedDynamicStateSupported() const { return extended_dynamic_state; }
    size_t GetMaxVertexInputAttributes() const { return 16; }
    size_t GetMaxVertexInputBindings() const { return 16; }
};

namespace MaxwellToVK {
VkFormat VertexFormat(const Device&, auto, auto) { return VK_FORMAT_R32_SFLOAT; }
} // namespace MaxwellToVK

namespace vk {
struct CommandBuffer {
    std::vector<std::array<u32, NUM_VERTEX_BUFFERS>>& records;

    void SetVertexInputEXT(std::span<const VkVertexInputBindingDescription2EXT> bindings,
                           std::span<const VkVertexInputAttributeDescription2EXT>) const {
        auto& result = records.emplace_back();
        for (const auto& binding : bindings) {
            result[binding.binding] = binding.stride;
        }
    }
};
} // namespace vk

struct Fixture {
    struct VertexInputState {
        boost::container::static_vector<VkVertexInputBindingDescription2EXT, 32> bindings;
        boost::container::static_vector<VkVertexInputAttributeDescription2EXT, 32> attributes;
    };
    struct Engine {
        Maxwell regs{};
        Tegra::Engines::Maxwell3D::DirtyState dirty{};
    } engine;
    Engine* maxwell3d = &engine;
    struct Repack {
        u32 mask{};
        bool IsVertexRepacked(u32 slot) const { return (mask & (1U << slot)) != 0; }
    } buffer_cache_runtime;
    struct Scheduler {
        bool fail_next{};
        std::vector<std::function<void(vk::CommandBuffer)>> pending;
        std::vector<std::array<u32, NUM_VERTEX_BUFFERS>> recorded;

        void Record(auto command) {
            if (std::exchange(fail_next, false)) {
                throw std::bad_alloc{};
            }
            pending.push_back(std::move(command));
        }

        void Execute() {
            for (const auto& command : pending) {
                command({recorded});
            }
            pending.clear();
        }
    } scheduler;
    Device device;
    bool fast_draw_verify{};
    bool verify_vertex_input{};
    bool vertex_input_recorded{};
    struct {
        u32 vertex_input_mismatches{};
    } fast_draw_stats;
    VideoCommon::VertexInputCache<VertexInputState> vertex_input_cache;
    VertexInputState recorded_vertex_input;
    std::array<u32, VideoCommon::VertexInputKey::MaxEntries> input_strides{};
    u32 input_stride_streams{};

    Fixture() {
        using Attribute = Maxwell::VertexAttribute;
        constexpr u32 constant = decltype(Attribute::constant)::FormatValue(1);
        constexpr auto buffer = decltype(Attribute::buffer)::FormatValue;
        for (auto& attribute : engine.regs.vertex_attrib_format) {
            attribute.hex = constant;
        }
        engine.regs.vertex_attrib_format[0].hex = buffer(7);
        engine.regs.vertex_attrib_format[1].hex = constant | buffer(6);
        engine.regs.vertex_attrib_format[2].hex = buffer(19); // exceeds the host binding limit
        WriteStride(7, 60);
        engine.dirty.flags[Dirty::VertexInput] = true;
    }

    void UpdateVertexBuffer(u32) {}

    void WriteStride(u32 slot, u32 stride) {
        constexpr size_t streams = offsetof(Maxwell, vertex_streams) / sizeof(u32);
        constexpr size_t words_per_stream = sizeof(Maxwell::VertexStream) / sizeof(u32);
        engine.regs.reg_array[streams + slot * words_per_stream] =
            decltype(Maxwell::VertexStream::stride)::FormatValue(stride);
    }

    void RecordStrideOnlyChange(u32 slot, u32 stride) {
        WriteStride(slot, stride);
        engine.dirty.flags[Dirty::VertexBuffers] = true;
        UpdateVertexBuffers(); // Configure consumes the aggregate buffer flag.
        REQUIRE_FALSE(engine.dirty.flags[Dirty::VertexBuffers]);
        UpdateVertexInput(engine.regs);
    }

#include "vertex_input_recording.inc"
};
} // namespace

TEST_CASE("Stride-only changes update recorded input when vertex binds omit stride",
          "[video_core][vertex_input_recording]") {
    Fixture f;
    f.fast_draw_verify = true;
    f.UpdateVertexInput(f.engine.regs);
    f.RecordStrideOnlyChange(7, 64);
    f.RecordStrideOnlyChange(7, 60); // cache hit, while the previous commands still own both states
    f.scheduler.Execute();
    REQUIRE(f.scheduler.recorded.size() == 3);
    CHECK(f.scheduler.recorded[0][7] == 60);
    CHECK(f.scheduler.recorded[1][7] == 64);
    CHECK(f.scheduler.recorded[2][7] == 60);
    CHECK(f.fast_draw_stats.vertex_input_mismatches == 0);
    f.verify_vertex_input = true;
    f.UpdateVertexInput(f.engine.regs);
    CHECK(f.scheduler.pending.empty());
    CHECK(f.fast_draw_stats.vertex_input_mismatches == 0);
}

TEST_CASE("Unreferenced strides and the EDS binding route need no new vertex input command",
          "[video_core][vertex_input_recording]") {
    Fixture f;
    SECTION("The generated input uses one stream") {
        f.UpdateVertexInput(f.engine.regs);
        REQUIRE(f.input_stride_streams == (1U << 7));
        f.RecordStrideOnlyChange(6, 24); // constant attribute
        f.RecordStrideOnlyChange(19, 32); // unsupported binding
        f.RecordStrideOnlyChange(4, 48); // absent attribute
    }
    SECTION("EDS carries the new stride in the buffer bind") {
        f.device.extended_dynamic_state = true;
        f.UpdateVertexInput(f.engine.regs);
        f.RecordStrideOnlyChange(7, 64);
    }
    REQUIRE(f.scheduler.pending.size() == 1);
    // Both modes still record on full state invalidation.
    f.engine.dirty.flags[Dirty::VertexInput] = true;
    f.UpdateVertexInput(f.engine.regs);
    CHECK(f.scheduler.pending.size() == 2);
}

TEST_CASE("Failed vertex input recording leaves dirty state and stride recovery retryable",
          "[video_core][vertex_input_recording]") {
    Fixture f;
    f.scheduler.fail_next = true;
    REQUIRE_THROWS_AS(f.UpdateVertexInput(f.engine.regs), std::bad_alloc);
    CHECK(f.engine.dirty.flags[Dirty::VertexInput]);
    f.UpdateVertexInput(f.engine.regs);
    f.scheduler.fail_next = true;
    REQUIRE_THROWS_AS(f.RecordStrideOnlyChange(7, 64), std::bad_alloc);
    f.UpdateVertexInput(f.engine.regs);
    f.scheduler.Execute();
    REQUIRE(f.scheduler.recorded.size() == 2);
    CHECK(f.scheduler.recorded.back()[7] == 64);
}
