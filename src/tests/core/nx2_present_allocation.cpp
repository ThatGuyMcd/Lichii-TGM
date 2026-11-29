// SPDX-FileCopyrightText: Copyright 2026 Lichii-TGM contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include <array>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <new>
#include <optional>

#include "core/hle/service/nx2_present_queue.h"

namespace {
thread_local int allocations_before_failure = -1;
thread_local bool allocation_failed = false;
thread_local bool keep_failing = false;
} // namespace

void* operator new(std::size_t bytes) {
    if ((allocations_before_failure >= 0 && allocations_before_failure-- == 0) ||
        (allocation_failed && keep_failing)) {
        allocation_failed = true;
        throw std::bad_alloc{};
    }
    if (void* memory = std::malloc(bytes == 0 ? 1 : bytes)) {
        return memory;
    }
    throw std::bad_alloc{};
}

void* operator new[](std::size_t bytes) {
    return ::operator new(bytes);
}

void operator delete(void* memory) noexcept {
    std::free(memory);
}

void operator delete[](void* memory) noexcept {
    std::free(memory);
}

void operator delete(void* memory, std::size_t) noexcept {
    std::free(memory);
}

void operator delete[](void* memory, std::size_t) noexcept {
    std::free(memory);
}

namespace {
using namespace std::chrono_literals;
constexpr u32 ReleaseId = 1;
constexpr u32 NoFence = ~0U;

struct Fixture {
    Fixture() {
        timing.SetMulticore(false);
        timing.Initialize([] {});
    }

    Core::Timing::CoreTiming timing;
    Tegra::Host1x::SyncpointManager syncpoints;
};

bool FailedTimerKeepsHeapUsable() {
    Fixture f;
    int invocations = 0;
    const auto event = Core::Timing::CreateEvent(
        "present allocation test",
        [&](s64, std::chrono::nanoseconds) -> std::optional<std::chrono::nanoseconds> {
            ++invocations;
            return std::nullopt;
        });
    allocation_failed = false;
    allocations_before_failure = 0;
    try {
        f.timing.ScheduleEvent(0ns, event, true);
    } catch (const std::bad_alloc&) {
    }
    allocations_before_failure = -1;
    if (!allocation_failed) {
        return false;
    }
    if (f.timing.Advance() || invocations != 0) {
        return false;
    }
    f.timing.ScheduleEvent(0ns, event, true);
    return !f.timing.Advance() && invocations == 1;
}

bool FailedCancellationScratchPreservesUnrelatedEvents() {
    for (const int failure_index : {0, 2}) {
        Fixture f;
        int cancelled_calls = 0;
        size_t live_calls = 0;
        std::array<int, 4> order{};
        std::array<std::shared_ptr<Core::Timing::EventType>, 4> live;
        const auto cancelled = Core::Timing::CreateEvent(
            "cancelled", [&](s64, std::chrono::nanoseconds) -> std::optional<std::chrono::nanoseconds> {
                ++cancelled_calls;
                return std::nullopt;
            });
        for (size_t i = 0; i < live.size(); ++i) {
            live[i] = Core::Timing::CreateEvent(
                "live", [&, i](s64, std::chrono::nanoseconds) -> std::optional<std::chrono::nanoseconds> {
                    if (live_calls < order.size()) {
                        order[live_calls] = static_cast<int>(i + 1);
                    }
                    ++live_calls;
                    return std::nullopt;
                });
        }
        for (size_t i = 0; i < 70; ++i) {
            f.timing.ScheduleEvent(0ns, cancelled, true);
            if (i % 23 == 0) {
                f.timing.ScheduleEvent(0ns, live[i / 23], true);
            }
        }

        allocation_failed = false;
        allocations_before_failure = failure_index;
        keep_failing = true;
        try {
            f.timing.UnscheduleEvent(cancelled);
        } catch (const std::bad_alloc&) {
            keep_failing = false;
            return false;
        }
        keep_failing = false;
        allocations_before_failure = -1;
        if (!allocation_failed || cancelled->sequence_number != 1 || f.timing.Advance() ||
            cancelled_calls != 0 || live_calls != live.size() ||
            order != std::array{1, 2, 3, 4}) {
            return false;
        }
    }
    std::puts("Cancelled all matching events and preserved FIFO order without scratch allocation");
    return true;
}

bool FailedEnqueueLeavesFenceAndCompletionRetryable() {
    unsigned cold_failures = 0;
    unsigned warm_failures = 0;
    for (u32 earlier = 0; earlier < Service::Nx2PresentReleaseQueue::Capacity; ++earlier) {
        for (int failure_index = 0; failure_index < 8; ++failure_index) {
            Fixture f;
            constexpr u32 FrameId = 2;
            Service::Nx2PresentReleaseQueue queue{f.timing, f.syncpoints, ReleaseId};
            for (u32 value = 1; value <= earlier; ++value) {
                if (queue.Queue(0ns, NoFence, 0) != value) {
                    return false;
                }
            }

            auto completion = std::make_shared<std::atomic<bool>>(false);
            allocation_failed = false;
            allocations_before_failure = failure_index;
            const auto first = queue.Queue(0ns, FrameId, 1, completion);
            allocations_before_failure = -1;
            if (allocation_failed) {
                if (first || f.syncpoints.GetGuestSyncpointValue(ReleaseId) != 0 ||
                    queue.Queue(0ns, FrameId, 1, completion) != earlier + 1) {
                    return false;
                }
                ++(earlier == 0 ? cold_failures : warm_failures);
            } else if (first != earlier + 1) {
                return false;
            }

            if (!f.timing.Advance() || f.syncpoints.GetGuestSyncpointValue(ReleaseId) != earlier) {
                return false;
            }
            f.syncpoints.IncrementGuest(FrameId);
            f.timing.AddTicks(1'000'000'000);
            if (!f.timing.Advance() || f.syncpoints.GetGuestSyncpointValue(ReleaseId) != earlier) {
                return false;
            }
            completion->store(true, std::memory_order_release);
            f.timing.AddTicks(1'000'000'000);
            if (f.timing.Advance() || f.syncpoints.GetGuestSyncpointValue(ReleaseId) != earlier + 1) {
                return false;
            }
        }
    }
    std::printf("Recovered from %u cold and %u warm allocation failures\n", cold_failures,
                warm_failures);
    // Different deque implementations allocate at different points within the slot limit.
    return cold_failures > 0;
}
} // namespace

int main() {
    try {
        if (!FailedTimerKeepsHeapUsable() || !FailedEnqueueLeavesFenceAndCompletionRetryable()) {
            std::fputs("Native present did not recover from a failed allocation\n", stderr);
            return EXIT_FAILURE;
        }
        if (!FailedCancellationScratchPreservesUnrelatedEvents()) {
            std::fputs("CoreTiming did not preserve events after failed cancellation scratch allocation\n",
                       stderr);
            return EXIT_FAILURE;
        }
    } catch (const std::bad_alloc&) {
        std::fputs("Native present enqueue propagated an allocation failure\n", stderr);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
