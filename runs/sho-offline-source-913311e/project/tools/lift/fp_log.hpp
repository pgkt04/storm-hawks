#pragma once

#include "fp_bounds.hpp"

#include <bit>

namespace pcode {
namespace fp_log_detail {

// a = signed significand * ln(2), t = a*2^e, |t| < 1. Enclose
// (exp(t)-1)/t = sum_{j>=0} t^j/(j+1)! without cancellation at zero.
[[nodiscard]] inline fp_bound::Range exprel(const fp_bound::Range& a, int e) noexcept {
    using namespace fp_bound;
    using fp_arith_detail::bias;
    using fp_arith_detail::unit;
    const auto one = fp_bound::integer(1);
    // After N terms the absolute tail is < |t|^N (sum 1/k! for k>=2
    // is < 1), and also < 2/41! < 2^-160 for N=40. For e < -5,
    // |t| < 2^(e+1), so ceil(160/(-e-1)) terms suffice instead.
    if (e <= -161) return one + error();
    const int terms = e >= -5 ? 40 : 1 + 159 / (-e - 1);
    auto t = a;
    if (e < -97) {  // Split the exact power so both factors fit from().
        t = t * from({unit, bias - 97, false});
        e += 97;
    }
    t = t * from({unit, bias + e, false});
    auto sum = one;
    for (int d = terms; d > 1; --d) sum = one + divide(t * sum, static_cast<u32>(d));
    return sum + error();
}

// atanh(z)/z = sum_{j>=0} z^(2j)/(2j+1). For 3/4 <= m < 3/2,
// z = (m-1)/(m+1) has |z| <= 1/5. The tail from j=34 is at most
// 25/(24*69*5^68) < 2^-160. If |z| < |m-1| < 2^(1-scale),
// the tail from j=N>=1 is < |z|^(2N), so 2N(scale-1) >= 160 suffices.
[[nodiscard]] inline fp_bound::Range atanh_ratio(const fp_bound::Range& z, int scale) noexcept {
    using namespace fp_bound;
    const int terms = scale <= 3 ? 34 : 1 + 79 / (scale - 1);  // 2 <= terms <= 34
    const auto one = fp_bound::integer(1);
    const auto z2 = z * z;
    u32 d = static_cast<u32>(2 * terms - 1);
    auto sum = divide(one, d);
    while (d > 3) {
        d -= 2;
        sum = divide(one, d) + z2 * sum;
    }
    return one + z2 * sum + error();
}

}  // namespace fp_log_detail

// Mathematical 2^x - 1 on [-1,1]. Extract the power of two before the
// series and restore it only at final rounding, even for very small x.
[[nodiscard]] inline Status fp_f2xm1_rne(const F80& x, F80& out, bool& inexact,
                                        bool& incremented) noexcept {
    using namespace fp_arith_detail;
    auto v = unpack(x);
    if (!v.accepted() || v.exp > bias || (v.exp == bias && v.sig != unit)) return unsupported;
    if (!v.sig || v.exp == bias) {  // signed zero, +1, or -1 -> -1/2
        if (v.sig && v.negative) --v.exp;
        pack(v, out);
        inexact = incremented = false;
        return Status::ok;
    }
    const int e = v.exp - bias;
    const auto a = fp_bound::from({v.sig, bias, v.negative}) * fp_bound::ln2();
    const auto result = a * fp_log_detail::exprel(a, e);
    return fp_bound::round(result, e, false, out, inexact, incremented);
}

// Mathematical y * log2(x) for x > 0. No intermediate binary80 logarithm.
[[nodiscard]] inline Status fp_y_log2_x_rne(const F80& y, const F80& x, F80& out,
                                           bool& inexact, bool& incremented) noexcept {
    using namespace fp_arith_detail;
    const auto a = unpack(x);
    const auto b = unpack(y);
    if (!a.accepted() || !b.accepted() || a.negative || !a.sig) return unsupported;
    if (!b.sig || (a.sig == unit && a.exp == bias)) {
        pack({0, 0, b.negative != (a.exp < bias)}, out);
        inexact = incremented = false;
        return Status::ok;
    }
    int shift = b.exp - bias;
    const auto multiplier = fp_bound::from({b.sig, bias, b.negative});
    // x = 2^k * m, moving the top half of the significand binade below 1.
    const bool halve = a.sig >= unit + (unit >> 1);
    const int k = a.exp - bias + halve;
    auto logarithm = fp_bound::integer(k);
    if (a.sig != unit) {
        const auto one = fp_bound::integer(1);
        const auto m = fp_bound::from({a.sig, bias - halve, false});
        auto delta = m - one;
        const auto r = fp_bound::integer(2) / (m + one);
        const auto z = fp_bound::divide(delta * r, 2);
        // |m-1| = gap * 2^(-63-halve). If k=0, extract its exponent
        // too: neighboring inputs around 1 then retain full relative precision.
        const Word gap = halve ? Word{0} - a.sig : a.sig - unit;
        const int zeros = std::countl_zero(gap);
        const int scale = zeros + halve;
        if (k == 0) {
            delta = fp_bound::from({gap << zeros, bias, halve});
            shift -= scale;
        }
        // log2(m) = (m-1) * [2/(m+1)] * [atanh(z)/z] / ln(2).
        const auto factor = r * fp_log_detail::atanh_ratio(z, scale) / fp_bound::ln2();
        logarithm = logarithm + delta * factor;
    }
    return fp_bound::round(multiplier * logarithm, shift, false, out, inexact, incremented);
}

}  // namespace pcode
