// SPDX-FileCopyrightText: Copyright 2026 Lichii Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <memory>
#include <mutex>
#include <new>
#include <utility>
#include <vector>

#include "common/scope_exit.h"

namespace Vulkan {

template <typename Pools, typename Allocator>
void ReturnReusableShaderPools(std::shared_ptr<Pools> pools, std::mutex& mutex,
                               std::vector<std::shared_ptr<Pools>, Allocator>& spares) try {
    pools->ReleaseContents();
    std::scoped_lock lock{mutex};
    if (spares.size() < 4) {
        spares.push_back(std::move(pools));
    }
} catch (const std::bad_alloc&) {
    // Reusing the pools is optional. Destroy a pool whose reset could not finish.
}

template <typename Report>
[[nodiscard]] auto MakeRuntimePipelineReportGuard(Report report) {
    return detail::MakeScopeGuard([report = std::move(report)] {
        try {
            report();
        } catch (const std::bad_alloc&) {
            // A diagnostic can be dropped without affecting the pipeline.
        }
    });
}

} // namespace Vulkan
