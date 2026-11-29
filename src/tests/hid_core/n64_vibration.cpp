// SPDX-FileCopyrightText: Copyright 2026 Lichii-TGM contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include <catch2/catch_test_macros.hpp>

#include "hid_core/frontend/emulated_controller.h"
#include "hid_core/resources/npad/npad_types.h"
#include "hid_core/resources/npad/npad_vibration.h"
#include "hid_core/resources/vibration/n64_vibration_device.h"

TEST_CASE("N64 vibration forwards both start and stop", "[hid][n64_vibration]") {
    using Core::HID::DeviceIndex;
    using Core::HID::EmulatedController;
    using Core::HID::NpadIdType;
    using namespace Service::HID;

    EmulatedController controller{NpadIdType::Player1};
    controller.ReloadInput();
    IAbstractedPad pad{};
    pad.internal_flags.is_connected.Assign(1);
    pad.xcd_handle = &controller;
    NpadVibration handler;
    NpadN64VibrationDevice device;
    REQUIRE(device.Mount(pad, &handler).IsSuccess());
    REQUIRE(device.SendValueInBool(true).IsError());
    REQUIRE(device.Activate().IsSuccess());
    REQUIRE(device.SendValueInBool(true).IsSuccess());
    const auto started = controller.GetActualVibrationValue(DeviceIndex::Left);
    CHECK(started.low_amplitude == 1.0f);
    CHECK(started.high_amplitude == 1.0f);
    REQUIRE(device.SendValueInBool(false).IsSuccess());
    const auto stopped = controller.GetActualVibrationValue(DeviceIndex::Left);
    CHECK(stopped.low_amplitude == 0.0f);
    CHECK(stopped.high_amplitude == 0.0f);
    REQUIRE(device.Unmount().IsSuccess());
    REQUIRE(device.Deactivate().IsSuccess());
}
