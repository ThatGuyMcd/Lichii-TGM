// SPDX-License-Identifier: GPL-3.0-or-later

#include <memory>
#include <new>
#include <utility>
#include <vector>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include "video_core/renderer_vulkan/vk_frame_dump_readback.h"

TEST_CASE("Frame readback ownership follows the scheduler insertion boundary",
          "[frame_dump_readback_ownership]") {
    const bool report_fails = GENERATE(false, true);
    const bool was_inserted = GENERATE(false, true);
    CAPTURE(report_fails, was_inserted);

    auto buffer = std::make_shared<int>(42);
    const std::weak_ptr<int> owner = buffer;
    std::vector<std::shared_ptr<int>> readbacks;
    size_t pending = 32;
    size_t total = 128;
    const auto submit = [&] {
        return Vulkan::RecordFrameDumpReadback(
            readbacks, std::move(buffer), 64, pending, total, [&](bool& recorded) {
                CHECK_FALSE(owner.expired());
                recorded = was_inserted;
                if (report_fails) {
                    throw std::bad_alloc{};
                }
            });
    };
    if (report_fails) {
        CHECK_THROWS_AS(submit(), std::bad_alloc);
    } else {
        CHECK(submit() == was_inserted);
    }
    CHECK(owner.expired() == !was_inserted);
    CHECK(readbacks.size() == static_cast<size_t>(was_inserted));
    CHECK(pending == (was_inserted ? 96 : 32));
    CHECK(total == (was_inserted ? 192 : 128));
}
