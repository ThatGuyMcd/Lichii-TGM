// SPDX-FileCopyrightText: Copyright 2026 Lichii Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#include <memory>
#include <mutex>
#include <new>
#include <stdexcept>
#include <vector>

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>

#include "video_core/renderer_vulkan/vk_pipeline_maintenance.h"

namespace {

struct SparePool {
    bool fail_releasing{};
    bool released{};

    void ReleaseContents() {
        if (fail_releasing) {
            throw std::bad_alloc{};
        }
        released = true;
    }
};

template <typename T>
struct DeniedAllocator {
    using value_type = T;
    T* allocate(size_t) {
        throw std::bad_alloc{};
    }
    void deallocate(T*, size_t) {}
};

} // namespace

TEST_CASE("Optional shader pool reuse discards a pool after an allocation failure",
          "[vulkan_pipeline_maintenance]") {
    std::mutex mutex;
    std::vector<std::shared_ptr<SparePool>> spares;
    auto rejected = std::make_shared<SparePool>(SparePool{.fail_releasing = true});
    const std::weak_ptr<SparePool> rejected_owner = rejected;
    Vulkan::ReturnReusableShaderPools(std::move(rejected), mutex, spares);
    CHECK(rejected_owner.expired());
    CHECK(spares.empty());

    std::vector<std::shared_ptr<SparePool>, DeniedAllocator<std::shared_ptr<SparePool>>> denied;
    auto unable_to_store = std::make_shared<SparePool>();
    const std::weak_ptr<SparePool> denied_owner = unable_to_store;
    Vulkan::ReturnReusableShaderPools(std::move(unable_to_store), mutex, denied);
    CHECK(denied_owner.expired());
    CHECK(denied.empty());

    for (int index = 0; index < 5; ++index) {
        Vulkan::ReturnReusableShaderPools(std::make_shared<SparePool>(), mutex, spares);
    }
    REQUIRE(spares.size() == 4);
    CHECK(spares.back()->released);
}

TEST_CASE("A report allocation failure preserves a pipeline exception",
          "[vulkan_pipeline_maintenance]") {
    int reports = 0;
    {
        const auto report = Vulkan::MakeRuntimePipelineReportGuard([&] { ++reports; });
        CHECK(reports == 0);
    }
    CHECK(reports == 1);

    const auto build = [&] {
        const auto report = Vulkan::MakeRuntimePipelineReportGuard([&] {
            ++reports;
            throw std::bad_alloc{};
        });
        throw std::runtime_error{"pipeline build failed"};
    };
    CHECK_THROWS_WITH(build(), "pipeline build failed");
    CHECK(reports == 2);
}
