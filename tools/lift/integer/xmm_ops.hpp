#pragma once

#include "integer/machine.hpp"
#include "xmm_state.hpp"

namespace pcode::integer {

// Bit transfers only: no host floating point, MXCSR input or exception flags.
inline constexpr XmmRegister xmm_zero{{}, xmm_all_lanes};

// MOVSS xmm, m32 clears bits 127:32.
[[nodiscard]] constexpr XmmRegister xmm_load_scalar(u32 bits) noexcept {
    return {{{bits, 0, 0, 0}}, xmm_all_lanes};
}

// MOVSS xmm, xmm keeps the destination's bits 127:32.
[[nodiscard]] constexpr XmmRegister xmm_merge_scalar(XmmRegister to, const XmmRegister& from) noexcept {
    to.lanes[0] = from.lanes[0];
    to.known = static_cast<u8>((to.known & ~xmm_low_lane) | (from.known & xmm_low_lane));
    return to;
}

// Distinct registers only; the lowering emits xmm_zero when they are the same.
[[nodiscard]] constexpr XmmRegister xmm_xor(XmmRegister to, const XmmRegister& from) noexcept {
    for (unsigned i = 0; i < xmm_lanes; ++i) to.lanes[i] ^= from.lanes[i];
    to.known &= from.known;
    return to;
}

// A scalar numeric consumer requires the low lane, independent of upper-lane validity.
[[nodiscard]] inline u32 xmm_scalar(const XmmRegister& from, u32 pc) {
    if (!(from.known & xmm_low_lane)) throw Fault{Stop::unsupported, pc};
    return from.lanes[0];
}

}  // namespace pcode::integer
