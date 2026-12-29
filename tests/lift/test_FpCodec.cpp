#include "fp_codec.hpp"

#include <initializer_list>

namespace {
using namespace pcode;

constexpr F80 ext(u16 sign_exp, std::uint64_t sig) {
    // Independent LE byte oracle using division, not native FP or reinterpretation.
    F80 out{};
    for (unsigned i = 0; i < 8; ++i) {
        out.bytes[i] = static_cast<u8>(sig % 256);
        sig /= 256;
    }
    out.bytes[8] = static_cast<u8>(sign_exp);
    out.bytes[9] = static_cast<u8>(sign_exp / 256);
    return out;
}

enum Fact : unsigned { den = 1, ix = 2, up = 4, before = 8, after = 16, ov = 32 };
constexpr unsigned mask(FpCodecFacts f) {
    return den * f.input_subnormal + ix * f.inexact + up * f.magnitude_up +
           before * f.tiny_before + after * f.tiny_after + ov * f.overflow;
}
constexpr FpCodecFacts poison{true, true, true, true, true, true};

constexpr bool check_exact() {
    struct Case { u32 bits; u16 exp; std::uint64_t sig; };
    constexpr Case cases[]{
        {0,          0,      0},
        {1,          0x3f6a, 0x8000000000000000ull},  // min subnormal
        {3,          0x3f6b, 0xc000000000000000ull},
        {0x00400000, 0x3f80, 0x8000000000000000ull},
        {0x007fffff, 0x3f80, 0xfffffe0000000000ull},  // max subnormal
        {0x00800000, 0x3f81, 0x8000000000000000ull},  // min normal
        {0x3f800000, 0x3fff, 0x8000000000000000ull},
        {0x41234567, 0x4002, 0xa345670000000000ull},
        {0x7f7fffff, 0x407e, 0xffffff0000000000ull},  // max finite
    };
    for (const auto c : cases) for (const u32 sign : {0u, 0x80000000u}) {
        const auto expected = ext(static_cast<u16>(c.exp | (sign >> 16)), c.sig);
        const F32 original{sign | c.bits};
        const bool den32 = c.bits != 0 && c.bits < 0x00800000u;
        F80 wide = ext(0xabcd, 0x21436587u);
        auto f = poison;
        if (fp_widen_observed(original, wide, f) != Status::ok ||
            wide.bytes != expected.bytes || mask(f) != den * den32) return false;
        F32 narrow{0x12345678u};
        f = poison;
        if (fp_narrow_observed(expected, narrow, f) != Status::ok || narrow.bits != original.bits ||
            mask(f) != (before + after) * den32) return false;
    }
    return true;
}

constexpr bool check_rounding() {
    struct Case { u16 exp; std::uint64_t sig; u32 mag; unsigned facts; };
    constexpr Case cases[]{
        // Canonical extended subnormals; extreme normal values; zero midpoint ± 1 extended ulp.
        {0, 1, 0, den | ix | before | after},
        {0, 0x7fffffffffffffffull, 0, den | ix | before | after},
        {1, 0x8000000000000000ull, 0, ix | before | after},
        {0x3f68, 0xffffffffffffffffull, 0, ix | before | after},
        {0x3f69, 0x8000000000000000ull, 0, ix | before | after},
        {0x3f69, 0x8000000000000001ull, 1, ix | up | before | after},
        {0x3f6a, 0xc000000000000000ull, 2, ix | up | before | after}, // 1.5 subnormal units
        // Midpoint between largest subnormal and least normal; tininess changes across rounding.
        {0x3f80, 0xfffffeffffffffffull, 0x007fffff, ix | before | after},
        {0x3f80, 0xffffff0000000000ull, 0x00800000, ix | up | before},
        {0x3f80, 0xffffff0000000001ull, 0x00800000, ix | up | before},
        // Around 1.0: nearest-even for both retained parities; sticky bit changes the tie.
        {0x3fff, 0x8000007fffffffffull, 0x3f800000, ix},
        {0x3fff, 0x8000008000000000ull, 0x3f800000, ix},
        {0x3fff, 0x8000008000000001ull, 0x3f800001, ix | up},
        {0x3fff, 0x8000018000000000ull, 0x3f800002, ix | up},
        {0x3fff, 0xffffff8000000000ull, 0x40000000, ix | up}, // carry to next binade
        // Overflow is decided after rounding; largest finite exact input already tested above.
        {0x407e, 0xffffff7fffffffffull, 0x7f7fffff, ix},
        {0x407e, 0xffffff8000000000ull, 0x7f800000, ix | up | ov},
        {0x407e, 0xffffff8000000001ull, 0x7f800000, ix | up | ov},
        {0x407f, 0x8000000000000000ull, 0x7f800000, ix | up | ov},
        {0x7ffe, 0xffffffffffffffffull, 0x7f800000, ix | up | ov},
    };
    for (const auto c : cases) for (const u32 sign : {0u, 0x80000000u}) {
        const auto source = ext(static_cast<u16>(c.exp | (sign >> 16)), c.sig);
        F32 dest{0x12345678u};
        auto f = poison;
        if (fp_narrow_observed(source, dest, f) != Status::ok || dest.bits != (sign | c.mag) ||
            mask(f) != c.facts) return false;
    }
    return true;
}

constexpr bool check_refusals() {
    const auto sentinel = ext(0x0123, 0xabcdeffedcbaull);
    for (u32 b : {0x7f800000u, 0xff800000u, 0x7f800001u, 0xffc00000u}) {
        auto f = poison;
        auto dst = sentinel;
        if (static_cast<u32>(fp_widen_observed(F32{b}, dst, f)) != 0x201 ||
            dst.bytes != sentinel.bytes || mask(f) != mask(poison)) return false;
    }
    struct Refusal { u16 sign_exp; std::uint64_t sig; u32 status; };
    constexpr Refusal cases[]{
        {0x7fff, 0x8000000000000000ull, 0x201},  // infinity
        {0xffff, 0x8000000000000001ull, 0x201},  // signaling NaN
        {0x7fff, 0xc000000000000000ull, 0x201},  // quiet NaN
        {0x8000, 0x8000000000000000ull, 0x202},  // pseudo-denormal
        {1,      0,                     0x202},  // unsupported unnormal, even with zero sig
        {0xbfff, 0x7fffffffffffffffull, 0x202},
        {0x7fff, 0,                     0x202},  // pseudo-infinity
        {0xffff, 1,                     0x202},  // pseudo-NaN
    };
    for (const auto c : cases) {
        F32 dst{0x89abcdefu};
        auto f = poison;
        if (static_cast<u32>(fp_narrow_observed(ext(c.sign_exp, c.sig), dst, f)) != c.status ||
            dst.bits != 0x89abcdefu || mask(f) != mask(poison)) return false;
    }
    return true;
}

constexpr bool check_value_api() {
    // A direct byte fixture guards against accidental shared endianness mistakes.
    constexpr F80 encoded{{0, 0, 0, 0, 0, 0x67, 0x45, 0xa3, 0x02, 0xc0}};
    F80 wide{};
    F32 narrow{};
    return fp_widen(F32{0xc1234567u}, wide) == Status::ok && wide.bytes == encoded.bytes &&
           fp_narrow(encoded, narrow) == Status::ok && narrow.bits == 0xc1234567u;
}

static_assert(check_exact(), "exact encodings and facts");
static_assert(check_rounding(), "RNE boundaries, signed zeros, tininess and overflow");
static_assert(check_refusals(), "unsupported inputs are failure-atomic");
static_assert(check_value_api(), "two-argument codec raw byte contract");
}  // namespace

int main() { return 0; }  // Synthetic checks above are evaluated by the compiler.
