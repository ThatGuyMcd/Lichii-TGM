// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <future>
#include <memory>
#include <mutex>
#include <stop_token>
#include <thread>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include "common/scope_exit.h"
#include "common/settings.h"
#include "core/core.h"
#include "tests/core/system_test_context.h"
#include "video_core/fence_manager.h"
#include "video_core/gpu.h"
#include "video_core/renderer_null/null_rasterizer.h"

namespace VideoCommon {

struct FenceManagerTestAccess {
    template <typename Traits>
    static std::stop_token WorkerStopToken(const FenceManager<Traits>& manager) {
        return manager.fence_thread.get_stop_token();
    }
};

} // namespace VideoCommon

namespace {

struct Cache {
    std::mutex mutex;
    bool HasUncommittedFlushes() const { return true; }
    bool HasAsyncFlushWork() const { return true; }
    bool ShouldWaitAsyncFlushes() const { return true; }
    void AccumulateFlushes() {}
    void CommitAsyncFlushes() {}
    void PopAsyncFlushes() {}
};

struct Fence : VideoCommon::FenceBase {
    Fence(bool stubbed, u64 tick_) : FenceBase{stubbed}, tick{tick_} {}
    u64 tick;
};

struct Traits {
    using FenceType = std::shared_ptr<Fence>;
    using TextureCacheType = Cache;
    using BufferCacheType = Cache;
    using QueryCacheType = Cache;
    static constexpr bool HAS_ASYNC_CHECK = true;
};

struct ShutdownProbe {
    std::stop_token stop_token;
    std::promise<void> entered_wait;
    std::atomic<bool> derived_finished{};
    std::atomic<bool> wait_returned_live{};
};

struct RetirementGate {
    std::promise<void> entered_wait;
    std::shared_future<void> release;
};

struct Submission {
    std::mutex mutex;
    std::condition_variable cv;
    u64 submitted{};
    std::atomic<bool> timed_out{};
    bool wrong_owner{};
    const std::thread::id owner = std::this_thread::get_id();
    ShutdownProbe* shutdown_probe{};
    RetirementGate* retirement_gate{};
};

struct BatchOutput {
    std::vector<u32> values;
    std::atomic<u32> created{};
    std::atomic<u32> destroyed{};
};

class RecordingBatch final : public VideoCommon::SyncOperationBatch {
public:
    explicit RecordingBatch(BatchOutput& output_) : output{output_} { ++output.created; }
    ~RecordingBatch() override { ++output.destroyed; }
    void Append(const void* record) override { values.push_back(*static_cast<const u32*>(record)); }
    void Run() override { output.values.insert(output.values.end(), values.begin(), values.end()); }
    static std::shared_ptr<VideoCommon::SyncOperationBatch> Create(void* owner) {
        return std::make_shared<RecordingBatch>(*static_cast<BatchOutput*>(owner));
    }

private:
    BatchOutput& output;
    std::vector<u32> values;
};

class FenceManager final : public VideoCommon::FenceManager<Traits> {
public:
    FenceManager(VideoCore::RasterizerInterface& rasterizer_, Tegra::GPU& gpu_, Cache& texture,
                 Cache& buffer, Cache& query, Submission& submission_)
        : VideoCommon::FenceManager<Traits>{rasterizer_, gpu_, texture, buffer, query},
          submission{submission_} {}

    ~FenceManager() override {
        StopFenceThread();
        if (submission.shutdown_probe) {
            submission.shutdown_probe->derived_finished.store(true);
        }
    }

    u64 queued{};
    u32 submissions{};

protected:
    std::shared_ptr<Fence> CreateFence(bool stubbed) override {
        return std::make_shared<Fence>(stubbed, queued + 1);
    }

    void QueueFence(std::shared_ptr<Fence>& fence) override {
        queued = fence->tick;
    }

    bool IsFenceSignaled(std::shared_ptr<Fence>& fence) const override {
        std::scoped_lock lock{submission.mutex};
        return submission.submitted >= fence->tick;
    }

    void WaitFence(std::shared_ptr<Fence>& fence) override {
        if (auto* gate = submission.retirement_gate; gate && fence->tick == 1) {
            gate->entered_wait.set_value();
            if (gate->release.wait_for(std::chrono::seconds{5}) != std::future_status::ready) {
                submission.timed_out.store(true);
            }
        }
        std::unique_lock lock{submission.mutex};
        if (auto* probe = submission.shutdown_probe) {
            std::condition_variable_any release;
            probe->entered_wait.set_value();
            release.wait_for(lock, probe->stop_token, std::chrono::seconds{5}, [] { return false; });
            probe->wait_returned_live.store(probe->stop_token.stop_requested() &&
                                            !probe->derived_finished.load());
            return;
        }
        if (!submission.cv.wait_for(lock, std::chrono::seconds{2},
                                    [&] { return submission.submitted >= fence->tick; })) {
            submission.timed_out.store(true);
        }
    }

    void SubmitDeferredWork() override {
        std::scoped_lock lock{submission.mutex};
        submission.wrong_owner |= std::this_thread::get_id() != submission.owner;
        submission.submitted = queued;
        ++submissions;
        submission.cv.notify_all();
    }

private:
    Submission& submission;
};

} // namespace

TEST_CASE("Fence record batches preserve foreign callback order and seal before publication",
          "[video_core][split_fence_wait][query_batch]") {
    ScopedSystemTestContext context;
    Core::System system;
    Tegra::GPU gpu{system, false, false};
    Null::RasterizerNull rasterizer{gpu};
    Cache texture, buffer, query;
    Submission submission;
    const auto previous = Settings::values.gpu_fence_behavior.GetValue();
    SCOPE_EXIT { Settings::values.gpu_fence_behavior.SetValue(previous); };
    Settings::values.gpu_fence_behavior.SetValue(Settings::GpuFenceBehavior::Accurate);
    BatchOutput output;
    {
        FenceManager manager{rasterizer, gpu, texture, buffer, query, submission};
        u32 value = 0;
        manager.AppendSyncOperation(&output, RecordingBatch::Create, &value);
        value = 1;
        manager.AppendSyncOperation(&output, RecordingBatch::Create, &value);
        REQUIRE(output.created.load() == 1);
        // This callback must split the open batch even though it did not come from the GPU.
        std::jthread foreign([&] { manager.SyncOperation([&] { output.values.push_back(2); }); });
        foreign.join();
        value = 3;
        manager.AppendSyncOperation(&output, RecordingBatch::Create, &value);
        manager.SignalFence([&] { output.values.push_back(4); });
        for (value = 5; value < 2055; ++value) {
            manager.AppendSyncOperation(&output, RecordingBatch::Create, &value);
        }
        // Inputs were stack values reused by the producer, not retained pointers.
        value = ~0U;
        manager.WaitPendingFences(true);
        REQUIRE(output.values.size() == 2055);
        for (u32 i = 0; i < output.values.size(); ++i) {
            REQUIRE(output.values[i] == i);
        }
        REQUIRE(output.created.load() == 5); // two before the fence, three bounded batches after it
    }
    REQUIRE(output.destroyed.load() == output.created.load());
}

TEST_CASE("Fence shutdown releases unsubmitted record batches without running them",
          "[video_core][split_fence_wait][query_batch]") {
    ScopedSystemTestContext context;
    Core::System system;
    Tegra::GPU gpu{system, false, false};
    Null::RasterizerNull rasterizer{gpu};
    Cache texture, buffer, query;
    Submission submission;
    BatchOutput output;
    {
        FenceManager manager{rasterizer, gpu, texture, buffer, query, submission};
        for (u32 value = 0; value < 16; ++value) {
            manager.AppendSyncOperation(&output, RecordingBatch::Create, &value);
        }
        REQUIRE(output.created.load() == 1);
    }
    REQUIRE(output.values.empty());
    REQUIRE(output.destroyed.load() == 1);
}

TEST_CASE("Delayed fence callbacks submit before the owner waits", "[video_core][split_fence_wait]") {
    ScopedSystemTestContext context;
    Core::System system;
    Tegra::GPU gpu{system, false, false};
    Null::RasterizerNull rasterizer{gpu};
    Cache texture, buffer, query;
    Submission submission;
    const auto previous = Settings::values.gpu_fence_behavior.GetValue();
    SCOPE_EXIT { Settings::values.gpu_fence_behavior.SetValue(previous); };
    Settings::values.gpu_fence_behavior.SetValue(Settings::GpuFenceBehavior::Accurate);
    std::vector<u32> callbacks;
    {
        FenceManager manager{rasterizer, gpu, texture, buffer, query, submission};
        for (u32 i = 0; i < 128; ++i) {
            manager.SyncOperation([&, i] { callbacks.push_back(i * 2); });
            manager.SignalFence([&, i] { callbacks.push_back(i * 2 + 1); });
            REQUIRE(manager.submissions == i + 1);
        }
        manager.WaitPendingFences(true);
        REQUIRE(manager.submissions == 130);
        REQUIRE_FALSE(submission.timed_out.load());
        REQUIRE_FALSE(submission.wrong_owner);
    }
    REQUIRE(callbacks.size() == 256);
    for (u32 i = 0; i < callbacks.size(); ++i) {
        REQUIRE(callbacks[i] == i);
    }
}

TEST_CASE("Immediate fence waits still submit outstanding work", "[video_core][split_fence_wait]") {
    ScopedSystemTestContext context;
    Core::System system;
    Tegra::GPU gpu{system, false, false};
    Null::RasterizerNull rasterizer{gpu};
    Cache texture, buffer, query;
    Submission submission;
    const auto previous = Settings::values.gpu_fence_behavior.GetValue();
    const auto previous_accuracy = Settings::values.current_gpu_accuracy;
    SCOPE_EXIT {
        Settings::values.gpu_fence_behavior.SetValue(previous);
        Settings::values.current_gpu_accuracy = previous_accuracy;
    };
    Settings::values.gpu_fence_behavior.SetValue(Settings::GpuFenceBehavior::Default);
    Settings::values.current_gpu_accuracy = Settings::GpuAccuracy::Low;
    std::atomic<bool> callback{};
    {
        FenceManager manager{rasterizer, gpu, texture, buffer, query, submission};
        manager.SyncOperation([&] { callback.store(true); });
        manager.SignalFence([] {});
        REQUIRE(manager.submissions == 0);
        manager.WaitPendingFences(false);
        REQUIRE(manager.submissions == 0);
        manager.WaitPendingFences(true);
        REQUIRE(manager.submissions == 1);
        Settings::values.current_gpu_accuracy = Settings::GpuAccuracy::High;
        manager.WaitPendingFences(true);
        REQUIRE(manager.submissions == 3);
        REQUIRE_FALSE(submission.timed_out.load());
        REQUIRE_FALSE(submission.wrong_owner);
    }
    REQUIRE(callback.load());
}

TEST_CASE("Forced immediate fence waits retire earlier work before returning",
          "[video_core][split_fence_wait]") {
    using namespace std::chrono_literals;
    ScopedSystemTestContext context;
    Core::System system;
    Tegra::GPU gpu{system, false, false};
    Null::RasterizerNull rasterizer{gpu};
    Cache texture, buffer, query;
    const auto previous = Settings::values.gpu_fence_behavior.GetValue();
    SCOPE_EXIT { Settings::values.gpu_fence_behavior.SetValue(previous); };
    Settings::values.gpu_fence_behavior.SetValue(Settings::GpuFenceBehavior::Immediate);

    std::promise<void> release;
    RetirementGate gate{{}, release.get_future().share()};
    Submission submission;
    submission.retirement_gate = &gate;
    std::atomic<bool> earlier_retired{};
    bool ordinary_callback{};
    bool gate_open{};
    const auto open_gate = [&] {
        if (!gate_open) {
            gate_open = true;
            release.set_value();
        }
    };
    FenceManager manager{rasterizer, gpu, texture, buffer, query, submission};
    std::future<bool> waiter;
    SCOPE_EXIT { open_gate(); };

    manager.SyncOperation([&] { earlier_retired.store(true); });
    manager.SignalFence([&] { ordinary_callback = true; });
    REQUIRE(ordinary_callback);
    REQUIRE(gate.entered_wait.get_future().wait_for(2s) == std::future_status::ready);

    waiter = std::async(std::launch::async, [&] {
        manager.WaitPendingFences(true);
        return earlier_retired.load();
    });
    {
        std::unique_lock lock{submission.mutex};
        REQUIRE(submission.cv.wait_for(lock, 2s, [&] { return submission.submitted == 2; }));
    }
    CHECK_FALSE(earlier_retired.load());
    CHECK(waiter.wait_for(150ms) == std::future_status::timeout);
    open_gate();
    REQUIRE(waiter.wait_for(2s) == std::future_status::ready);
    CHECK(waiter.get());
    CHECK_FALSE(submission.timed_out.load());
}

TEST_CASE("Recycled fence operation lists release captures and stop across idle boundaries",
          "[video_core][split_fence_wait]") {
    ScopedSystemTestContext context;
    Core::System system;
    Tegra::GPU gpu{system, false, false};
    Null::RasterizerNull rasterizer{gpu};
    Cache texture, buffer, query;
    const auto previous = Settings::values.gpu_fence_behavior.GetValue();
    SCOPE_EXIT { Settings::values.gpu_fence_behavior.SetValue(previous); };
    Settings::values.gpu_fence_behavior.SetValue(Settings::GpuFenceBehavior::Accurate);
    for (u32 instance = 0; instance < 32; ++instance) {
        Submission submission;
        std::vector<u32> callbacks;
        std::vector<std::weak_ptr<u32>> captures;
        {
            FenceManager manager{rasterizer, gpu, texture, buffer, query, submission};
            for (u32 wave = 0; wave < 4; ++wave) {
                for (u32 index = 0; index < 16; ++index) {
                    auto payload = std::make_shared<u32>(wave * 16 + index);
                    captures.push_back(payload);
                    manager.SyncOperation([&, payload] { callbacks.push_back(*payload); });
                    manager.SignalFence([] {});
                }
                // Drain before another wave, repeatedly crossing the worker's sleep/wake edge.
                manager.WaitPendingFences(true);
            }
            manager.WaitPendingFences(true);
            REQUIRE_FALSE(submission.timed_out.load());
            REQUIRE_FALSE(submission.wrong_owner);
        }
        REQUIRE(callbacks.size() == 64);
        for (u32 index = 0; index < callbacks.size(); ++index) {
            CHECK(callbacks[index] == index);
            CHECK(captures[index].expired());
        }
    }
    // Also stop a newly started worker whose first action can be entering its empty wait.
    for (u32 instance = 0; instance < 32; ++instance) {
        Submission submission;
        FenceManager manager{rasterizer, gpu, texture, buffer, query, submission};
    }
}

TEST_CASE("Fence teardown joins the worker before the backend destructor completes",
          "[video_core][split_fence_wait]") {
    ScopedSystemTestContext context;
    Core::System system;
    Tegra::GPU gpu{system, false, false};
    Null::RasterizerNull rasterizer{gpu};
    Cache texture, buffer, query;
    ShutdownProbe probe;
    Submission submission;
    submission.shutdown_probe = &probe;
    auto entered = probe.entered_wait.get_future();
    {
        FenceManager manager{rasterizer, gpu, texture, buffer, query, submission};
        probe.stop_token = VideoCommon::FenceManagerTestAccess::WorkerStopToken<Traits>(manager);
        manager.SignalFence([] {});
        REQUIRE(entered.wait_for(std::chrono::seconds{5}) == std::future_status::ready);
    }
    CHECK(probe.derived_finished.load());
    CHECK(probe.wait_returned_live.load());
}
