// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#include <atomic>
#include <chrono>
#include <future>

#include <catch2/catch_test_macros.hpp>

#include "video_core/host1x/syncpoint_manager.h"

namespace {
using Manager = Tegra::Host1x::SyncpointManager;
using namespace std::chrono_literals;

struct SlotRequest {
    u32 syncpoint{};
    std::atomic<bool> pending{};
    Manager::ActionHandle handle{};
};

struct SystemProbe {
    Manager manager;
    SystemProbe& Host1x() { return *this; }
    Manager& GetSyncpointManager() { return manager; }
};

struct SlotProbe {
    SystemProbe system;
    SlotRequest slot_request{.syncpoint = 9};

    bool Cancel(SlotRequest& request) {
#include "nx2_syncpt_cancel.inc"
    }
};
} // namespace

TEST_CASE("Rearming an NX2 syncpoint slot waits for the old event signal", "[nx2_syncpt_slot]") {
    SlotProbe slot;
    auto& request = slot.slot_request;
    auto& manager = slot.system.manager;
    std::atomic<u32> event_signals{};
    std::promise<void> before_signal, release_signal, rearm_started;
    auto entered = before_signal.get_future();
    auto release = release_signal.get_future();
    auto started = rearm_started.get_future();
    request.pending = true;
    request.handle = manager.RegisterGuestAction(request.syncpoint, 1, [&] {
        request.pending = false;
        before_signal.set_value();
        release.wait();
        ++event_signals;
    });
    auto increment = std::async(std::launch::async, [&] {
        manager.IncrementGuest(request.syncpoint);
    });
    const bool callback_entered = entered.wait_for(3s) == std::future_status::ready;
    auto rearm = std::async(std::launch::async, [&] {
        rearm_started.set_value();
        const bool was_pending = slot.Cancel(request);
        event_signals = 0;
        request.pending = true;
        request.handle = manager.RegisterGuestAction(request.syncpoint, 2, [&] {
            request.pending = false;
            ++event_signals;
        });
        return was_pending;
    });
    const bool rearm_entered = started.wait_for(3s) == std::future_status::ready;
    const bool returned_early = rearm.wait_for(50ms) == std::future_status::ready;
    release_signal.set_value();
    increment.get();
    const bool was_pending = rearm.get();
    REQUIRE(callback_entered);
    REQUIRE(rearm_entered);
    CHECK_FALSE(was_pending);
    CHECK_FALSE(returned_early);
    CHECK(event_signals.load() == 0);
    CHECK(request.pending.load());
    manager.IncrementGuest(request.syncpoint);
    CHECK(event_signals.load() == 1);
    CHECK_FALSE(request.pending.load());
}

TEST_CASE("Aborting an NX2 syncpoint slot retires its pending action once", "[nx2_syncpt_slot]") {
    SlotProbe slot;
    auto& request = slot.slot_request;
    auto& manager = slot.system.manager;
    u32 event_signals{};
    request.pending = true;
    request.handle = manager.RegisterGuestAction(request.syncpoint, 1, [&] {
        request.pending = false;
        ++event_signals;
    });
    REQUIRE(request.handle != 0);
    CHECK(slot.Cancel(request));
    CHECK_FALSE(slot.Cancel(request));
    CHECK(request.handle == 0);
    manager.IncrementGuest(request.syncpoint);
    CHECK(event_signals == 0);
    request.pending = true;
    request.handle = manager.RegisterGuestAction(request.syncpoint, 1, [&] {
        request.pending = false;
        ++event_signals;
    });
    CHECK(event_signals == 1);
    CHECK(request.handle == 0);
    CHECK_FALSE(slot.Cancel(request));
}

TEST_CASE("An NX2 syncpoint slot can retire a handle from its own action", "[nx2_syncpt_slot]") {
    SlotProbe slot;
    auto& request = slot.slot_request;
    auto& manager = slot.system.manager;
    bool was_pending = true;
    u32 nested_calls{};
    request.pending = true;
    request.handle = manager.RegisterGuestAction(request.syncpoint, 1, [&] {
        request.pending = false;
        was_pending = slot.Cancel(request);
        manager.WithGuestValuesStable([&] { ++nested_calls; });
    });
    manager.IncrementGuest(request.syncpoint);
    CHECK_FALSE(was_pending);
    CHECK(request.handle == 0);
    CHECK(nested_calls == 1);
}
