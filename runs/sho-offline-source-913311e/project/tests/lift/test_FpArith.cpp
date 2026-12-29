// Synthetic numbers only. Compare all ten bytes; no host FP or codec.
#include "fp_arith.hpp"

#include <cstdio>
#include <iterator>

namespace {
using pcode::F80;
using pcode::Status;
using Word = std::uint64_t;
constexpr Word bit = Word{1} << 63;
constexpr Word full = ~Word{0};
constexpr Word one_half = 0xc000000000000000ULL;  // 1.5 at exponent zero

constexpr F80 raw(unsigned se, Word sig) {
    F80 x{};
    for (unsigned i = 0; i < 8; ++i) {
        x.bytes[i] = static_cast<pcode::u8>(sig);
        sig >>= 8;
    }
    x.bytes[8] = static_cast<pcode::u8>(se);
    x.bytes[9] = static_cast<pcode::u8>(se >> 8);
    return x;
}

constexpr F80 n(int e, Word sig = bit, bool negative = false) {
    return raw(static_cast<unsigned>(e + 16383) | (negative ? 0x8000u : 0u), sig);
}
constexpr F80 neg(int e, Word sig = bit) { return n(e, sig, true); }
constexpr F80 z{}, nz = raw(0x8000, 0), one = n(0), pred = n(-1, full);
constexpr F80 smallest = n(-16382), largest = n(16383, full);

struct Case {
    char op;
    F80 a, b, want;
    bool inexact = false, up = false;
};
constexpr Case cases[]{
    {'+', nz, nz, nz}, {'+', z, nz, z}, {'+', neg(0), nz, neg(0)},
    {'+', smallest, neg(-16382), z}, {'+', one, neg(0), z},
    {'*', nz, nz, z}, {'*', z, neg(0), nz}, {'*', nz, largest, nz},
    {'+', one, one, n(1)}, {'+', neg(0), neg(0), neg(1)},
    {'+', one, neg(-1, full), n(-64)}, {'+', pred, neg(0), neg(-64)},
    {'+', n(0, bit + 1), neg(0), n(-63)},
    {'+', n(-16319, bit + 1), neg(-16319), smallest},
    // A binary64 or binary32 intermediary would lose these low bits.
    {'+', one, n(-63), n(0, bit + 1)},
    {'+', one, n(-53, bit + 1), n(0, bit + 0x400), true},
    {'+', one, n(-24, bit + 1), n(0, bit + (Word{1} << 39)), true},
    // Nearest-even below/at/above midpoint, either sign and both parities.
    {'+', one, n(-65, full), one, true},
    {'+', one, n(-64), one, true},
    {'+', one, n(-64, bit + 1), n(0, bit + 1), true, true},
    {'+', neg(0, bit + 1), neg(-64), neg(0, bit + 2), true, true},
    {'+', n(0, full), n(-64), n(1), true, true},
    {'+', one, n(0, bit + 1), n(1), true},
    {'+', one, n(0, bit + 3), n(1, bit + 2), true, true},
    {'+', n(0, full), n(-63, bit + 1), n(1), true},
    // Immediately below 1 the spacing is halved; subtraction borrows.
    {'+', one, neg(-64), pred},
    {'+', one, neg(-65), one, true, true},
    {'+', one, neg(-65, bit + 1), pred, true},
    {'+', one, neg(-127, full), one, true, true},
    {'+', one, neg(-128), one, true, true},
    {'+', largest, smallest, largest, true},
    {'+', largest, neg(-16382), largest, true, true},
    // Product normalization, both tie parities, low partials and carries.
    {'*', smallest, one, smallest}, {'*', largest, neg(0), neg(16383, full)},
    {'*', neg(0, one_half), neg(0, one_half), n(1, 0x9000000000000000ULL)},
    {'*', n(0, bit + 1), n(0, bit + 1), n(0, bit + 2), true},
    {'*', n(0, bit + 1), neg(0, one_half), neg(0, one_half + 2), true, true},
    {'*', n(0, bit + 3), n(0, one_half), n(0, one_half + 4), true},
    {'*', n(0, bit + 1), n(0, full - 1), n(1), true, true},
    {'*', n(0, bit + 1), n(0, full), n(1), true},
    {'*', n(0, full), n(0, full), n(1, full - 1), true},
    {'*', n(8, 0xfffffffedcba9876ULL), n(-11, 0xffffffff87654321ULL),
          n(-2, 0xfffffffe641fdb98ULL), true, true},
};

struct Failure { char op; F80 a, b; unsigned status; };
constexpr Failure failures[]{
    {'+', raw(0, 1), one, 0x220}, {'*', raw(0x8000, bit), z, 0x220},
    {'+', raw(1, bit - 1), z, 0x220}, {'*', raw(0x4000, 0), z, 0x220},
    {'+', raw(0x7fff, bit), neg(0), 0x220}, {'*', raw(0xffff, full), z, 0x220},
    {'+', smallest, neg(-16382, bit + 1), 0x221},
    {'*', smallest, n(-1), 0x221}, {'*', smallest, pred, 0x221},
    {'+', largest, largest, 0x222}, {'+', largest, n(16383 - 64), 0x222},
    {'*', largest, n(1), 0x222}, {'*', n(16383, full - 1), n(0, bit + 1), 0x222},
};

bool check(char op, F80 a, F80 b, F80 expected, Status status, bool inexact, bool up) {
    const auto observe = op == '+' ? pcode::fp_add_rne : pcode::fp_mul_rne;
    const auto simple = op == '+' ? pcode::fp_add : pcode::fp_mul;
    const bool ok = status == Status::ok;
    F80 out = raw(0x4321, 0x123456789abcdef0ULL);
    const F80 before = out;
    bool lost = !inexact, raised = !up;
    if (observe(a, b, out, lost, raised) != status ||
        out.bytes != (ok ? expected : before).bytes ||
        lost != (ok ? inexact : !inexact) || raised != (ok ? up : !up)) return false;
    // Also check the contract wrapper with its destination aliasing an input.
    const F80 original = a;
    return simple(a, b, a) == status && a.bytes == (ok ? expected : original).bytes;
}
}  // namespace

int main() {
    for (std::size_t i = 0; i < std::size(cases); ++i) {
        const auto& c = cases[i];
        if (!check(c.op, c.a, c.b, c.want, Status::ok, c.inexact, c.up) ||
            !check(c.op, c.b, c.a, c.want, Status::ok, c.inexact, c.up)) {
            std::fprintf(stderr, "FpArith value case %zu failed\n", i);
            return 1;
        }
    }
    for (std::size_t i = 0; i < std::size(failures); ++i) {
        const auto& c = failures[i];
        const auto status = static_cast<Status>(c.status);
        if (!check(c.op, c.a, c.b, z, status, true, false) ||
            !check(c.op, c.b, c.a, z, status, false, true)) {
            std::fprintf(stderr, "FpArith refusal case %zu failed\n", i);
            return 1;
        }
    }
    std::printf("FpArith: %zu value, %zu refusal vectors, both orders, both APIs\n",
                std::size(cases), std::size(failures));
}
