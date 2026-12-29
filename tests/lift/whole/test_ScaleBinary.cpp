// Invented binary80 encodings only. No machine, host FP, or client inputs.
#include "fp_scale.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using Word = std::uint64_t;
constexpr Word one = Word{1} << 63;
constexpr Word payload = 0xa50c000000000017ull;  // low bits would disappear at PC=24/53
constexpr unsigned bias = 16383, max_exp = 32766;
constexpr Status ok = Status::ok;

constexpr F80 enc(bool neg, unsigned exponent, Word sig) {
    F80 x{};
    for (unsigned i = 0; i < 8; ++i) x.bytes[i] = static_cast<u8>(sig >> (8*i));
    x.bytes[8] = static_cast<u8>(exponent);
    x.bytes[9] = static_cast<u8>((exponent >> 8) | (neg ? 0x80u : 0u));
    return x;
}

// Independent input construction: encode +/- n/4. The expected shift is
// obtained from the original numerator, not by decoding or shifting the F80.
constexpr F80 quarters(bool neg, unsigned n) {
    if (!n) return enc(neg, 0, 0);
    const unsigned bits = std::bit_width(n);
    return enc(neg, bias + bits - 3, Word{n} << (64 - bits));
}

constexpr F80 sentinel = enc(true, 0x23, 0x9999888877776666ull);

void check(const F80& x, const F80& p, Status want, const F80& expect = sentinel) {
    F80 out = sentinel;
    const auto got = fp_scale(x, p, out);
    if (got != want || out.bytes != expect.bytes) {
        std::fprintf(stderr, "scale mismatch: x se=%02x%02x, power se=%02x%02x; status %u vs %u\n",
                     unsigned(x.bytes[9]), unsigned(x.bytes[8]), unsigned(p.bytes[9]),
                     unsigned(p.bytes[8]), unsigned(got), unsigned(want));
        std::abort();
    }
}

void exact_and_boundaries() {
    const F80 x = enc(true, bias+17, payload);
    for (bool neg : {false, true}) {
        const auto scaled = [&](unsigned k) { return enc(true, neg ? bias+17-k : bias+17+k, payload); };
        check(x, enc(neg, 0, 0), ok, x);                      // +/- zero power
        check(x, enc(neg, 1, one+1), ok, x);                  // tiny nonzero power
        check(x, enc(neg, bias-1, ~Word{0}), ok, x);          // just below |1|
        check(x, enc(neg, bias, one), ok, scaled(1));         // exactly |1|
        check(x, enc(neg, bias, one+1), ok, scaled(1));       // just above |1|
        check(x, enc(neg, bias, ~Word{0}), ok, scaled(1));    // just below |2|
        check(x, quarters(neg, 8), ok, scaled(2));
        check(x, quarters(neg, 10), ok, scaled(2));           // 2.5, not nearest / floor
        check(x, quarters(neg, 14), ok, scaled(3));           // 3.5, distinguishes ties-even
    }

    // Exercise every feasible nonzero exponent displacement, each at the
    // last accepting and first refusing exponent, for both power signs.
    for (unsigned k = 1; k <= max_exp-1; ++k) {
        const bool xneg = (k & 1u) != 0;
        const unsigned n = 4*k + 3;                         // k + 3/4
        check(enc(xneg, max_exp-k, payload), quarters(false,n), ok, enc(xneg,max_exp,payload));
        check(enc(xneg, max_exp-k+1, payload), quarters(false,n), fp_arith_detail::overflow);
        check(enc(xneg, 1+k, payload), quarters(true,n), ok, enc(xneg,1,payload));
        check(enc(xneg, k, payload), quarters(true,n), fp_arith_detail::tiny);
    }
    for (unsigned k : {32766u, 32767u, 32768u}) {
        check(enc(false,1,one), quarters(false,4*k), fp_arith_detail::overflow);
        check(enc(false,max_exp,one), quarters(true,4*k), fp_arith_detail::tiny);
    }
    for (unsigned e : {15u, 31u, 63u, 64u, 255u, 16383u}) {
        for (bool pneg : {false, true}) {
            const F80 p = enc(pneg, bias+e, ~Word{0});
            check(x, p, pneg ? fp_arith_detail::tiny : fp_arith_detail::overflow);
            for (bool xneg : {false, true}) {
                const F80 zero = enc(xneg, 0, 0);
                check(zero, p, ok, zero);
            }
        }
    }
}

void invalid_classes_and_aliasing() {
    const F80 x = enc(true, bias, payload), z = enc(true, 0, 0);
    for (bool neg : {false, true}) {
        const std::array bad{
            enc(neg,0,1), enc(neg,0,one),                     // denormal / pseudo-denormal
            enc(neg,bias,0), enc(neg,max_exp,one-1),          // unnormals
            enc(neg,0x7fff,0), enc(neg,0x7fff,one-1),         // special with integer bit clear
            enc(neg,0x7fff,one), enc(neg,0x7fff,one+1),       // infinity / signaling NaN
            enc(neg,0x7fff,one | (one >> 1))};               // quiet NaN
        for (const F80& b : bad) {
            check(x, b, fp_arith_detail::unsupported);
            check(z, b, fp_arith_detail::unsupported);        // invalid power, even for x = -0
            check(b, z, fp_arith_detail::unsupported);        // invalid base despite identity power
        }
    }
    const F80 minus_three_quarters = quarters(true,3);
    F80 aliased = minus_three_quarters;
    if (fp_scale(x, aliased, aliased) != ok || aliased.bytes != x.bytes) std::abort();
    aliased = x;
    if (fp_scale(aliased, quarters(false,9), aliased) != ok ||
        aliased.bytes != enc(true,bias+2,payload).bytes) std::abort();
    aliased = quarters(false,8);  // 2 * 2^2 = 8, three-way alias
    if (fp_scale(aliased, aliased, aliased) != ok || aliased.bytes != quarters(false,32).bytes)
        std::abort();
    aliased = x;
    if (fp_scale(aliased, enc(false,max_exp,one), aliased) != fp_arith_detail::overflow ||
        aliased.bytes != x.bytes) std::abort();
}
}  // namespace

int main() {
    exact_and_boundaries();
    invalid_classes_and_aliasing();
}
