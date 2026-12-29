#pragma once

#include <array>
#include <cstdint>
#include <limits>
#include <span>

namespace whole::metric_contract {

// Schema only. No profile instance, lookup, host input, call target or service.
// A caller must separately prove where a complete immutable snapshot came from
// and which client it belongs to. Shape cannot confer permission to consume it.
enum class Index : std::int32_t { frame_x = 32, frame_y = 33, caption = 4 };

struct Entry {
    Index index;
    std::int32_t pixels;
};

enum class Shape { missing, wrong_count, wrong_order, nonpositive, signed_extent, well_formed_only };

// Deliberately stricter than the guest. Zero is ambiguous, not a fallback;
// reject negative dimensions and signed overflow rather than wrap or clamp.
// The second return has no arithmetic consumer but the query is mandatory.
[[nodiscard]] constexpr Shape inspect(std::span<const Entry> ordered) noexcept {
    constexpr auto max = std::numeric_limits<std::int32_t>::max();
    constexpr std::array limits{
        Entry{Index::frame_x, (max - 640) / 2},
        Entry{Index::frame_y, max},
        Entry{Index::caption, max - 480},
    };
    if (ordered.empty()) return Shape::missing;
    if (ordered.size() != limits.size()) return Shape::wrong_count;
    for (std::size_t i = 0; i < limits.size(); ++i) {
        if (ordered[i].index != limits[i].index) return Shape::wrong_order;
        if (ordered[i].pixels <= 0) return Shape::nonpositive;
        if (ordered[i].pixels > limits[i].pixels) return Shape::signed_extent;
    }
    return Shape::well_formed_only;
}

} // namespace whole::metric_contract
