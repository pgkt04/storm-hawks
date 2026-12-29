#pragma once

#include "integer/machine.hpp"

#include <bit>
#include <initializer_list>

namespace whole {

// The caller computes the wrapped EA from checked GPRs and retires the Step.
// Guest RAM is single-owner with no read side effects: all loop loads of this
// invariant dword are the same checked access. Do not expose the exporter's
// concrete counter as a defined destination when the source is zero.
template<unsigned dst>
    requires(dst < 32 && dst % 4 == 0)
void bsr_mem32(pcode::integer::Step& s, pcode::integer::Word ea) {
    const auto bits = static_cast<pcode::u32>(s.load(ea, 4));
    if (bits) s.put(dst, 4, std::bit_width(bits) - 1u);
    else s.invalidate_gpr32<dst>();

    s.set_flag(0x206, bits == 0); // ZF is the only defined arithmetic flag.
    for (const unsigned f : {0x200u, 0x202u, 0x204u, 0x207u, 0x20bu}) s.invalidate(f);
}

// Capture both numeric definitions before overwriting either one. This is
// register data movement even for ESP, not a shadow-stack transition.
template<unsigned lhs, unsigned rhs>
    requires(lhs < 32 && lhs % 4 == 0 && rhs < 32 && rhs % 4 == 0)
void xchg_reg32(pcode::integer::Step& s) {
    if constexpr (lhs == rhs) {
        (void)s.reg(lhs, 4); // Same register is still a checked input.
    } else {
        const auto left = s.reg(lhs, 4);
        const auto right = s.reg(rhs, 4);
        s.put(lhs, 4, right);
        s.put(rhs, 4, left);
    }
}

} // namespace whole
