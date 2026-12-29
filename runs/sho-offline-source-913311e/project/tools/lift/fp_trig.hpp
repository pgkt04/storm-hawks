#pragma once

#include "fp_bounds.hpp"

namespace pcode {

enum class TrigOp { sine, cosine, tangent };

namespace fp_trig_detail {

// |r| <= 1. Horner factors use consecutive pairs of factorial factors.
// For sine the last monomial is r^41/41!, for cosine r^40/40!.
// The alternating tails have magnitudes <= 1/43! and 1/42!, respectively;
// each is < 2^-160. The Range operations enclose all evaluation error.
[[nodiscard]] inline fp_bound::Range polynomial(const fp_bound::Range& r,
                                                 const fp_bound::Range& square,
                                                 bool sine) noexcept {
    using namespace fp_bound;
    const Range one = fp_bound::integer(1);
    Range sum = one;
    for (unsigned n = 40; n != 0; n -= 2) {
        const unsigned d = sine ? n * (n + 1) : n * (n - 1);
        sum = one - divide(square * sum, d);
    }
    return (sine ? r * sum : sum) + error();
}

// Scale the denominator up, not the numerator down: near an odd multiple
// of pi/2 the quotient might not fit Q32.160. The rescaling is exact and
// the external power of two is applied only when rounding the quotient.
[[nodiscard]] inline Status ratio(const fp_bound::Range& num, fp_bound::Range den,
                                  F80& out, bool& inexact, bool& incremented) noexcept {
    using namespace fp_bound;
    const Range zero = fp_bound::integer(0);
    if (!lt(den, zero) && !lt(zero, den)) return fp_arith_detail::unsupported;
    const Range step = fp_bound::integer(65536);
    const Range cutoff = divide(fp_bound::integer(1), 65536u);
    int shift = 0;
    while (le(-cutoff, den) && le(den, cutoff)) {
        den = den * step;  // |den| <= 1 afterwards; at most ten iterations
        shift += 16;
    }
    return round(num / den, shift, false, out, inexact, incremented);
}

}  // namespace fp_trig_detail

// Finite normal mathematical binary80 profile, not an x87 ROM emulation.
// A non-ok status never modifies out, inexact, or incremented. The caller
// handles the x87 instruction range/C2, stack effects, masks, and PC/RC.
[[nodiscard]] inline Status fp_trig_rne(TrigOp op, const F80& x, F80& out,
                                        bool& inexact, bool& incremented) noexcept {
    using namespace fp_bound;
    using fp_arith_detail::unsupported;
    const auto v = fp_arith_detail::unpack(x);
    if (!v.accepted()) return unsupported;
    if (op != TrigOp::sine && op != TrigOp::cosine && op != TrigOp::tangent)
        return unsupported;

    if (v.exp < fp_arith_detail::bias - 33) {
        // For 0 < a=|x| < 2^-33, 0 < a-sin(a) <= a^3/6, and
        // 0 < tan(a)-a < 4a^3/3 (integrate tan^2(t), tan(t)<2t).
        // Both differences are < a*2^-65: strictly inside the RNE cell
        // about a, even at a binade boundary. 0 < 1-cos(a) <= a^2/2
        // is less than 2^-65, the half-gap below one.
        if (op == TrigOp::sine && v.exp == 1 && v.sig == fp_arith_detail::unit)
            return fp_arith_detail::tiny;  // exact magnitude is below minimum normal
        if (op == TrigOp::cosine)
            fp_arith_detail::pack({fp_arith_detail::unit, fp_arith_detail::bias, false}, out);
        else
            out = x;  // odd functions preserve both signs of exact zero
        inexact = v.sig != 0;
        incremented = inexact && op != TrigOp::tangent;
        return Status::ok;
    }

    const Range angle = from(v);
    if (!valid(angle)) return unsupported;
    const Range half_pi = divide(pi(), 2u);
    std::int32_t k;
    if (!nearest(angle / half_pi, k)) return unsupported;
    const Range r = angle - fp_bound::integer(k) * half_pi;
    const Range one = fp_bound::integer(1);
    if (!le(-one, r) || !le(r, one)) return unsupported;
    const Range square = r * r;
    const unsigned quadrant = static_cast<unsigned>(k) & 3u;
    const bool swap = (quadrant & 1u) != 0;
    if (op == TrigOp::tangent) {
        const Range s = fp_trig_detail::polynomial(r, square, true);
        const Range c = fp_trig_detail::polynomial(r, square, false);
        return swap ? fp_trig_detail::ratio(-c, s, out, inexact, incremented)
                    : fp_trig_detail::ratio(s, c, out, inexact, incremented);
    }
    // In the four quadrants (sin,cos) = (s,c), (c,-s), (-s,-c), (-c,s).
    const bool cosine = op == TrigOp::cosine;
    const Range value = fp_trig_detail::polynomial(r, square, cosine == swap);
    const bool negate = ((quadrant + static_cast<unsigned>(cosine)) & 2u) != 0;
    return round(negate ? -value : value, 0, false, out, inexact, incremented);
}

}  // namespace pcode
