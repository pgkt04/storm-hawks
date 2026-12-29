#include "fp_log.hpp"

#include <bit>
#include <cstdint>
#include <cstdio>
#include <initializer_list>

namespace {
using pcode::F80;
using pcode::Status;
using Word = std::uint64_t;
constexpr Word unit = Word{1} << 63;

F80 raw(int exponent, Word sig, bool negative = false) {
    const unsigned se = (negative ? 0x8000u : 0u) | (sig ? static_cast<unsigned>(exponent + 16383) : 0u);
    F80 v{};
    for (unsigned i = 0; i < 8; ++i) v.bytes[i] = static_cast<pcode::u8>(sig >> (8 * i));
    v.bytes[8] = static_cast<pcode::u8>(se);
    v.bytes[9] = static_cast<pcode::u8>(se >> 8);
    return v;
}

bool logarithm(F80 y, F80 x, bool replace_x, const F80& expected, bool pe, bool up) {
    F80& out = replace_x ? x : y;
    bool rounded = !pe, incremented = !up;
    return pcode::fp_y_log2_x_rne(y, x, out, rounded, incremented) == Status::ok &&
           out.bytes == expected.bytes && rounded == pe && incremented == up;
}

bool powers(int k) {
    const auto x = raw(k, unit);
    const Word n = static_cast<Word>(k < 0 ? -k : k);
    // y = +/-3 * 2^e. Products are small integers times a power of two,
    // including the signed zero from log2(1). Exercise both output aliases.
    const Word product = 3 * n;
    const int top = product ? 63 - std::countl_zero(product) : 0;
    for (bool high : {false, true}) {
        const int e = high ? 16368 : -16382;
        const auto y = raw(e + 1, unit + (unit >> 1), high);
        const auto want = raw(e + top, product << (63 - top), high != (k < 0));
        if (!logarithm(y, x, high, want, false, false)) return false;
    }
    if (n < 3 || !(n & 1)) return true;
    // For each odd n>=3, choose a true halfway product in the top binade.
    // n * (unit + 2^(j-1)) / 2^j = n * 2^(63-j) + n/2. The integer
    // part is odd iff bit 1 of n is set, independent of the product sign.
    const int j = 63 - std::countl_zero(n);
    const auto y = raw(16383 - j, unit + (Word{1} << (j - 1)), true);
    const bool up = (n & 2) != 0;
    const auto want = raw(16383, (n << (63 - j)) + (n >> 1) + up, k > 0);
    return logarithm(y, x, k < 0, want, true, up);
}

bool exponentials() {
    // The linear term alone is just below a midpoint. At -97 and -98
    // the positive quadratic correction crosses it for x>0, but not x<0.
    for (int e : {-97, -98, -160, -161}) {
        for (bool neg : {false, true}) {
            auto x = raw(e, 0xd0059871f9c66b12ULL, neg);
            const bool up = !neg && e >= -98;
            const auto want = raw(e, 0x9030945e9108e6a5ULL + up, neg);
            bool rounded = false, incremented = !up;
            if (pcode::fp_f2xm1_rne(x, x, rounded, incremented) != Status::ok ||
                x.bytes != want.bytes || !rounded || incremented != up) return false;
        }
    }
    return true;
}

bool neighbors() {
    // x is the immediate predecessor or successor of 1. In each group
    // |y log2 x| is within 2^-52 ulp of a grid point (first two) or
    // midpoint (last two), on opposite sides. A rounded log is insufficient.
    struct Cell { bool below; Word y; int shift; Word result; bool up; };
    constexpr Cell cells[]{
        {false, 0xb1b668d94cf19dc4ULL, 62, 0x8031478f8fe9cd8fULL, false},
        {false, 0xbfde97d891a9bcc4ULL, 62, 0x8a67934bcb2de5a4ULL, true},
        {false, 0x98c9aa53b1182f10ULL, 63, 0xdc6d174cd8c2a038ULL, true},
        {false, 0xbf1e7a761fb5a280ULL, 62, 0x89dcfe6d2017451bULL, false},
        {true, 0xec1dfd136001ee4cULL, 63, 0xaa5290610af0ff78ULL, false},
        {true, 0xb9b3f376b65b21a8ULL, 63, 0x85f4d36779a2fc0aULL, true},
        {true, 0xb9dcd7386d113f00ULL, 63, 0x8612524b66b20ae0ULL, true},
        {true, 0xb312187b9d8ebbe2ULL, 63, 0x812c14ff354ae0c0ULL, false},
    };
    for (const auto& c : cells) {
        const auto x = c.below ? raw(-1, ~Word{0}) : raw(0, unit + 1);
        for (bool neg : {false, true}) {
            const int e = neg ? 16383 : -16382 + c.shift;
            const auto want = raw(e - c.shift, c.result, neg != c.below);
            if (!logarithm(raw(e, c.y, neg), x, neg, want, true, c.up)) return false;
            // Scaling down one more bit gives a tiny result. In-place
            // refusal must not clobber even the low bytes of the multiplier.
            auto y = raw(-16383 + c.shift, c.y, neg);
            const auto before = y;
            bool pe = neg, up = !neg;
            if (pcode::fp_y_log2_x_rne(y, x, y, pe, up) == Status::ok ||
                y.bytes != before.bytes || pe != neg || up == neg) return false;
        }
    }
    return true;
}
}  // namespace

int main() {
    for (int k = -16382; k <= 16383; ++k) {
        if (!powers(k)) {
            std::fprintf(stderr, "FYL2X exact or tie failure at x=2^%d\n", k);
            return 1;
        }
    }
    if (!exponentials()) {
        std::fputs("F2XM1 tiny midpoint failure\n", stderr);
        return 1;
    }
    if (!neighbors()) {
        std::fputs("FYL2X near-one rounding or refusal failure\n", stderr);
        return 1;
    }
    return 0;
}
