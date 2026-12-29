#include "fp64_codec.hpp"

#include <initializer_list>

namespace {
using namespace pcode;
using u64 = std::uint64_t;

constexpr F80 ext(u32 sign_exp, u64 sig) {
    // Independent LE byte oracle using division.
    F80 out{};
    for (unsigned i = 0; i < 8; ++i) {
        out.bytes[i] = static_cast<u8>(sig % 256);
        sig /= 256;
    }
    out.bytes[8] = static_cast<u8>(sign_exp % 256);
    out.bytes[9] = static_cast<u8>(sign_exp / 256);
    return out;
}

enum Fact : unsigned { den = 1, ix = 2, up = 4, before = 8, after = 16, ov = 32 };
constexpr unsigned mask(FpCodecFacts f) {
    return den * f.input_subnormal + ix * f.inexact + up * f.magnitude_up +
           before * f.tiny_before + after * f.tiny_after + ov * f.overflow;
}
constexpr FpCodecFacts poison{true, true, true, true, true, true};
constexpr u64 sign64 = 0x8000000000000000ull;

struct Narrow { u32 exp; u64 sig; u64 mag; unsigned facts; };
struct Widen { u64 mag; u32 exp; u64 sig; unsigned facts; };

constexpr bool narrows(Narrow c) {
    for (const bool negative : {false, true}) {
        const auto source = ext(c.exp + (negative ? 0x8000u : 0u), c.sig);
        const u64 expected = c.mag + (negative ? sign64 : 0u);
        F64 out{0x123456789abcdef0ull}, plain{~expected};
        auto f = poison;
        if (fp_narrow_observed(source, out, f) != Status::ok || out.bits != expected ||
            mask(f) != c.facts || fp_narrow(source, plain) != Status::ok ||
            plain.bits != expected) return false;
    }
    return true;
}

constexpr bool widens(Widen c) {
    for (const bool negative : {false, true}) {
        const F64 source{c.mag + (negative ? sign64 : 0u)};
        const auto expected = ext(c.exp + (negative ? 0x8000u : 0u), c.sig);
        F80 out = ext(0xabcd, 0x21436587u), plain = out;
        F64 back{~source.bits};
        auto f = poison;
        if (fp_widen_observed(source, out, f) != Status::ok || out.bytes != expected.bytes ||
            mask(f) != c.facts || fp_widen(source, plain) != Status::ok ||
            plain.bytes != expected.bytes || fp_narrow(out, back) != Status::ok ||
            back.bits != source.bits) return false;
    }
    return true;
}

// Exact encodings.
static_assert(widens({0, 0, 0, 0}));
static_assert(widens({1, 0x3bcd, 0x8000000000000000ull, den}));                      // min subnormal
static_assert(widens({0x000fffffffffffffull, 0x3c00, 0xfffffffffffff000ull, den}));  // max subnormal
static_assert(widens({0x0010000000000000ull, 0x3c01, 0x8000000000000000ull, 0}));    // min normal
static_assert(widens({0x3ff0000000000000ull, 0x3fff, 0x8000000000000000ull, 0}));
static_assert(widens({0x7fefffffffffffffull, 0x43fe, 0xfffffffffffff800ull, 0}));    // max finite

// Rounding to zero, and the tie at half the least subnormal.
static_assert(narrows({0, 1, 0, den | ix | before | after}));
static_assert(narrows({1, 0x8000000000000000ull, 0, ix | before | after}));
static_assert(narrows({0x3bcb, 0xffffffffffffffffull, 0, ix | before | after}));
static_assert(narrows({0x3bcc, 0x8000000000000000ull, 0, ix | before | after}));
// Rounding first to 53 bits would lose this sticky bit and return zero.
static_assert(narrows({0x3bcc, 0x8000000000000001ull, 1, ix | up | before | after}));
static_assert(narrows({0x3bcd, 0xc000000000000000ull, 2, ix | up | before | after}));
// Largest subnormal / least normal.
static_assert(narrows({0x3c00, 0xfffffffffffff7ffull, 0x000fffffffffffffull, ix | before | after}));
static_assert(narrows({0x3c00, 0xfffffffffffff800ull, 0x0010000000000000ull, ix | up | before}));
// Around 1: both retained parities, sticky bit, binade carry.
static_assert(narrows({0x3fff, 0x8000000000000400ull, 0x3ff0000000000000ull, ix}));
static_assert(narrows({0x3fff, 0x8000000000000401ull, 0x3ff0000000000001ull, ix | up}));
static_assert(narrows({0x3fff, 0x8000000000000c00ull, 0x3ff0000000000002ull, ix | up}));
static_assert(narrows({0x3fff, 0xfffffffffffffc00ull, 0x4000000000000000ull, ix | up}));
// Overflow is decided after rounding.
static_assert(narrows({0x43fe, 0xfffffffffffffbffull, 0x7fefffffffffffffull, ix}));
static_assert(narrows({0x43fe, 0xfffffffffffffc00ull, 0x7ff0000000000000ull, ix | up | ov}));
static_assert(narrows({0x43ff, 0x8000000000000000ull, 0x7ff0000000000000ull, ix | up | ov}));
static_assert(narrows({0x7ffe, 0xffffffffffffffffull, 0x7ff0000000000000ull, ix | up | ov}));

constexpr bool refuses_widen(u64 bits) {
    const auto sentinel = ext(0x0123, 0xabcdeffedcbaull);
    auto out = sentinel;
    auto f = poison;
    return static_cast<u32>(fp_widen_observed(F64{bits}, out, f)) == 0x201 &&
           out.bytes == sentinel.bytes && mask(f) == mask(poison);
}
static_assert(refuses_widen(0x7ff0000000000000ull));  // infinities
static_assert(refuses_widen(0xfff0000000000000ull));
static_assert(refuses_widen(0x7ff0000000000001ull));  // signaling NaN
static_assert(refuses_widen(0xfff8000000000000ull));  // quiet NaN

constexpr bool refuses_narrow(u32 sign_exp, u64 sig, u32 status) {
    F64 out{0x89abcdef01234567ull};
    auto f = poison;
    return static_cast<u32>(fp_narrow_observed(ext(sign_exp, sig), out, f)) == status &&
           out.bits == 0x89abcdef01234567ull && mask(f) == mask(poison);
}
static_assert(refuses_narrow(0x7fff, 0x8000000000000000ull, 0x201));  // infinity
static_assert(refuses_narrow(0xffff, 0x8000000000000001ull, 0x201));  // signaling NaN
static_assert(refuses_narrow(0x7fff, 0xc000000000000000ull, 0x201));  // quiet NaN
static_assert(refuses_narrow(0x8000, 0x8000000000000000ull, 0x202));  // pseudo-denormal
static_assert(refuses_narrow(1, 0, 0x202));                           // unnormal
static_assert(refuses_narrow(0xbfff, 0x7fffffffffffffffull, 0x202));
static_assert(refuses_narrow(0x7fff, 0, 0x202));                      // pseudo-infinity
static_assert(refuses_narrow(0xffff, 1, 0x202));                      // pseudo-NaN

// Every finite binary32 is exact in binary64: both codecs must agree on it.
constexpr bool agrees_with_f32(u32 bits) {
    F80 wide{}, again{};
    F64 middle{};
    F32 back{~bits};
    auto f = poison;
    return fp_widen(F32{bits}, wide) == Status::ok &&
           fp_narrow_observed(wide, middle, f) == Status::ok && mask(f) == 0 &&
           fp_widen(middle, again) == Status::ok && again.bytes == wide.bytes &&
           fp_narrow(again, back) == Status::ok && back.bits == bits;
}

constexpr Narrow narrow_vectors[]{
#define NARROW(...) {__VA_ARGS__},
#define WIDEN(...)
#include "fp64_vectors.inc"
#undef NARROW
#undef WIDEN
};
constexpr Widen widen_vectors[]{
#define NARROW(...)
#define WIDEN(...) {__VA_ARGS__},
#include "fp64_vectors.inc"
#undef NARROW
#undef WIDEN
};
}  // namespace

int main() {
    for (const auto& c : narrow_vectors) if (!narrows(c)) return 1;
    for (const auto& c : widen_vectors) if (!widens(c)) return 2;
    for (u32 magnitude = 0; magnitude < 0x7f800000u; magnitude += 65521u)
        if (!agrees_with_f32(magnitude) || !agrees_with_f32(magnitude | 0x80000000u)) return 3;
    return 0;
}
