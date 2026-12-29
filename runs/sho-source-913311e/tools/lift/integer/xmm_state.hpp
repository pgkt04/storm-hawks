#pragma once

#include "pcode_runtime.hpp"

#include <array>

namespace pcode::integer {

inline constexpr unsigned xmm_count = 8, xmm_lanes = 4;
inline constexpr u8 xmm_low_lane = 1, xmm_all_lanes = (1u << xmm_lanes) - 1;

// Raw little-endian dwords, lane 0 is bits 31:0. A lane is only a value once
// its bit in known is set, so an unset register is never mistaken for zero.
struct XmmRegister {
    std::array<u32, xmm_lanes> lanes{};
    u8 known = 0;
};

using XmmFile = std::array<XmmRegister, xmm_count>;

}  // namespace pcode::integer
