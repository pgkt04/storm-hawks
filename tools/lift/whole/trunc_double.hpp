// Legacy F2 0F 2C /r, memory form in a 32-bit guest. Raw binary64 bits only.
#pragma once

#include "float_convert.hpp"

namespace whole::sse32 {
namespace convert_detail {

[[nodiscard]] constexpr Status truncate_binary64(Word raw, Result& out) noexcept {
    constexpr Word sign = Word{1} << 63, hidden = Word{1} << 52;
    constexpr unsigned bias = 1023;
    const Word magnitude = raw & ~sign;
    const unsigned exponent = static_cast<unsigned>(magnitude >> 52);
    if (exponent == 0x7ff) return refused_nonfinite;
    if (exponent < bias) {
        // CVTT reports precision, not denormal operand. DAZ is not admitted.
        out = {0, magnitude ? precision_exception : 0u};
        return Status::ok;
    }
    if (exponent <= bias + 31) {
        // The shift is in [21,52], so the truncated magnitude fits a u32.
        // Test *after* truncation: -(2^31 + fraction) can still give INT_MIN.
        const unsigned shift = bias + 52 - exponent;
        const Word significand = hidden | (magnitude & (hidden - 1));
        const u32 integer = static_cast<u32>(significand >> shift);
        const bool negative = (raw & sign) != 0;
        if (integer <= (negative ? 0x80000000u : 0x7fffffffu)) {
            const bool fractional = (Word{integer} << shift) != significand;
            out = {negative ? 0u - integer : integer, fractional ? precision_exception : 0u};
            return Status::ok;
        }
    }
    // Finite invalid conversion: integer indefinite, IE only. As for CVTTSS2SI,
    // next_csr refuses unmasked delivery, including an already sticky IE.
    out = {0x80000000u, 1u};
    return Status::ok;
}

}  // namespace convert_detail

inline void cvttsd2si_mem(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                         unsigned dst, pcode::integer::Word ea) {
    using namespace pcode::integer;
    if (dst % 4) throw Fault{Stop::unsupported, pc};
    Result result;
    const auto status = convert_detail::truncate_binary64(s.load(ea, 8), result);
    if (status != pcode::Status::ok) throw Fault{Stop::unsupported, pc, status};
    const auto next = convert_detail::next_csr(m, pc, result.exceptions);
    s.put(dst, 4, result.bits);
    s.retire();  // commit the full GPR definition before publishing sticky flags
    *m.mxcsr = next;
}

}  // namespace whole::sse32
