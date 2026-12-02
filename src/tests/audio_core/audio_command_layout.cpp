// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#include <array>
#include <cstring>

#include <catch2/catch_test_macros.hpp>

#include "audio_core/renderer/command/resample/resample.h"
#include "audio_core/renderer/memory/pool_mapper.h"
#include "audio_core/renderer/sink/circular_buffer_sink_info.h"

using namespace AudioCore::Renderer;

TEST_CASE("Medium resampler selects the correct filter at both ratio boundaries",
          "[audio_command_layout]") {
    constexpr std::array<s16, 4> impulse{0, 16384, 0, 0};
    constexpr std::array ratios{0.75f, 1.0f, 1.25f, 1.3f, 1.75f};
    constexpr std::array<s32, ratios.size()> first_samples{16319, 16319, 13143, 9713, 9713};
    for (size_t index = 0; index < ratios.size(); ++index) {
        CAPTURE(ratios[index]);
        Common::FixedPoint<49, 15> fraction{};
        std::array<s32, 1> result{};
        Resample(result, impulse, ratios[index], fraction, result.size(),
                 AudioCore::SrcQuality::Medium);
        CHECK(result.front() == first_samples[index]);
    }
}

TEST_CASE("Circular sink reads the common enable flag and aligned channel slots",
          "[audio_command_layout]") {
    CircularBufferSinkInfo sink;
    SinkInfoBase::InParameter input{.type = SinkInfoBase::Type::CircularBufferSink,
                                    .in_use = true,
                                    .node_id = 31,
                                    .circular_buffer = {}};
    std::array<u8, sizeof(input.circular_buffer)> payload{};
    payload[0x01] = 0x10;
    payload[0x09] = 0x01;
    payload[0x0C] = 2;
    payload[0x10] = 8;
    payload[0x18] = static_cast<u8>(AudioCore::SampleFormat::PcmInt16);
    payload[0x1C] = 4;
    payload[0x1D] = 7;
    std::memcpy(&input.circular_buffer, payload.data(), payload.size());

    std::array<MemoryPoolInfo, 1> pools{};
    pools.front().SetCpuAddress(AudioCore::CpuAddr{0x1000}, 0x400);
    pools.front().SetDspAddress(AudioCore::CpuAddr{0x2000});
    const PoolMapper mapper(nullptr, pools, static_cast<u32>(pools.size()), false);
    BehaviorInfo::ErrorInfo error{};
    SinkInfoBase::OutStatus status{};

    sink.Update(error, status, input, mapper);
    REQUIRE(sink.IsUsed());
    CHECK(sink.GetNodeId() == 31);
    CHECK(error.error_code == ResultSuccess);
    CHECK_FALSE(sink.ShouldSkip());
    const auto& current =
        *reinterpret_cast<const SinkInfoBase::CircularBufferInParameter*>(sink.GetParameter());
    CHECK(current.inputs[0] == 4);
    CHECK(current.inputs[1] == 7);

    sink.UpdateForCommandGeneration();
    const auto& state =
        *reinterpret_cast<const SinkInfoBase::CircularBufferState*>(sink.GetState());
    CHECK(state.current_pos == 32);

    input.in_use = false;
    sink.Update(error, status, input, mapper);
    CHECK_FALSE(sink.IsUsed());
    sink.UpdateForCommandGeneration();
    CHECK(state.current_pos == 32);
}
