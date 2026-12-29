#include "fp_bounds.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <limits>
#include <source_location>

namespace {
using namespace pcode::fp_bound;
using pcode::F80;
using pcode::Status;
using I = std::int32_t;
using W = std::uint64_t;
using Where = std::source_location;
constexpr W j = W{1} << 63;
constexpr int bias = 0x3fff;
constexpr I imin = std::numeric_limits<I>::min(), imax = std::numeric_limits<I>::max();
constexpr auto umax = std::numeric_limits<std::uint32_t>::max();

void check(bool ok, const char* expr, Where at = Where::current()) {
    if (!ok) {
        std::fprintf(stderr, "%s:%u: %s\n", at.file_name(), unsigned(at.line()), expr);
        std::abort();
    }
}
#define CHECK(e) check((e), #e)

// Build expected bytes independently of fp_arith_detail::pack and unpack.
F80 bits(unsigned se, W sig) {
    F80 x{};
    for (unsigned i = 0; i < 8; ++i) x.bytes[i] = static_cast<std::uint8_t>(sig >> (8 * i));
    x.bytes[8] = static_cast<std::uint8_t>(se);
    x.bytes[9] = static_cast<std::uint8_t>(se >> 8);
    return x;
}
F80 normal(int e, W sig = j, bool neg = false) {
    return bits(static_cast<unsigned>(bias + e) | (neg ? 0x8000u : 0u), sig);
}
Range power(int e) { return from({j, bias + e, false}); }
Range step() { return from({j + 1, bias - 97, false}) - power(-97); }  // one Q32.160 unit
Range ceiling_minus_step() {
    return from({~W{}, bias + 31, false}) + (power(-32) - step());
}

bool same(const Range& x, const Range& point) {
    return valid(x) && valid(point) && le(x, point) && le(point, x);
}
// Public separated comparisons only. Together the two lower tests say lo == x.lo;
// the two upper tests say x.hi == hi. Neither openness nor overlap is sufficient.
bool hull(const Range& x, const Range& lo, const Range& hi) {
    return valid(x) && valid(lo) && valid(hi) && le(lo, lo) && le(hi, hi) &&
           le(lo, x) && !lt(lo, x) && le(x, hi) && !lt(x, hi);
}
void gets(const Range& x, int shift, bool negative_zero, const F80& expected,
          bool pe = false, bool up = false, Where at = Where::current()) {
    F80 out = bits(0x4321, 0xab09ef76cd458123ull);
    bool inexact = !pe, incremented = !up;
    const auto st = round(x, shift, negative_zero, out, inexact, incremented);
    check(st == Status::ok, "round refused", at);
    check(out.bytes == expected.bytes, "wrong ten-byte result", at);
    check(inexact == pe && incremented == up, "wrong PE or magnitude increment", at);
}
void refuses(const Range& x, int shift = 0, Where at = Where::current()) {
    const auto guard = bits(0xc321, 0x9f18a7024e35cd6bull);
    for (const bool b : {false, true}) {
        F80 out = guard;
        bool pe = b, up = !b;
        const auto st = round(x, shift, true, out, pe, up);
        check(st != Status::ok, "round accepted without a certificate", at);
        check(out.bytes == guard.bytes && pe == b && up == !b, "round committed on refusal", at);
    }
}
void picks(const Range& x, I expected, Where at = Where::current()) {
    I got = expected == 17 ? 18 : 17;
    check(nearest(x, got) && got == expected, "wrong nearest", at);
}
void no_pick(const Range& x, Where at = Where::current()) {
    I got = 0x3456789;
    check(!nearest(x, got) && got == 0x3456789, "nearest accepted or wrote on refusal", at);
}

void conversion() {
    // A Value's least significant bit maps to Q bit e+97. Exercise either side
    // of every interior 32-bit boundary of that insertion offset, plus its ends.
    for (int e : {-97, -96, -66, -65, -64, -34, -33, -32, -2, -1, 0, 30, 31}) {
        for (W sig : {j, j + 1, W{0xc000000180000001ull}, ~W{}}) {
            for (bool neg : {false, true}) {
                gets(from({sig, bias + e, neg}), 0, !neg, normal(e, sig, neg));
            }
        }
    }
    for (bool neg : {false, true}) {
        const auto z = from({0, 0, neg});
        CHECK(same(z, integer(0)));
        for (bool sign : {false, true}) gets(z, 0, sign, bits(sign ? 0x8000u : 0u, 0));
        CHECK(!valid(from({j, bias - 98, neg})));  // even though this particular value fits
        CHECK(!valid(from({j, bias + 32, neg})));
        CHECK(!valid(from({j, std::numeric_limits<int>::min(), neg})));  // reject before unbiasing
        CHECK(!valid(from({j, std::numeric_limits<int>::max(), neg})));
        CHECK(!valid(from({1, 0, neg})));           // subnormal
        CHECK(!valid(from({j, 0, neg})));           // pseudo-denormal
        CHECK(!valid(from({j - 1, bias, neg})));    // unnormal
        CHECK(!valid(from({j, 0x7fff, neg})));      // infinity
        CHECK(!valid(from({j + 1, 0x7fff, neg})));  // NaN
    }
}

void lattice() {
    const auto z = integer(0), one = integer(1), u = step(), cap = ceiling_minus_step();
    gets(u, 0, false, normal(-160));
    CHECK(same(integer(imin), -power(31)));
    CHECK(same(integer(imax) + one, power(31)));
    CHECK(valid(cap) && lt(power(31), cap));
    CHECK(same(cap + -cap, z) && same(-(-cap), cap));
    CHECK(!valid(cap + u) && !valid((-cap) - u));
    CHECK(!valid(cap + error()) && !valid((-cap) - error()));  // even one bad endpoint refuses
    const auto p128 = power(-64) * power(-64);
    for (const auto& p : {p128, power(-96), power(-64), power(-32), one}) {
        const auto a = p - u, b = p + u;
        CHECK(lt(a, p) && lt(p, b) && lt(-b, -p) && lt(-p, -a));
        CHECK(same(a + u, p) && same(b - p, u) && same(b - u, p));
    }
    gets(p128 - u, 0, false, normal(-129, 0xffffffff00000000ull));
    gets(power(-96) - u, 0, false, normal(-97, ~W{}));
    gets(power(-64) - u, 0, false, normal(-64), true, true);
    CHECK(hull(error(umax), -(p128 - u), p128 - u));
    CHECK(same(error(0), z));
    const auto left = -u + error(), right = u + error();
    CHECK(le(left, right) && !lt(left, right) && !le(right, left));  // meet only at 0
    CHECK(!le(error(), error()) && !lt(error(), error()));
    CHECK(lt(-u, z) && lt(z, u) && !lt(u, u) && le(u, u));
}

void scaled_product_and_division() {
    const auto z = integer(0), one = integer(1), u = step(), cap = ceiling_minus_step();
    const auto two = integer(2), half = power(-1), p128 = power(-64) * power(-64);
    const auto low = one - u, high = one + u, two_u = u + u;
    // u^2 lives below the six-limb radix: retain its sign and whether it was nonzero.
    CHECK(hull(low * high, low, one));
    CHECK(hull((-low) * high, -one, -low));
    CHECK(hull(low * low, one - two_u, low));
    CHECK(hull(high * high, one + two_u, one + two_u + u));
    CHECK(hull(u * u, z, u) && hull(u * -u, -u, z));
    CHECK(same(cap * one, cap) && same((-cap) * z, z));
    CHECK(hull(cap * half, power(31) - u, power(31)));

    const auto k = integer(65536);
    const auto below = cap - integer(131071) * u;
    CHECK(hull((k - u) * (k - u), below, below + u));
    CHECK(!valid(k * k));                         // exact value == 2^32
    CHECK(!valid((k - u) * (k + u)));            // 2^32 - u^2: upper bound == 2^32
    CHECK(!valid((-k + u) * (k + u)));           // reflected lower bound == -2^32

    // (2^192 - 1)/(2^32 - 1) = 1 + 2^32 + ... + 2^160 in Q units.
    const auto geom = one + power(-32) + power(-64) + power(-96) + p128 + u;
    CHECK(same(divide(cap, umax), geom));
    CHECK(hull(divide(cap - u, umax), geom - u, geom));
    CHECK(hull(divide(u - cap, umax), -geom, u - geom));
    CHECK(hull(divide(-u, umax), -u, z));
    CHECK(hull(divide(error(3), 2), -two_u, two_u));
    CHECK(same(divide(cap, 1), cap) && same(divide(z, umax), z));
    const auto maxword = power(31) + integer(imax);
    CHECK(same(cap / maxword, geom));
    CHECK(hull((cap - u) / maxword, geom - u, geom));
    CHECK(same(cap / (-cap), -one) && same(u / u, one));
    CHECK(!valid(cap / u) && !valid(cap / low));

    // Asymmetric sign-crossing intervals; selecting just lo*lo and hi*hi is wrong.
    const auto radius = error() / u;
    CHECK(hull(radius, -one, one));
    const auto a = two * radius - one, c = integer(3) * radius + two;  // [-3,1], [-1,5]
    CHECK(hull(a * c, integer(-15), integer(5)));
    CHECK(hull(a * -c, integer(-5), integer(15)));
    const auto pos = integer(3) + radius;  // [2,4]
    CHECK(hull(integer(12) / pos, integer(3), integer(6)));
    CHECK(hull(integer(12) / -pos, integer(-6), integer(-3)));
    CHECK(hull(a / pos, -one - half, half) && hull(a / -pos, -half, one + half));
    CHECK(same(z / -pos, z));
}

void invalid_paths() {
    const auto z = integer(0), o = integer(1), u = step();
    const auto bad = from({j, bias + 32, false}), cap = ceiling_minus_step();
    for (const auto& denominator : {z, error(), error() + u, error() - u, bad}) {
        CHECK(!valid(o / denominator) && !valid(z / denominator));
    }
    for (const auto& x : {-bad, bad + z, z + bad, bad - z, z - bad, bad - bad,
                          bad * z, z * bad, bad / o, bad / bad, divide(bad, 1),
                          divide(o, 0), divide(z, 0), divide(bad, 0),
                          cap + error(), -cap + error()}) {  // only one endpoint overflows
        CHECK(!valid(x));
        CHECK(!le(x, cap) && !le(-cap, x) && !lt(x, cap) && !lt(-cap, x));
        CHECK(!valid(z * x) && !valid(z / x));
        no_pick(x);
        refuses(x);
    }
}

void nearest_edges() {
    const auto z = integer(0), u = step(), half = power(-1), one = integer(1);
    for (const int n : {0, 1, 16}) {
        const auto t = integer(n) + half;
        picks(t - u, n);           picks(-t + u, -n);
        picks(t, n + 1);           picks(-t, -n - 1);  // ties away, NOT to even
        picks(t + u + error(), n + 1);
        picks(-t - u + error(), -n - 1);
        no_pick(t + error());      no_pick(-t + error());
    }
    picks(z + error(), 0);
    const auto top = integer(imax) + half, bottom = integer(imin) - half;
    picks(top - u, imax);         picks(-top, imin);
    picks(bottom + u, imin);      picks(integer(imin) - u + error(), imin);
    no_pick(top);                 no_pick(bottom);
    no_pick(top + error());       no_pick(bottom + error());
    no_pick(power(31));           no_pick(-power(31) - one);
}

void rounding_cells() {
    const auto one = integer(1), u = step(), two_u = u + u;
    const auto above = one + two_u + error(), below = one - two_u + error();
    const auto t = one + power(-64), rollover = one - power(-65);
    const auto odd_tie = t + power(-63);
    for (bool neg : {false, true}) {
        auto sign = [neg](const Range& x) { return neg ? -x : x; };
        gets(sign(above), 0, !neg, normal(0, j, neg), true, false);
        gets(sign(below), 0, !neg, normal(0, j, neg), true, true);
        gets(sign(t - u), 0, false, normal(0, j, neg), true, false);
        gets(sign(t),     0, false, normal(0, j, neg), true, false);  // tie to even floor
        gets(sign(t + u), 0, false, normal(0, j + 1, neg), true, true);
        gets(sign(odd_tie), 0, false, normal(0, j + 2, neg), true, true);
        gets(sign(rollover), 0, false, normal(0, j, neg), true, true);  // renormalize
        gets(sign(rollover - u), 0, false, normal(-1, ~W{}, neg), true, false);
        refuses(sign(t + error()));        // rounded result undecidable
        refuses(sign(one + error()));      // same result, unknown PE and direction
        refuses(sign(one + u + error()));  // exact representable value at an endpoint
        refuses(sign(one - u + error()));
        // A binade carry remains certifiable at the top only if the carried exponent fits.
        gets(sign(rollover), 16383, false, normal(16383, j, neg), true, true);
        refuses(sign(rollover), 16384);
        // Tininess before rounding: the same carried significand that would produce
        // min-normal must refuse. Approaching min-normal from above is not tiny.
        refuses(sign(rollover), -16382);
        gets(sign(one + u), -16382, false, normal(-16382, j, neg), true, false);
    }
    gets(one, -16382, false, normal(-16382));
    gets(one,  16383, false, normal(16383));
    gets(u, -16222, false, normal(-16382));
    gets(u, 16543, false, normal(16383));  // shift alone does NOT determine overflow
    refuses(one, -16383);                 // subnormal excluded even if exact
    refuses(one, 16384);
    refuses(integer(2), std::numeric_limits<int>::max());
    refuses(u, std::numeric_limits<int>::min());
    refuses(error());                     // zero is possible, but not guaranteed
}
}  // namespace

int main() {
    conversion();
    lattice();
    scaled_product_and_division();
    invalid_paths();
    nearest_edges();
    rounding_cells();
}
