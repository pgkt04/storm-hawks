#pragma once

#include "integer/xmm_ops.hpp"

namespace whole::cmp32 {

enum class Op { comiss, ucomiss };

namespace detail {
using pcode::u32;
using namespace pcode::integer;

// A monotone key for ordered binary32 values, with -0 immediately below +0.
// The architectural equality test handles that pair before testing the keys.
inline constexpr u32 order_key(u32 bits) noexcept {
    constexpr u32 sign = 0x80000000u;
    return bits & sign ? ~bits : bits | sign;
}

inline void apply(Machine& m, Step& s, u32 pc, Op op, unsigned lhs, u32 b) {
    if (lhs >= xmm_count || !m.mxcsr || (op != Op::comiss && op != Op::ucomiss))
        throw Fault{Stop::unsupported, pc};
    constexpr u32 flags = 0x3fu, masks = flags << 7;
    const u32 csr = *m.mxcsr;
    // Same checked thread profile as scalar_service.hpp. No implicit reset,
    // DAZ, nondefault RC, FTZ, or reserved control bits.
    if (csr & ~(flags | masks)) throw Fault{Stop::unsupported, pc};

    const u32 a = xmm_scalar(m.xmm[lhs], pc);
    constexpr u32 magnitude = 0x7fffffffu, inf = 0x7f800000u, quiet = 0x00400000u;
    constexpr u32 min_normal = 0x00800000u;
    const u32 ma = a & magnitude, mb = b & magnitude;
    const bool nan_a = ma > inf, nan_b = mb > inf;
    const bool unordered = nan_a || nan_b;
    const bool denormal = (ma != 0 && ma < min_normal) || (mb != 0 && mb < min_normal);
    // Do not infer precedence between NaN handling and denormal detection.
    if (unordered && denormal) throw Fault{Stop::unsupported, pc};
    const bool invalid = unordered && (op == Op::comiss || (nan_a && !(a & quiet)) || (nan_b && !(b & quiet)));
    constexpr u32 ie = 1, de = 2;
    const u32 raised = (invalid ? ie : 0u) | (denormal ? de : 0u);
    // A newly raised, unmasked condition takes the offline stop path even if
    // already sticky. There is no model of SIMD exception delivery here.
    if (raised & ~(csr >> 7)) throw Fault{Stop::unsupported, pc};

    const bool equal = a == b || (ma | mb) == 0;
    s.set_flag(0x200, unordered || (!equal && order_key(a) < order_key(b)));  // CF
    s.set_flag(0x202, unordered);                                             // PF
    s.set_flag(0x206, unordered || equal);                                    // ZF
    s.set_flag(0x20b, 0);  // OF
    s.set_flag(0x204, 0);  // AF
    s.set_flag(0x207, 0);  // SF
    s.retire();  // commits the six flags, last fallible action
    *m.mxcsr = csr | raised;
}
}  // namespace detail

inline void reg(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                Op op, unsigned lhs, unsigned rhs) {
    using namespace pcode::integer;
    if (rhs >= xmm_count) throw Fault{Stop::unsupported, pc};
    detail::apply(m, s, pc, op, lhs, xmm_scalar(m.xmm[rhs], pc));
}

inline void mem(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                Op op, unsigned lhs, pcode::integer::Word ea) {
    detail::apply(m, s, pc, op, lhs, pcode::u32(s.load(ea, 4)));
}

}  // namespace whole::cmp32
