// Integer-only binary32 arithmetic for legacy ADDSS/SUBSS/MULSS/DIVSS.
#pragma once

#include "pcode_runtime.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace whole::sse32 {

enum class Op { add, sub, mul, div };

// exceptions holds only the MXCSR sticky flags raised by this operation.
struct Result { pcode::u32 bits, exceptions; };

inline constexpr pcode::u32 precision_exception = 0x20;  // MXCSR.PE

inline constexpr auto refused_nonfinite = static_cast<pcode::Status>(0x280);
inline constexpr auto refused_subnormal = static_cast<pcode::Status>(0x281);
inline constexpr auto refused_tiny = static_cast<pcode::Status>(0x282);
inline constexpr auto refused_overflow = static_cast<pcode::Status>(0x283);
inline constexpr auto refused_operation = static_cast<pcode::Status>(0x284);
// Denial, not an IEEE flag: neither nonzero/zero nor zero/zero is supported.
inline constexpr auto refused_zero_divisor = static_cast<pcode::Status>(0x285);

namespace scalar32_detail {

using pcode::Status;
using pcode::u32;
using Word = std::uint64_t;

inline constexpr u32 sign_bit = 0x80000000u, infinity = 0x7f800000u, hidden_bit = 0x00800000u;

[[nodiscard]] constexpr u32 magnitude(u32 bits) noexcept { return bits & ~sign_bit; }
[[nodiscard]] constexpr int exponent(u32 bits) noexcept {
    return static_cast<int>((bits >> 23) & 0xffu);
}
[[nodiscard]] constexpr Word significand(u32 bits) noexcept {
    return (bits & (hidden_bit - 1)) | hidden_bit;
}

// The only rounding step. extended >= 2^24, and a leading one at bit b means
// a biased exponent of b + bias. Bits below the guard may include sticky.
[[nodiscard]] constexpr Status finish(u32 sign, Word extended, int bias, Result& result) noexcept {
    const int top = 63 - std::countl_zero(extended);
    const int shift = top - 23;
    const Word half = Word{1} << (shift - 1);
    const Word tail = extended & (2 * half - 1);
    u32 rounded = static_cast<u32>(extended >> shift);
    if (tail > half || (tail == half && (rounded & 1u) != 0)) ++rounded;
    // SSE detects tininess after rounding with an unbounded exponent, so a
    // carry up to the smallest normal is an ordinary inexact result.
    const int biased = top + bias + static_cast<int>(rounded >> 24);
    if (biased < 1) return refused_tiny;
    if (biased > 254) return refused_overflow;
    result = {sign | (static_cast<u32>(biased) << 23) | (rounded & (hidden_bit - 1)),
              tail != 0 ? precision_exception : 0u};
    return Status::ok;
}

[[nodiscard]] constexpr Status sum(u32 a, u32 b, Result& result) noexcept {
    if (magnitude(a) < magnitude(b)) std::swap(a, b);
    if (magnitude(b) == 0) {
        result = {magnitude(a) == 0 ? a & b : a, 0u};  // -0 only from two -0
        return Status::ok;
    }
    const bool opposite = ((a ^ b) & sign_bit) != 0;
    if (opposite && magnitude(a) == magnitude(b)) {
        result = {0u, 0u};
        return Status::ok;
    }
    // 32 extra low bits align b exactly for gaps up to 32. Beyond that b is
    // below 2^23 against a rounding half of at least 2^30: one unit decides
    // the same way. Cancellation of more than one bit needs a gap under two.
    const Word high = significand(a) << 32;
    const int gap = exponent(a) - exponent(b);
    const Word low = gap <= 32 ? (significand(b) << 32) >> gap : Word{1};
    return finish(a & sign_bit, opposite ? high - low : high + low, exponent(a) - 55, result);
}

[[nodiscard]] constexpr Status product(u32 a, u32 b, Result& result) noexcept {
    const u32 sign = (a ^ b) & sign_bit;
    if (magnitude(a) == 0 || magnitude(b) == 0) {
        result = {sign, 0u};
        return Status::ok;
    }
    return finish(sign, significand(a) * significand(b), exponent(a) + exponent(b) - 173, result);
}

[[nodiscard]] constexpr Status quotient(u32 a, u32 b, Result& result) noexcept {
    if (magnitude(b) == 0) return refused_zero_divisor;
    const u32 sign = (a ^ b) & sign_bit;
    if (magnitude(a) == 0) {
        result = {sign, 0u};
        return Status::ok;
    }
    // The significand ratio lies strictly between 1/2 and 2. Scaling by
    // 2^26 gives a quotient with its top bit at 25 or 26, so bit 0 is
    // below the rounding guard in both cases. Jam the *exact* remainder
    // there; truncation has not made a rounding decision. Both the scaled
    // numerator and q*denominator fit in 50 bits.
    constexpr int scale = 26;
    const Word numerator = significand(a) << scale, denominator = significand(b);
    const Word q = numerator / denominator;
    const Word sticky = static_cast<Word>(numerator != q * denominator);
    return finish(sign, q | sticky, exponent(a) - exponent(b) + 127 - scale, result);
}

}  // namespace scalar32_detail

// Round to nearest even; the caller must have established MXCSR.RC = 00 and
// owns the exception masks and the sticky update. Accepts normals and signed
// zeros, and succeeds only when the rounded result is one too, so FTZ and DAZ
// cannot change a success. Every refusal leaves result unchanged.
[[nodiscard]] constexpr pcode::Status compute(Op op, pcode::u32 lhs, pcode::u32 rhs,
                                              Result& result) noexcept {
    using namespace scalar32_detail;
    const u32 x = magnitude(lhs), y = magnitude(rhs);
    if (x >= infinity || y >= infinity) return refused_nonfinite;
    if ((x != 0 && x < hidden_bit) || (y != 0 && y < hidden_bit)) return refused_subnormal;
    switch (op) {
    case Op::add: return sum(lhs, rhs, result);
    case Op::sub: return sum(lhs, rhs ^ sign_bit, result);
    case Op::mul: return product(lhs, rhs, result);
    case Op::div: return quotient(lhs, rhs, result);
    }
    return refused_operation;
}

}  // namespace whole::sse32
