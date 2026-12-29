#pragma once

#include "integer/xmm_ops.hpp"
#include "scalar32.hpp"

namespace whole::sse32 {

namespace service_detail {

// A legacy scalar operation reads and overwrites the same low lane. No other
// lane is consumed or defined. The caller supplies this instruction's Step.
inline void apply(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                  Op op, unsigned dst, pcode::u32 rhs) {
    using namespace pcode::integer;
    using pcode::u32;
    constexpr u32 flags = 0x3fu, masks = flags << 7;
    if (dst >= xmm_count || !m.mxcsr) throw Fault{Stop::unsupported, pc};
    const u32 csr = *m.mxcsr;
    // Only nearest-even, gradual underflow, no DAZ, and no reserved bits.
    if (csr & ~(flags | masks)) throw Fault{Stop::unsupported, pc};

    auto& target = m.xmm[dst];
    const u32 lhs = xmm_scalar(target, pc);
    Result result;
    if (const auto status = compute(op, lhs, rhs, result); status != pcode::Status::ok)
        throw Fault{Stop::unsupported, pc, status};

    // Test this operation's entire report, even flags that were already set.
    // Conversely an old sticky bit alone does not cause a SIMD exception.
    if (result.exceptions & ~(csr >> 7)) throw Fault{Stop::unsupported, pc};
    const u32 next = csr | result.exceptions;
    s.retire();  // last fallible action
    target.lanes[0] = result.bits;  // low validity was required on input
    *m.mxcsr = next;
}

}  // namespace service_detail

inline void reg(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                Op op, unsigned dst, unsigned src) {
    using namespace pcode::integer;
    if (src >= xmm_count) throw Fault{Stop::unsupported, pc};
    service_detail::apply(m, s, pc, op, dst, xmm_scalar(m.xmm[src], pc));
}

inline void mem(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                Op op, unsigned dst, pcode::integer::Word ea) {
    service_detail::apply(m, s, pc, op, dst, pcode::u32(s.load(ea, 4)));
}

}  // namespace whole::sse32
