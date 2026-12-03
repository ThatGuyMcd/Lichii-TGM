// SPDX-License-Identifier: GPL-3.0-or-later

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <new>
#include <numeric>
#include <span>
#include <utility>
#include <vector>
#include <catch2/catch_test_macros.hpp>

namespace {
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using DAddr = u64;
using ImageId = size_t;
using Range = std::pair<u64, u64>;
using LevelRect = size_t;
using BufferImageCopy = size_t;

namespace ImageFlagBits {
constexpr u32 CpuModified = 1, GpuModified = 2, Tracked = 4, SparseTiles = 8, SparseLayers = 16,
              UnwrittenSparse = 32, Remapped = 64;
}
using namespace ImageFlagBits;

bool True(u32 flags) { return flags != 0; }
bool False(u32 flags) { return flags == 0; }

namespace Tegra {
std::vector<Range> discovered;
std::vector<Range> Nx2SparseDataRanges(u64, size_t) { return discovered; }
void Nx2SparseMarkWritten(u64, size_t) {}
}
namespace VideoCommon {
namespace Nx2Profile {
enum class Zone { TextureUpload };
struct Scope {
    explicit Scope(Zone) {}
};
}
namespace Nx2FastDraw {
enum class Reason { Invalidation };
void Break(Reason) {}
}
}

struct Info {
    struct { size_t layers = 1; } resources;
};

struct Image {
    Info info;
    u32 flags = SparseTiles | CpuModified;
    u64 gpu_addr{};
    DAddr cpu_addr{};
    size_t guest_size_bytes = 128;
    size_t lru_index{};
    std::vector<Range> dirty_ranges;
    std::vector<int> aliased_images, image_view_ids;
    std::array<int, 2> host{};
    size_t tile_binds{}, full_binds{};
    bool reject_tile{};
    bool shares_zero{};
    bool BindTiles(std::span<const LevelRect>) {
        ++tile_binds;
        return !std::exchange(reject_tile, false);
    }
    bool BackTilesWhole() {
        ++full_binds;
        shares_zero = false;
        host.fill(0);
        return true;
    }
    bool SparseTilesShareZeroBlock() const { return shares_zero; }
    u32 SparseTileWidth() const { return 1; }
    u32 SparseTileHeight() const { return 1; }
    u32 SparseTailLevel() const { return 1; }
    void BindLayers() {}
    void UploadMemory(std::span<const int> staging, std::span<const BufferImageCopy> copies) {
        for (size_t index = 0; index < copies.size(); ++index) {
            host[copies[index]] = staging[index];
        }
    }
};

std::vector<LevelRect> SparseTileRects(Info, std::span<const Range> ranges, u32, u32, u32) {
    std::vector<LevelRect> rects;
    for (const auto& [offset, size] : ranges) {
        if (size > 0) {
            rects.push_back(static_cast<size_t>(offset / 64));
        }
    }
    return rects;
}
size_t UnswizzledRectsBytes(Info, std::span<const LevelRect> rects) {
    return rects.size() * sizeof(int);
}
std::vector<BufferImageCopy> UnswizzleImageRects(const std::array<int, 2>& guest, u64, Info,
                                               std::span<const LevelRect> rects,
                                               std::span<int> staging) {
    for (size_t index = 0; index < rects.size(); ++index) {
        staging[index] = guest[rects[index]];
    }
    return {rects.begin(), rects.end()};
}

struct Runtime {
    size_t transitions{}, barriers{};
    bool reject_staging{};
    std::array<int, 2> scratch{};
    void TransitionImageLayout(Image&) { ++transitions; }
    struct Staging {
        std::span<int> mapped_span;
        operator std::span<const int>() const { return mapped_span; }
    };
    Staging UploadStagingBuffer(size_t bytes) {
        if (std::exchange(reject_staging, false)) {
            throw std::bad_alloc{};
        }
        return {std::span{scratch}.first(bytes / sizeof(int))};
    }
    void InsertUploadMemoryBarrier() { ++barriers; }
};

struct Fixture {
    std::array<int, 2> guest{31, 71};
    std::array<int, 2>* gpu_memory = &guest;
    std::array<Image, 1> slot_images{};
    Runtime runtime;
    size_t images_uploaded{}, uploaded_bytes{}, frame_tick{};
    std::vector<ImageId>* prepare_log = nullptr;
    bool prepare_log_dry{};
    struct { void Touch(size_t, size_t) {} } lru_cache;
    struct Table { void Invalidate() {} };
    struct Channel { Table graphics_image_table, compute_image_table; };
    std::vector<size_t> active_channel_ids;
    std::array<Channel, 1> channel_storage;
    void TrackImage(Image& image, ImageId) { image.flags |= Tracked; }
    void MarkModification(Image& image) { image.flags |= GpuModified; }
    void RefreshSparseLayers(Image&) {}
    void SynchronizeAliases(ImageId) {}
    void RemoveImageViewReferences(const std::vector<int>&) {}
    void BindSparseLayers(Image&, const std::vector<u32>&) {}
    bool BindSparseTiles(Image& image, std::span<const LevelRect> rects) {
        return image.BindTiles(rects);
    }
    bool BackSparseTilesWhole(Image& image) { return image.BackTilesWhole(); }

#define LOG_INFO(...)
#define LOG_ERROR(...)
#define LOG_WARNING(...)
#include "sparse_tile_refresh.inc"
#undef LOG_INFO
#undef LOG_ERROR
#undef LOG_WARNING
};
}

TEST_CASE("A refused sparse tile bind preserves written ranges until the next upload",
          "[sparse_tile_refresh]") {
    Fixture fixture;
    auto& image = fixture.slot_images.front();
    image.dirty_ranges = {{64, 1}};
    Tegra::discovered = {{0, 1}, {64, 1}};
    image.reject_tile = true;
    fixture.PrepareImage(0, false, false);
    REQUIRE(image.dirty_ranges == std::vector<Range>{{64, 1}});
    REQUIRE(True(image.flags & CpuModified));
    REQUIRE(fixture.runtime.transitions == 1);
    REQUIRE(fixture.images_uploaded == 0);
    SECTION("The next read retries only the saved range") {
        fixture.PrepareImage(0, false, false);
        REQUIRE(image.host == std::array<int, 2>{0, 71});
    }
    SECTION("Another guest write joins the saved range") {
        fixture.MarkRangeWritten(image, image.cpu_addr, 1);
        REQUIRE(image.dirty_ranges == std::vector<Range>{{64, 1}, {0, 1}});
        fixture.PrepareImage(0, false, false);
        REQUIRE(image.host == fixture.guest);
    }
    REQUIRE(image.tile_binds == 2);
    REQUIRE(image.dirty_ranges.empty());
    REQUIRE(False(image.flags & CpuModified));
    REQUIRE(fixture.runtime.barriers == 1);
}

TEST_CASE("Sparse tile staging allocation failure keeps dirty data queued", "[sparse_tile_refresh]") {
    Fixture fixture;
    auto& image = fixture.slot_images.front();
    image.dirty_ranges = {{64, 1}};
    fixture.runtime.reject_staging = true;
    REQUIRE_THROWS_AS(fixture.PrepareImage(0, false, false), std::bad_alloc);
    REQUIRE(image.dirty_ranges == std::vector<Range>{{64, 1}});
    REQUIRE(True(image.flags & CpuModified));
    REQUIRE(fixture.images_uploaded == 0);
    fixture.PrepareImage(0, false, false);
    REQUIRE(image.host == std::array<int, 2>{0, 71});
    REQUIRE(fixture.uploaded_bytes == sizeof(int));
}

TEST_CASE("Reloading sparse backing before a GPU write consumes the pending upload",
          "[sparse_tile_refresh]") {
    Fixture fixture;
    auto& image = fixture.slot_images.front();
    image.dirty_ranges = {{64, 1}};
    image.reject_tile = true;
    image.shares_zero = true;
    Tegra::discovered = {{0, 1}, {64, 1}};
    fixture.PrepareImage(0, true, false);
    REQUIRE(image.host == fixture.guest);
    REQUIRE(image.full_binds == 1);
    REQUIRE(image.tile_binds == 2);
    REQUIRE(fixture.images_uploaded == 1);
    REQUIRE(image.dirty_ranges.empty());
    CHECK(False(image.flags & CpuModified));
    REQUIRE(True(image.flags & GpuModified));
    image.host[0] = 113;
    fixture.PrepareImage(0, false, false);
    REQUIRE(image.host == std::array<int, 2>{113, 71});
    REQUIRE(image.tile_binds == 2);
    REQUIRE(fixture.images_uploaded == 1);
}

TEST_CASE("Failed staging after rebinding a clean sparse image requests a full reload",
          "[sparse_tile_refresh]") {
    Fixture fixture;
    auto& image = fixture.slot_images.front();
    image.flags &= ~CpuModified;
    image.shares_zero = true;
    Tegra::discovered = {{0, 1}, {64, 1}};
    fixture.runtime.reject_staging = true;
    REQUIRE_THROWS_AS(fixture.PrepareImage(0, true, false), std::bad_alloc);
    REQUIRE(image.full_binds == 1);
    REQUIRE(image.dirty_ranges.empty());
    REQUIRE(True(image.flags & CpuModified));
    fixture.PrepareImage(0, false, false);
    REQUIRE(image.host == fixture.guest);
    REQUIRE(fixture.images_uploaded == 1);
}

TEST_CASE("A sparse image without mapped data only transitions", "[sparse_tile_refresh]") {
    Fixture fixture;
    auto& image = fixture.slot_images.front();
    Tegra::discovered.clear();
    fixture.PrepareImage(0, false, false);
    REQUIRE(fixture.runtime.transitions == 1);
    REQUIRE(image.tile_binds == 0);
    REQUIRE(fixture.images_uploaded == 0);
    REQUIRE(False(image.flags & CpuModified));
}
