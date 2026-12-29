#pragma once

#include "fp_arith.hpp"

namespace pcode {

// Round once to PC, retaining the extended exponent range. As with the other
// finite arithmetic backends, inexact and incremented are distinct outputs;
// no output is written on refusal. Both signed zeros retain their encoding.
[[nodiscard]] inline Status fp_sqrt_rne(unsigned bits, const F80& value, F80& out,
                                        bool& inexact, bool& incremented) noexcept {
    using namespace fp_arith_detail;
    if (bits != 24 && bits != 53 && bits != 64) return unsupported;
    const Value x = unpack(value);
    if (!x.accepted() || (x.negative && x.sig)) return unsupported;
    if (!x.sig) {
        out = value;
        inexact = incremented = false;
        return Status::ok;
    }

    // sqrt(x) = 2^floor(e/2) * sqrt(m), 1 <= m < 4. The sum with the
    // bias is nonnegative even for negative odd e, so division floors.
    const int twice_exp = x.exp + bias;
    int exp = twice_exp / 2;
    const bool odd = (twice_exp & 1) != 0;
    Word tail = x.sig << (odd ? 2 : 1);  // fraction of m, in units of 2^-64
    Word q = 1;                         // floor(sqrt(integer part of m))
    Wide rem{0, (x.sig >> (odd ? 62 : 63)) - 1};

    // After i digits the consumed base-4 prefix is q*q + rem, with
    // rem <= 2*q. Bringing down a pair d admits a 1 bit in the root iff
    // 4*rem+d >= 4*q+1. At loop entry q has at most 63 bits, so rem fits
    // one word. Keep both words of the subtraction, including the borrow.
    for (unsigned i = 1; i < bits; ++i) {
        if (!rem.lo && !tail) {
            q <<= bits - i;
            break;
        }
        rem = {rem.lo >> 62, (rem.lo << 2) | (tail >> 62)};
        tail <<= 2;
        const Wide trial{q >> 62, (q << 2) | 1u};
        const bool take = rem.hi > trial.hi || (rem.hi == trial.hi && rem.lo >= trial.lo);
        if (take) {
            rem.hi -= trial.hi + (rem.lo < trial.lo);
            rem.lo -= trial.lo;
        }
        q = (q << 1) | take;
    }

    // The exact scaled radicand now equals q*q + rem + tail/2^64.
    // Compare with (q+1/2)^2: the threshold above q*q is q + 1/4.
    // This tests the true midpoint, not one produced by rounding to PC=64.
    constexpr Word quarter = unit >> 1;
    const bool up = rem.hi || rem.lo > q || (rem.lo == q &&
        (tail > quarter || (tail == quarter && (q & 1u))));
    const Word ulp = Word{1} << (64 - bits);
    Word sig = q << (64 - bits);
    if (up && (sig += ulp) == 0) {
        sig = unit;
        ++exp;
    }
    // A canonical normal input halves its exponent; even a binade carry
    // is strictly within extended's normal range.
    pack({sig, exp, false}, out);
    inexact = rem.hi || rem.lo || tail;
    incremented = up;
    return Status::ok;
}

}  // namespace pcode
