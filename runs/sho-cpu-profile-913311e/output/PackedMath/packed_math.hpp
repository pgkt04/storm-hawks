#pragma once

#include "compare_service.hpp"  // ordered binary32 bit keys
#include "float_convert.hpp"    // sse32::compute and the checked MXCSR update

#include <bit>

namespace whole::packed_math {

enum class Op { add, sub, mul, min, max };

namespace detail {
using pcode::Status;
using pcode::u32;
using namespace pcode::integer;
using Lanes = decltype(XmmRegister::lanes);

[[nodiscard]] constexpr Status lane(Op op, u32 left, u32 right, sse32::Result& result) noexcept {
    switch (op) {
    case Op::add: return sse32::compute(sse32::Op::add, left, right, result);
    case Op::sub: return sse32::compute(sse32::Op::sub, left, right, result);
    case Op::mul: return sse32::compute(sse32::Op::mul, left, right, result);
    case Op::min:
    case Op::max: {
        // Same input domain as checked arithmetic. No NaN forwarding or
        // denormal-operand exception is inferred for the packed userops.
        using namespace sse32::scalar32_detail;
        const u32 a = magnitude(left), b = magnitude(right);
        if (a >= infinity || b >= infinity) return sse32::refused_nonfinite;
        if ((a && a < hidden_bit) || (b && b < hidden_bit)) return sse32::refused_subnormal;

        // Legacy MINPS/MAXPS select the second operand on equality, including
        // mixed-sign zero pairs. order_key alone distinguishes -0 from +0.
        const u32 ka = cmp32::detail::order_key(left), kb = cmp32::detail::order_key(right);
        const bool keep_left = (a | b) != 0 && (op == Op::min ? ka < kb : ka > kb);
        result = {keep_left ? left : right, 0u};
        return Status::ok;
    }
    }
    return sse32::refused_operation;
}

[[nodiscard]] inline const Lanes& read(const Machine& m, unsigned reg, u32 pc) {
    if (reg >= xmm_count || m.xmm[reg].known != xmm_all_lanes) throw Fault{Stop::unsupported, pc};
    return m.xmm[reg].lanes;
}

inline void apply(Machine& m, Step& s, u32 pc, Op op, unsigned dst, const Lanes& right) {
    const Lanes& left = read(m, dst, pc);
    Lanes next;
    u32 raised = 0;
    for (unsigned i = 0; i < xmm_lanes; ++i) {
        sse32::Result result;
        if (const auto status = lane(op, left[i], right[i], result); status != Status::ok)
            throw Fault{Stop::unsupported, pc, status};
        next[i] = result.bits;
        raised |= result.exceptions;
    }
    const u32 csr = sse32::convert_detail::next_csr(m, pc, raised);
    s.retire();  // last fallible action; also safe when the two registers alias
    m.xmm[dst].lanes = next;  // all four validity bits already set
    *m.mxcsr = csr;
}
}  // namespace detail

inline void reg(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                Op op, unsigned dst, unsigned src) {
    detail::apply(m, s, pc, op, dst, detail::read(m, src, pc));
}

inline void mem(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                Op op, unsigned dst, pcode::integer::Word ea) {
    // Legacy packed arithmetic has an aligned m128 operand, unlike MOVUPS.
    // Out-of-range addresses are reported by Step::load, never truncated.
    if (ea <= UINT32_MAX && ea % 16 != 0)
        throw pcode::integer::Fault{pcode::integer::Stop::memory, pc, pcode::GuestMemory::bad_alignment};
    pcode::GuestMemory::Bytes16 bytes;
    s.load(ea, bytes);
    detail::apply(m, s, pc, op, dst, std::bit_cast<detail::Lanes>(bytes));
}

}  // namespace whole::packed_math
