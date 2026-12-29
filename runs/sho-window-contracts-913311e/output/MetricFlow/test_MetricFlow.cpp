#include "metric_contract.hpp"

#include <array>
#include <cstdint>
#include <limits>
#include <span>

// Synthetic integer-domain boundaries only; no client profile or provider.
int main() {
    using namespace whole::metric_contract;
    constexpr auto high = std::numeric_limits<std::int32_t>::max();
    constexpr std::array edges{
        Entry{Index::frame_x, 1073741503},
        Entry{Index::frame_y, high},
        Entry{Index::caption, 2147483167},
    };
    static_assert(inspect({}) == Shape::missing);
    static_assert(inspect(edges) == Shape::well_formed_only);
    static_assert(inspect(std::span{edges}.first<2>()) == Shape::wrong_count);
    auto changed = edges;
    ++changed[0].pixels;
    if (inspect(changed) != Shape::signed_extent) return 1;
    changed = edges;
    ++changed[2].pixels;
    if (inspect(changed) != Shape::signed_extent) return 2;
    changed = edges;
    changed[1].pixels = 0;
    if (inspect(changed) != Shape::nonpositive) return 3;
    changed[1].pixels = std::numeric_limits<std::int32_t>::min();
    if (inspect(changed) != Shape::nonpositive) return 4;
    changed[1] = edges[0];
    if (inspect(changed) != Shape::wrong_order) return 5;
    changed[1].index = static_cast<Index>(-1);
    if (inspect(changed) != Shape::wrong_order) return 6;
    changed = {edges[1], edges[0], edges[2]};
    if (inspect(changed) != Shape::wrong_order) return 7;
    const std::array extra{edges[0], edges[1], edges[2], edges[0]};
    if (inspect(extra) != Shape::wrong_count) return 8;
    return 0;
}
