#include "fp_angle.hpp"

#include <bit>
#include <cstdint>
#include <cstdio>

namespace {
using namespace pcode;
using Word = std::uint64_t;
constexpr Word unit = Word{1} << 63;
constexpr int bias = 16383;

// Independent little-endian construction: no use of backend pack or unpack.
constexpr F80 raw(Word sig, unsigned exp, bool negative = false) {
    F80 v{};
    for (unsigned i = 0; i != 8; ++i) v.bytes[i] = static_cast<u8>(sig >> (8*i));
    v.bytes[8] = static_cast<u8>(exp);
    v.bytes[9] = static_cast<u8>((exp >> 8) | (negative ? 0x80u : 0u));
    return v;
}

// n is a positive integer; encode n * 2^shift, preserving every input bit.
constexpr F80 component(Word n, int shift, bool negative) {
    const int lz = std::countl_zero(n);
    return raw(n << lz, bias + shift + 63 - lz, negative);
}

struct Rounded { Word sig; int exponent; bool incremented; };
struct RatioCase { Word y, x; Rounded positive_x, negative_x; };
// Constructed solely from invented rational pairs; see angle_oracle.py for
// enclosures. 'Below' and 'above' are relative to the exact rounding threshold,
// not to the rounded result. Each such input misses its target by <2^-48 ulp.
constexpr RatioCase cases[] = {
    {0x0000000000000001ULL, 0x0000000000000001ULL, {0xc90fdaa22168c235ULL, -1, true}, {0x96cbe3f9990e91a8ULL,  1, true}},  // diagonal
    {0x0000000000000001ULL, 0x0000000000000002ULL, {0xed63382b0dda7b45ULL, -2, false}, {0xab63739cbfad72ccULL,  1, false}},  // half ratio
    {0x0000000000000002ULL, 0x0000000000000001ULL, {0x8db70c975df22363ULL,  0, false}, {0x82345456726fb083ULL,  1, false}},  // double ratio
    {0x7fffffffffffffffULL, 0x8000000000000000ULL, {0xc90fdaa22168c234ULL, -1, true}, {0x96cbe3f9990e91a8ULL,  1, true}},  // below diagonal
    {0x8000000000000000ULL, 0x7fffffffffffffffULL, {0xc90fdaa22168c236ULL, -1, true}, {0x96cbe3f9990e91a7ULL,  1, false}},  // above diagonal
    {0xece5a9a137559f6bULL, 0xfe4aa3da355d09bbULL, {0xc000000000000000ULL, -1, false}, {0x990fdaa22168c235ULL,  1, true}},  // even midpoint below
    {0x0346596f2a30f3b9ULL, 0x0383e7f741a0ade6ULL, {0xc000000000000001ULL, -1, true}, {0x990fdaa22168c235ULL,  1, true}},  // even midpoint above
    {0xdba7498bbc5f3519ULL, 0xebc82257218ad89aULL, {0xc000000000000001ULL, -1, false}, {0x990fdaa22168c234ULL,  1, false}},  // odd midpoint below
    {0xa08b18aa6a394230ULL, 0xac54d83e88a5bcb7ULL, {0xc000000000000002ULL, -1, true}, {0x990fdaa22168c234ULL,  1, false}},  // odd midpoint above
    {0xed0a55c69d202cb3ULL, 0xfe7201557884d888ULL, {0xc000000000000000ULL, -1, true}, {0x990fdaa22168c235ULL,  1, true}},  // exact grid point below
    {0x164e784792cc15f9ULL, 0x17f1c484a5ba7c1dULL, {0xc000000000000000ULL, -1, false}, {0x990fdaa22168c235ULL,  1, true}},  // exact grid point above
    {0x6bf2542b448b983fULL, 0xc5984cae9827657aULL, {0xffffffffffffffffULL, -2, false}, {0xa90fdaa22168c235ULL,  1, true}},  // binade transition below
    {0x232c366a48bb0354ULL, 0x406219bc8f042c39ULL, {0x8000000000000000ULL, -1, true}, {0xa90fdaa22168c235ULL,  1, true}},  // binade transition above
    {0x4ec5b4670ce430e5ULL, 0x6972c868cd1fc7c1ULL, {0xa43f6a8885a308d1ULL, -1, false}, {0xa000000000000000ULL,  1, false}},  // negative-x midpoint below
    {0x9be8938e5ffc61b3ULL, 0xd0b4e54b68bd2de4ULL, {0xa43f6a8885a308d1ULL, -1, false}, {0xa000000000000001ULL,  1, true}},  // negative-x midpoint above
};

bool verify(const F80& y, const F80& x, const F80& expected, bool pe, bool inc) {
    F80 out = raw(0x8959d7235a634617ULL, 0x3579, true);
    bool inexact = !pe, incremented = !inc;
    if (fp_atan2_rne(y, x, out, inexact, incremented) == Status::ok &&
        out.bytes == expected.bytes && inexact == pe && incremented == inc) return true;
    std::fprintf(stderr, "atan2: expected/got bytes (MSB first): ");
    for (const F80* v : {&expected, static_cast<const F80*>(&out)}) {
        for (unsigned i = 10; i != 0; --i) std::fprintf(stderr, "%02x", unsigned(v->bytes[i-1]));
        std::fputc(' ', stderr);
    }
    std::fprintf(stderr, "PE/inc: expected %d/%d got %d/%d\n", pe, inc, inexact, incremented);
    return false;
}

bool ratios() {
    for (const auto& c : cases) for (bool ys : {false, true}) for (bool xs : {false, true}) {
        const Rounded& r = xs ? c.negative_x : c.positive_x;
        const F80 expected = raw(r.sig, bias + r.exponent, ys);
        for (int shift : {-16200, 0, 16200}) {
            if (!verify(component(c.y, shift, ys), component(c.x, shift, xs), expected,
                        true, r.incremented)) {
                std::fprintf(stderr, "case %u, y-/x- %d/%d, shift %d\n",
                             unsigned(&c - cases), ys, xs, shift);
                return false;
            }
        }
    }
    return true;
}

bool quotient_thresholds() {
    // Same significands and one exponent step: the cubic correction
    // reverses RNE in the first pair, and reverses only C1 in the second.
    struct Row { Word y; int gap; Word sig; bool inc; };
    constexpr Row data[] = {
        {0xeaaaaaaaaaaaaab0ULL, 64, 0xeaaaaaaaaaaaaaaaULL, false},
        {0xeaaaaaaaaaaaaab0ULL, 65, 0xeaaaaaaaaaaaaaabULL, true},
        {0xd55555555555555aULL, 63, 0xd555555555555555ULL, true},
        {0xd55555555555555aULL, 64, 0xd555555555555555ULL, false},
    };
    constexpr F80 x = raw(unit+3, bias);
    for (const auto& r : data) for (bool ys : {false, true}) {
        if (!verify(raw(r.y, bias-r.gap, ys), x, raw(r.sig, bias-r.gap, ys), true, r.inc))
            return false;
    }
    return true;
}

bool axes() {
    constexpr Word rounded_pi_sig = 0xc90fdaa22168c235ULL;
    // A tiny negative x with |x/y| just either side of the rounded pi/2
    // offset: same result bytes, opposite C1, including on reflection.
    for (bool ys : {false, true}) {
        const F80 y = raw(unit, bias, ys), expected = raw(rounded_pi_sig, bias, ys);
        if (!verify(y, raw(0xe000000000000000ULL, bias-66, true), expected, true, true) ||
            !verify(y, raw(0xf000000000000000ULL, bias-66, true), expected, true, false))
            return false;
    }
    for (bool ys : {false, true}) for (bool xs : {false, true}) {
        const F80 zy = raw(0, 0, ys), zx = raw(0, 0, xs);
        const F80 y = raw(unit, bias, ys), x = raw(unit, bias, xs);
        if (!verify(y, zx, raw(rounded_pi_sig, bias, ys), true, true)) return false;
        const F80 expected = xs ? raw(rounded_pi_sig, bias+1, ys) : zy;
        if (!verify(zy, x, expected, xs, xs) || !verify(zy, zx, expected, xs, xs)) return false;
    }
    return true;
}

bool refused(const F80& y, const F80& x) {
    const F80 sentinel = raw(0xe1fda9f372dd6743ULL, bias+13, true);
    for (bool init : {false, true}) {
        F80 out = sentinel;
        bool pe = init, inc = !init;
        if (fp_atan2_rne(y, x, out, pe, inc) == Status::ok || out.bytes != sentinel.bytes ||
            pe != init || inc != !init) return false;
    }
    return true;
}

bool proof_limit() {
    // The true angles lie on opposite sides of the same binary80 value,
    // both closer than one Q160 unit. A Q160 angle alone cannot certify C1;
    // a future stronger proof may accept, but must agree even on the flag.
    struct Row { Word y, x; bool inc; };
    constexpr Row rows[] = {
        {0x552dd92beee13cdbULL, 0x9da5e532e0d11171ULL, true},
        {0x812643d54b8f903cULL, 0xef0714b3ffe45d87ULL, false},
    };
    const F80 sentinel = raw(0xa13bb8cab34c14d8ULL, 0x3ab1);
    for (const auto& r : rows) for (bool ys : {false, true}) for (bool init : {false, true}) {
        F80 out = sentinel;
        bool pe = init, inc = !init;
        const auto status = fp_atan2_rne(component(r.y, 0, ys), component(r.x, -66, true), out, pe, inc);
        if (status == Status::ok) {
            if (out.bytes != raw(0xc90fdaa22168c235ULL, bias, ys).bytes || !pe || inc != r.inc)
                return false;
        } else if (out.bytes != sentinel.bytes || pe != init || inc != !init) return false;
    }
    return true;
}

bool refusals() {
    const F80 zero = raw(0, 0), one = raw(unit, bias);
    for (const F80 v : {raw(1, 0), raw(unit, 0), raw(0, bias), raw(unit-1, bias),
                        raw(unit, 0x7fff), raw(unit|1, 0x7fff, true), raw(0, 0x7fff)}) {
        // Invalid classes must not be hidden by axis shortcuts.
        for (const F80 other : {zero, one})
            if (!refused(other, v) || !refused(v, other)) return false;
    }
    // Nonzero angle far smaller than the smallest permitted normal output.
    return refused(raw(unit, 1, true), raw(~Word{0}, 0x7ffe));
}
}  // namespace

int main() {
    if (!ratios() || !quotient_thresholds() || !axes()) return 1;
    if (refusals() && proof_limit()) return 0;
    std::fputs("atan2 refusal or sub-Q160 proof-limit check failed\n", stderr);
    return 1;
}
