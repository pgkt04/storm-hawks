// Legacy F3 0F 2A /r and F3 0F 2C /r in a 32-bit guest. Raw dwords only.
#pragma once

#include "integer/xmm_ops.hpp"
#include "scalar32.hpp"

namespace whole::sse32 {
namespace convert_detail {
using pcode::Status;
using pcode::u32;
using namespace pcode::integer;

// The magnitude of INT_MIN is representable in unsigned arithmetic. Scale
// exactly so even 1 has a leading bit at 24, as required by finish(). Its
// highest possible position is 55; biased exponents are in [127,158].
[[nodiscard]] constexpr Status from_integer(u32 raw, Result& out) noexcept {
    const u32 sign = raw & scalar32_detail::sign_bit;
    if (!raw) {
        out = {0, 0};
        return Status::ok;
    }
    const u32 magnitude = sign ? 0u - raw : raw;
    return scalar32_detail::finish(sign, Word{magnitude} << 24, 127 - 24, out);
}

// CVTT truncates toward zero. It reports invalid or precision, not a
// denormal-operand exception. With DAZ off even the smallest nonzero
// subnormal discards a fraction. Nonfinite inputs are outside this subset.
[[nodiscard]] constexpr Status to_integer(u32 raw, Result& out) noexcept {
    const u32 magnitude = scalar32_detail::magnitude(raw);
    if (magnitude >= scalar32_detail::infinity) return refused_nonfinite;
    constexpr u32 limit = 0x4f000000u;  // binary32 +2^31
    constexpr u32 indefinite = 0x80000000u, invalid = 1u;
    if (magnitude >= limit) {
        // No binary32 lies strictly between INT_MAX and +2^31. Negative
        // 2^31 is valid and has the same result bits, but does not raise IE.
        out = {indefinite, raw == (limit | scalar32_detail::sign_bit) ? 0u : invalid};
        return Status::ok;
    }
    if (magnitude < 0x3f800000u) {
        out = {0, magnitude ? precision_exception : 0u};
        return Status::ok;
    }
    // 1 <= |x| < 2^31: exact magnitude = significand * 2^shift,
    // shift in [-23,7]. Neither branch loses an integer bit.
    const u32 sig = static_cast<u32>(scalar32_detail::significand(raw));
    const int shift = scalar32_detail::exponent(raw) - 127 - 23;
    const u32 whole = shift < 0 ? sig >> -shift : sig << shift;
    const bool fraction = shift < 0 && (whole << -shift) != sig;
    out = {raw & scalar32_detail::sign_bit ? 0u - whole : whole, fraction ? precision_exception : 0u};
    return Status::ok;
}

[[nodiscard]] inline u32 next_csr(const Machine& m, u32 pc, u32 raised) {
    // Same thread profile as scalar_service: nearest/even, no DAZ/FTZ,
    // no reserved bits. Check this instruction's exceptions, not the delta
    // against prior sticky flags. Unmasked delivery is not modeled.
    constexpr u32 flags = 0x3fu, masks = flags << 7;
    if (!m.mxcsr) throw Fault{Stop::unsupported, pc};
    const u32 csr = *m.mxcsr;
    if ((csr & ~(flags | masks)) || (raised & ~(csr >> 7))) throw Fault{Stop::unsupported, pc};
    return csr | raised;
}

inline void write_xmm(Machine& m, Step& s, u32 pc, unsigned dst, u32 src) {
    if (dst >= xmm_count) throw Fault{Stop::unsupported, pc};
    Result result;
    if (const auto status = from_integer(src, result); status != Status::ok)
        throw Fault{Stop::unsupported, pc, status};
    const u32 next = next_csr(m, pc, result.exceptions);
    s.retire();  // last fallible action; no old destination lane is an input
    m.xmm[dst].lanes[0] = result.bits;
    m.xmm[dst].known |= xmm_low_lane;
    *m.mxcsr = next;
}

inline void write_gpr(Machine& m, Step& s, u32 pc, unsigned dst, u32 src) {
    if (dst % 4) throw Fault{Stop::unsupported, pc};
    Result result;
    if (const auto status = to_integer(src, result); status != Status::ok)
        throw Fault{Stop::unsupported, pc, status};
    const u32 next = next_csr(m, pc, result.exceptions);
    s.put(dst, 4, result.bits);  // checked and staged, including any opaque kill
    s.retire();
    *m.mxcsr = next;
}
}  // namespace convert_detail

// XMM operands are register numbers; GPR operands are byte offsets in Step.
inline void cvtsi2ss_reg(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                        unsigned dst, unsigned src) {
    using namespace pcode::integer;
    if (src % 4) throw Fault{Stop::unsupported, pc};
    convert_detail::write_xmm(m, s, pc, dst, pcode::u32(s.reg(src, 4)));
}

inline void cvtsi2ss_mem(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                        unsigned dst, pcode::integer::Word ea) {
    convert_detail::write_xmm(m, s, pc, dst, pcode::u32(s.load(ea, 4)));
}

inline void cvttss2si_reg(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                         unsigned dst, unsigned src) {
    using namespace pcode::integer;
    if (src >= xmm_count) throw Fault{Stop::unsupported, pc};
    convert_detail::write_gpr(m, s, pc, dst, xmm_scalar(m.xmm[src], pc));
}

inline void cvttss2si_mem(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                         unsigned dst, pcode::integer::Word ea) {
    convert_detail::write_gpr(m, s, pc, dst, pcode::u32(s.load(ea, 4)));
}

}  // namespace whole::sse32
