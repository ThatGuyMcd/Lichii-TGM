// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <cstddef>
#include <new>
#include <utility>
#include <vector>

#include "common/scope_exit.h"

namespace Vulkan {

template <typename Readback, typename Allocator, typename Record>
bool RecordFrameDumpReadback(std::vector<Readback, Allocator>& readbacks, Readback readback,
                             size_t size, size_t& pending, size_t& total, Record&& record) {
    try {
        readbacks.push_back(std::move(readback));
    } catch (const std::bad_alloc&) {
        return false;
    }

    bool recorded = false;
    SCOPE_EXIT {
        if (recorded) {
            pending += size;
            total += size;
        } else {
            readbacks.pop_back();
        }
    };
    std::forward<Record>(record)(recorded);
    return recorded;
}

} // namespace Vulkan
