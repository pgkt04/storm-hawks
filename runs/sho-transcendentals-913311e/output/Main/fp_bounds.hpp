#pragma once

#include "fp_arith.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <limits>

// Small outward intervals used only by the mathematical x87 profile. Base 2^32,
// five fractional limbs and one integer limb, plus a separate sign. Saturating
// a bound would falsify the enclosure: any overflow invalidates the operation.
namespace pcode::fp_bound {
namespace detail {
using Wide = std::uint64_t;
inline constexpr unsigned fractional = 160, bits = 192;
using Words = std::array<u32, bits / 32>;
struct Fixed {
    Words mag{};
    bool neg{};
    bool ok = true;
};
inline constexpr Fixed invalid{{}, false, false};

constexpr int compare(const Words& a, const Words& b) noexcept {
    for (auto i = a.size(); i--;) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}
constexpr int compare(const Fixed& a, const Fixed& b) noexcept {
    if (a.neg != b.neg) return a.neg ? -1 : 1;
    return a.neg ? compare(b.mag, a.mag) : compare(a.mag, b.mag);
}
constexpr Fixed negate(Fixed a) noexcept {
    if (a.mag != Words{}) a.neg = !a.neg;
    return a;
}

// Modular subtraction. The caller has already established which operand is
// larger (long division may supply an extra high bit on the minuend).
constexpr void subtract(Words& a, const Words& b) noexcept {
    Wide borrow = 0;
    for (unsigned i = 0; i < a.size(); ++i) {
        const Wide v = Wide{a[i]} - b[i] - borrow;
        a[i] = u32(v);
        borrow = v >> 63;
    }
}
constexpr Fixed add(const Fixed& a, const Fixed& b) noexcept {
    if (a.neg != b.neg) {
        const int order = compare(a.mag, b.mag);
        if (!order) return {};
        Fixed r = order < 0 ? b : a;
        subtract(r.mag, order < 0 ? a.mag : b.mag);
        return r;
    }
    Fixed r{{}, a.neg};
    Wide carry = 0;
    for (unsigned i = 0; i < r.mag.size(); ++i) {
        const Wide sum = Wide{a.mag[i]} + b.mag[i] + carry;
        r.mag[i] = u32(sum);
        carry = sum >> 32;
    }
    if (carry) return invalid;
    return r;
}

// Truncation of the magnitude rounds toward zero. Increment on just one
// side of a non-exact result. There is only one internal representation of 0.
constexpr Fixed directed(Words v, bool neg, bool tail, bool upper) noexcept {
    if (tail && neg != upper) {
        for (auto& word : v) if (++word) return {v, neg};
        return invalid;
    }
    return {v, neg && v != Words{}};
}
constexpr Fixed mul(const Fixed& a, const Fixed& b, bool upper) noexcept {
    std::array<u32, 12> tmp{};
    for (unsigned i = 0; i < a.mag.size(); ++i) {
        if (!a.mag[i]) continue;
        Wide carry = 0;
        for (unsigned j = 0; j < b.mag.size(); ++j) {
            // (B-1)^2 + 2(B-1) = B^2-1: no hidden overflow in the partial sum.
            const Wide v = Wide{a.mag[i]} * b.mag[j] + tmp[i+j] + carry;
            tmp[i+j] = u32(v);
            carry = v >> 32;
        }
        tmp[i + b.mag.size()] = u32(carry);
    }
    if (tmp[11]) return invalid;
    const bool tail = (tmp[0] | tmp[1] | tmp[2] | tmp[3] | tmp[4]) != 0;
    return directed({tmp[5],tmp[6],tmp[7],tmp[8],tmp[9],tmp[10]}, a.neg != b.neg, tail, upper);
}
constexpr Fixed quotient(const Fixed& a, u32 b, bool upper) noexcept {
    Words q;
    Wide rem = 0;
    for (auto i = q.size(); i--;) {
        rem = (rem << 32) | a.mag[i];
        q[i] = u32(rem / b);
        rem %= b;
    }
    return directed(q, a.neg, rem != 0, upper);
}
constexpr Fixed quotient(const Fixed& a, const Fixed& b, bool upper) noexcept {
    // Long division of a.mag * 2^160 by b.mag. At every step rem < b.mag,
    // so at most one subtraction is needed, even when the shift carries out.
    Words rem{}, q{};
    for (unsigned i = bits + fractional; i--;) {
        u32 carry = i >= fractional ? (a.mag[(i-fractional)/32] >> (i%32)) & 1u : 0;
        for (auto& limb : rem) {
            const u32 next = limb >> 31;
            limb = (limb << 1) | carry;
            carry = next;
        }
        if (carry || compare(rem, b.mag) >= 0) {
            if (i >= bits) return invalid;
            subtract(rem, b.mag);
            q[i/32] |= u32{1} << (i%32);
        }
    }
    return directed(q, a.neg != b.neg, rem != Words{}, upper);
}

constexpr u32 extract(const Words& a, unsigned index) noexcept {
    const unsigned i = index / 32, n = index % 32;
    u32 v = a[i] >> n;
    if (n && i+1 < a.size()) v |= a[i+1] << (32-n);
    return v;
}
constexpr bool below(const Words& a, unsigned bit) noexcept {
    for (unsigned i = 0; i < bit/32; ++i) if (a[i]) return true;
    return (a[bit/32] & ((u32{1} << (bit%32)) - 1)) != 0;
}
struct Rounded {
    Wide sig;
    int exp;
    bool inexact, up;
    constexpr bool operator==(const Rounded&) const noexcept = default;
};
constexpr Rounded normalize(const Words& a) noexcept {
    unsigned last = unsigned(a.size()) - 1;
    while (last && !a[last]) --last;
    if (!a[last]) return {};
    const unsigned top = last * 32 + 31 - std::countl_zero(a[last]);
    int exp = fp_arith_detail::bias + int(top) - int(fractional);
    if (top < 64) return {(Wide{a[1]} << 32 | a[0]) << (63-top), exp, false, false};
    const unsigned cut = top - 63;
    Wide sig = (Wide{extract(a, cut+32)} << 32) | extract(a, cut);
    const bool half = (extract(a, cut-1) & 1u) != 0;
    const bool sticky = below(a, cut-1);
    const bool up = half && (sticky || (sig & 1));
    if (up && ++sig == 0) {
        sig = fp_arith_detail::unit;
        ++exp;
    }
    return {sig, exp, half || sticky, up};
}
} // namespace detail

struct Range { detail::Fixed lo{}, hi{}; };
inline constexpr Range invalid{detail::invalid, detail::invalid};
constexpr bool valid(const Range& r) noexcept { return r.lo.ok && r.hi.ok; }
constexpr bool le(const Range& a, const Range& b) noexcept {
    return valid(a) && valid(b) && detail::compare(a.hi, b.lo) <= 0;
}
constexpr bool lt(const Range& a, const Range& b) noexcept {
    return valid(a) && valid(b) && detail::compare(a.hi, b.lo) < 0;
}
constexpr Range integer(std::int32_t n) noexcept {
    const detail::Fixed v{{0,0,0,0,0, n < 0 ? 0u - u32(n) : u32(n)}, n < 0};
    return {v,v};
}
inline Range from(fp_arith_detail::Value x) noexcept {
    if (x.exp < 0 || !x.accepted()) return invalid;
    if (!x.sig) return {};
    const int exponent = x.exp - fp_arith_detail::bias;
    if (exponent < -97 || exponent > 31) return invalid;
    const unsigned shift = unsigned(exponent + 97), i = shift / 32, n = shift % 32;
    detail::Fixed v{{},x.negative};
    v.mag[i] = u32(x.sig << n);
    v.mag[i+1] = u32(x.sig >> (32-n));
    if (n) v.mag[i+2] = u32(x.sig >> (64-n));
    return {v,v};
}
constexpr Range error(u32 n=1) noexcept {
    const detail::Fixed v{{n}};
    return {detail::negate(v),v};
}
// Consecutive Q160 bounds. Machin's identity and 2*atanh(1/3) give
// independent rational enclosures without trusting host FP constants.
constexpr Range pi() noexcept {
    const detail::Fixed lo{{0xa4093822,0x03707344,0x13198a2e,0x85a308d3,0x243f6a88,3}};
    return {lo,detail::add(lo,detail::Fixed{{1}})};
}
constexpr Range ln2() noexcept {
    const detail::Fixed lo{{0x40f34326,0x03f2f6af,0xc9e3b398,0xd1cf79ab,0xb17217f7,0}};
    return {lo,detail::add(lo,detail::Fixed{{1}})};
}
constexpr Range operator-(const Range& a) noexcept {
    return {detail::negate(a.hi),detail::negate(a.lo)};
}
constexpr Range operator+(const Range& a, const Range& b) noexcept {
    if (!valid(a) || !valid(b)) return invalid;
    return {detail::add(a.lo,b.lo),detail::add(a.hi,b.hi)};
}
constexpr Range operator-(const Range& a, const Range& b) noexcept { return a + (-b); }
constexpr Range operator*(const Range& a, const Range& b) noexcept {
    using detail::mul;
    if (!valid(a) || !valid(b)) return invalid;
    if (!a.lo.neg) return {mul(b.lo.neg ? a.hi : a.lo, b.lo, false),
                           mul(b.hi.neg ? a.lo : a.hi, b.hi, true)};
    if (a.hi.neg) return -((-a) * b);
    if (!b.lo.neg) return {mul(a.lo,b.hi,false),mul(a.hi,b.hi,true)};
    if (b.hi.neg) return {mul(a.hi,b.lo,false),mul(a.lo,b.lo,true)};
    const auto m = mul(a.lo,b.hi,false), n = mul(a.hi,b.lo,false);
    const auto p = mul(a.lo,b.lo,true), q = mul(a.hi,b.hi,true);
    if (!m.ok || !n.ok || !p.ok || !q.ok) return invalid;
    return {detail::compare(m,n) < 0 ? m : n, detail::compare(p,q) > 0 ? p : q};
}
constexpr Range divide(const Range& a, u32 b) noexcept {
    if (!valid(a) || !b) return invalid;
    return {detail::quotient(a.lo,b,false),detail::quotient(a.hi,b,true)};
}
constexpr Range operator/(const Range& a, const Range& b) noexcept {
    if (!valid(a) || !valid(b)) return invalid;
    if (b.hi.neg) return (-a) / (-b);
    if (b.lo.neg || b.lo.mag == detail::Words{}) return invalid;
    return {detail::quotient(a.lo,a.lo.neg ? b.lo : b.hi,false),
            detail::quotient(a.hi,a.hi.neg ? b.hi : b.lo,true)};
}
constexpr bool nearest(const Range& a, std::int32_t& out) noexcept {
    if (!valid(a)) return false;
    const auto rounded = [](const detail::Fixed& v) {
        const auto n = std::int64_t{v.mag[5]} + (v.mag[4] >> 31);
        return v.neg ? -n : n;
    };
    const auto n = rounded(a.lo);
    if (n != rounded(a.hi) || n < INT32_MIN || n > INT32_MAX) return false;
    out = std::int32_t(n);
    return true;
}

// Equal rounded values alone do not certify PE/C1. Both endpoints must
// also lie strictly on the same side of the result, or both be exact.
inline Status round(const Range& a, int exponent_shift, bool negative_zero, F80& out,
                    bool& inexact, bool& incremented) noexcept {
    using namespace fp_arith_detail;
    if (!valid(a) || a.lo.neg != a.hi.neg) return unsupported;
    auto value = detail::normalize(a.lo.mag);
    if (a.lo.mag != a.hi.mag && value != detail::normalize(a.hi.mag)) return unsupported;
    if (value.sig) {
        const auto exp = std::int64_t{value.exp} + exponent_shift;
        // A magnitude increment yielding exactly the leading bit carried
        // into a new binade. Equal endpoints and directions imply the same
        // pre-round exponent, including a carry to the smallest normal.
        if (exp <= 0 || (exp == 1 && value.up && value.sig == unit)) return tiny;
        if (exp >= special) return overflow;
        value.exp = int(exp);
    }
    pack({value.sig, value.exp, value.sig ? a.lo.neg : negative_zero}, out);
    inexact = value.inexact;
    incremented = value.up;
    return Status::ok;
}
} // namespace pcode::fp_bound
