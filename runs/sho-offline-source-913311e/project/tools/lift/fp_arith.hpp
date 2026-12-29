#pragma once

#include "pcode_runtime.hpp"

#include <bit>
#include <cstdint>
#include <cstring>
#include <utility>

namespace pcode {

enum class FpOp { add, subtract, multiply, divide };

namespace fp_arith_detail {

using Word = std::uint64_t;
inline constexpr Word unit = Word{1} << 63;
inline constexpr int bias = 16383;
inline constexpr int special = 0x7fff;
inline constexpr Status unsupported = static_cast<Status>(0x220);
inline constexpr Status tiny = static_cast<Status>(0x221);
inline constexpr Status overflow = static_cast<Status>(0x222);

struct Value {
    Word sig;
    int exp;  // biased; kept signed through normalization
    bool negative;

    [[nodiscard]] bool accepted() const noexcept {
        return exp == 0 ? sig == 0 : exp < special && sig >= unit;
    }
};

[[nodiscard]] inline Value unpack(const F80& x) noexcept {
    Word sig;
    std::memcpy(&sig, x.bytes.data(), sizeof(sig));  // LE required by runtime
    return {sig, x.bytes[8] | ((x.bytes[9] & 0x7f) << 8), x.bytes[9] >= 0x80};
}

inline void pack(Value x, F80& out) noexcept {
    std::memcpy(out.bytes.data(), &x.sig, sizeof(x.sig));
    out.bytes[8] = static_cast<u8>(x.exp);
    out.bytes[9] = static_cast<u8>((x.exp >> 8) | (x.negative ? 0x80 : 0));
}

// hi holds the retained significand after normalization. The low bit of
// lo may be sticky; all other bits down through the half-ulp are exact.
struct Wide { Word hi, lo; };

[[nodiscard]] inline Wide product(Word a, Word b) noexcept {
    // Four exact 32x32 partials; the middle column fits in 34 bits.
    constexpr Word mask = 0xffffffff;
    const Word ll = (a & mask) * (b & mask);
    const Word lh = (a & mask) * (b >> 32);
    const Word hl = (a >> 32) * (b & mask);
    const Word hh = (a >> 32) * (b >> 32);
    const Word middle = (ll >> 32) + (lh & mask) + (hl & mask);
    return {hh + (lh >> 32) + (hl >> 32) + (middle >> 32),
            (middle << 32) | (ll & mask)};
}

[[nodiscard]] inline Wide align_right(Word sig, int gap) noexcept {
    if (gap == 0) return {sig, 0};
    if (gap < 64) return {sig >> gap, sig << (64 - gap)};
    if (gap == 64) return {0, sig};
    // Only gaps >64 discard bits. Even subtraction can then require at
    // most one left shift, so a jammed bottom bit cannot reach the guard.
    if (gap >= 128) return {0, 1};  // sig is nonzero
    const int shift = gap - 64;
    return {0, (sig >> shift) | ((sig << (64 - shift)) != 0)};
}

inline void normalize_left(Wide& w, int& exp) noexcept {
    // Only for nonzero magnitudes. Cancellation may drop a full word.
    if (!w.hi) {
        w.hi = w.lo;
        w.lo = 0;
        exp -= 64;
    }
    const int shift = std::countl_zero(w.hi);
    if (shift) {
        w.hi = (w.hi << shift) | (w.lo >> (64 - shift));
        w.lo <<= shift;
        exp -= shift;
    }
}

[[nodiscard]] inline Status finish(Wide w, int exp, bool negative, unsigned bits,
                                   F80& out, bool& inexact, bool& incremented) noexcept {
    if (exp <= 0) return tiny;  // refuse before rounding into the normal range
    const Word step = Word{1} << (64 - bits);
    if (bits != 64) {
        // Move the target guard bit to bit 63 of lo. Everything below the
        // original hi word contributes sticky, not a separate rounding.
        w.lo = (w.hi << bits) | (w.lo != 0);
        w.hi &= ~(step - 1);
    }
    const bool up = w.lo > unit || (w.lo == unit && (w.hi & step));
    if (up && (w.hi += step) == 0) {
        w.hi = unit;
        ++exp;
    }
    if (exp >= special) return overflow;
    pack({w.hi, exp, negative}, out);
    inexact = w.lo != 0;
    incremented = up;
    return Status::ok;
}

[[nodiscard]] inline Status add(Value x, Value y, unsigned bits, F80& out,
                                bool& inexact, bool& incremented) noexcept {
    if (x.exp < y.exp || (x.exp == y.exp && x.sig < y.sig)) std::swap(x, y);
    const bool subtract = x.negative != y.negative;
    // Exact cancellation gives +0; like-signed zeros keep their sign.
    if (subtract && x.exp == y.exp && x.sig == y.sig) x = {};
    if (!x.sig) {
        pack(x, out);
        inexact = incremented = false;
        return Status::ok;
    }
    // Zero doesn't affect the sum but the other operand may need rounding.
    if (!y.sig) return finish({x.sig, 0}, x.exp, x.negative, bits, out, inexact, incremented);
    Wide w = align_right(y.sig, x.exp - y.exp);
    if (subtract) {
        w.hi = x.sig - w.hi - (w.lo != 0);
        w.lo = Word{0} - w.lo;
        normalize_left(w, x.exp);
    } else {
        w.hi += x.sig;
        if (w.hi < x.sig) {
            // Preserve the 129th bit and jam away only the last tail bit.
            w.lo = (w.hi << 63) | (w.lo >> 1) | (w.lo & 1);
            w.hi = unit | (w.hi >> 1);
            ++x.exp;
        }
    }
    return finish(w, x.exp, x.negative, bits, out, inexact, incremented);
}

[[nodiscard]] inline Status divide(Value x, Value y, unsigned bits, F80& out,
                                   bool& inexact, bool& incremented) noexcept {
    if (!y.sig) return unsupported;  // neither zero-divide nor 0/0 has an admitted result
    const bool negative = x.negative != y.negative;
    if (!x.sig) {
        pack({0, 0, negative}, out);
        inexact = incremented = false;
        return Status::ok;
    }

    // Normalize the ratio into [1,2), subtracting the leading one. When
    // x < y, form 2*x - y without needing a 65-bit intermediate.
    const bool shift = x.sig < y.sig;
    const int exp = x.exp - y.exp + bias - shift;
    Word rem = shift ? x.sig - (y.sig - x.sig) : x.sig - y.sig;
    Wide w{unit, 0};
    // Emit bits-1 fraction bits and one guard. With rem < y, comparing
    // rem to y-rem lets us double it without overflow in either branch.
    const Word last = Word{1} << (64 - bits);
    for (Word bit = unit; bit >= last && rem;) {
        bit >>= 1;
        const Word gap = y.sig - rem;
        if (rem >= gap) {
            rem -= gap;
            if (bit) w.hi |= bit;
            else w.lo = unit;  // guard at PC=64
        } else rem += rem;
    }
    w.lo |= rem != 0;  // exact sticky below the guard at any PC
    return finish(w, exp, negative, bits, out, inexact, incremented);
}

[[nodiscard]] inline Status multiply(Value x, Value y, unsigned bits, F80& out,
                                     bool& inexact, bool& incremented) noexcept {
    const bool negative = x.negative != y.negative;
    if (!x.sig || !y.sig) {
        pack({0, 0, negative}, out);
        inexact = incremented = false;
        return Status::ok;
    }
    Wide w = product(x.sig, y.sig);
    // xy in [1,4): bit 127 has weight two, bit 126 has weight one.
    int exp = x.exp + y.exp - bias + 1;
    normalize_left(w, exp);
    return finish(w, exp, negative, bits, out, inexact, incremented);
}

}  // namespace fp_arith_detail

// Numerical backend only: round once to bits significant bits, preserving
// the extended exponent range. Inputs must be canonical normals or signed
// zeros. On success the two distinct bools report bits discarded and an
// increase in magnitude over truncation. Failure leaves all outputs unchanged.
[[nodiscard]] inline Status fp_calculate_rne(FpOp op, unsigned bits, F80 left, F80 right,
                                             F80& out, bool& inexact, bool& incremented) noexcept {
    using namespace fp_arith_detail;
    if (bits != 64 && bits != 53 && bits != 24) return unsupported;
    const Value x = unpack(left);
    Value y = unpack(right);
    if (!x.accepted() || !y.accepted()) return unsupported;
    switch (op) {
    case FpOp::subtract:
        y.negative = !y.negative;
        [[fallthrough]];
    case FpOp::add:      return add(x, y, bits, out, inexact, incremented);
    case FpOp::divide:   return divide(x, y, bits, out, inexact, incremented);
    case FpOp::multiply: return multiply(x, y, bits, out, inexact, incremented);
    }
    return unsupported;
}

[[nodiscard]] inline Status fp_add_rne(F80 a, F80 b, F80& out, bool& inexact,
                                       bool& incremented) noexcept {
    return fp_calculate_rne(FpOp::add, 64, a, b, out, inexact, incremented);
}

[[nodiscard]] inline Status fp_mul_rne(F80 a, F80 b, F80& out, bool& inexact,
                                       bool& incremented) noexcept {
    return fp_calculate_rne(FpOp::multiply, 64, a, b, out, inexact, incremented);
}

[[nodiscard]] inline Status fp_add(F80 a, F80 b, F80& out) noexcept {
    bool inexact, incremented;
    return fp_add_rne(a, b, out, inexact, incremented);
}

[[nodiscard]] inline Status fp_mul(F80 a, F80 b, F80& out) noexcept {
    bool inexact, incremented;
    return fp_mul_rne(a, b, out, inexact, incremented);
}

}  // namespace pcode
