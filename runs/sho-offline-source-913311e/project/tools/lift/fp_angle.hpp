#pragma once

#include "fp_bounds.hpp"

namespace pcode {
namespace fp_angle_detail {

// Enclose m * atan(t)/t, using the value m at t=0. Integrating the
// finite geometric identity for 1/(1+t^2 u^2), 0<=u<=1, bounds the
// remainder by m*t^(2n)/(2n+1). Both callers make this < 2^-160.
[[nodiscard]] inline fp_bound::Range series(const fp_bound::Range& m,
                                             const fp_bound::Range& t, unsigned n) noexcept {
    using namespace fp_bound;
    const auto square = t * t;
    const auto one = fp_bound::integer(1);
    auto p = divide(one, 2*n - 1);
    while (--n > 1) p = divide(one, 2*n - 1) - square * p;
    return m * (one - square * p) + error();
}

// Positive x, nonzero y, d=exp(x)-exp(y)>=66. Write |y/x|=q*2^-d,
// 1/2<q<2. Then 0 < q - 2^d atan(q*2^-d) < q^3*2^(-2d)/3 < 2^-129.
// All normalized binary80 grid points and midpoints here are multiples
// of 2^-65. A distinct q, with denominator <2^64, is >2^-129 away.
// A dyadic q has <=64 significant bits: exact, never a midpoint. Only
// that case changes PE/C1, and the smallest normal is tiny before RNE.
[[nodiscard]] inline Status far_ratio(fp_arith_detail::Value y, fp_arith_detail::Value x,
                                      F80& out, bool& inexact, bool& incremented) noexcept {
    using namespace fp_arith_detail;
    if (x.exp - y.exp == bias - 1 && y.sig == x.sig) return tiny;
    const auto status = divide(y, x, 64, out, inexact, incremented);
    if (status == Status::ok && !inexact) inexact = incremented = true;
    return status;
}

} // namespace fp_angle_detail

// Mathematical atan2 in radians, not a particular processor's FPATAN ROM.
// Signed horizontal axes include the origin. Magnitude rounding and PE/C1
// are certified together; a refusal leaves all three outputs untouched.
[[nodiscard]] inline Status fp_atan2_rne(const F80& y, const F80& x, F80& out,
                                         bool& inexact, bool& incremented) noexcept {
    using namespace fp_bound;
    using fp_arith_detail::bias;
    using fp_arith_detail::unit;
    const auto a = fp_arith_detail::unpack(y);
    const auto b = fp_arith_detail::unpack(x);
    if (!a.accepted() || !b.accepted()) return fp_arith_detail::unsupported;

    Range angle;
    int shift = 0;
    if (!a.sig) {
        angle = b.negative ? pi() : fp_bound::integer(0);
    } else if (!b.sig) {
        angle = divide(pi(), 2);
    } else {
        const bool swap = a.exp > b.exp || (a.exp == b.exp && a.sig > b.sig);
        const auto& lo = swap ? b : a;
        const auto& hi = swap ? a : b;
        const int d = hi.exp - lo.exp;
        const bool reflect = swap || b.negative;
        if (!reflect && d >= 66)
            return fp_angle_detail::far_ratio(a, b, out, inexact, incremented);

        // Reduce r=|lo/hi| to the first octant before reflecting it.
        if (d > 160) {
            angle = error(); // 0 < atan(r) < r < 2^(1-d); reflection required
        } else if (!d && lo.sig == hi.sig) {
            angle = divide(pi(), 4);
        } else if (!d || (d == 1 && lo.sig >= hi.sig)) {
            // 1/2<=r<1: atan(r)=pi/4-atan(t), t=(1-r)/(1+r)<=1/3.
            // 3^102 > 2^160, so 51 terms suffice.
            const auto u = from({lo.sig, bias - d, false});
            const auto v = from({hi.sig, bias, false});
            const auto t = (v - u) / (v + u);
            angle = divide(pi(), 4) - fp_angle_detail::series(t, t, 51);
        } else {
            // 0<r<1/2: retain q=r*2^d so even an angle many binades below
            // one has full relative precision. Both factors of 2^-d are exact.
            const auto q = from({lo.sig, bias, false}) / from({hi.sig, bias, false});
            const auto scale = d <= 97 ? from({unit, bias - d, false})
                : from({unit, bias - 97, false}) * from({unit, bias - (d - 97), false});
            // r<=2^-k, k=max(1,d-1); n=ceil(80/k) gives r^(2n)<=2^-160.
            const unsigned k = d == 1 ? 1u : static_cast<unsigned>(d - 1);
            angle = k >= 80 ? q + error() : fp_angle_detail::series(q, q * scale, 1 + 79/k);
            if (reflect) angle = angle * scale;
            else shift = -d;
        }
        if (swap) angle = divide(pi(), 2) - angle;
        if (b.negative) angle = pi() - angle;
    }
    if (a.negative) angle = -angle;
    return fp_bound::round(angle, shift, a.negative, out, inexact, incremented);
}

} // namespace pcode
