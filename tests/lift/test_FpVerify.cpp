// Independent Fraction oracle data, raw encodings only. No client dependencies.
#include "fp_arith.hpp"
#include "fp_codec.hpp"

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <iterator>

namespace {
using namespace pcode;

enum class Op { widen, narrow, add, mul };
struct Raw {
    u16 se;
    std::uint64_t sig;
    bool operator==(const Raw&) const = default;
};
struct Case {
    Op op;
    Raw a, b, result;
    u32 status, flags;
};
constexpr Case cases[] = {
#include "fp_vectors.inc"
};

F80 extended(Raw value) {
    F80 x{};
    for (unsigned i = 0; i < 8; ++i) x.bytes[i] = static_cast<u8>(value.sig >> (8 * i));
    x.bytes[8] = static_cast<u8>(value.se);
    x.bytes[9] = static_cast<u8>(value.se >> 8);
    return x;
}

Raw raw(const F80& x) {
    Raw value{static_cast<u16>(x.bytes[8] | (x.bytes[9] << 8)), 0};
    for (unsigned i = 0; i < 8; ++i) value.sig |= std::uint64_t{x.bytes[i]} << (8 * i);
    return value;
}

std::ostream& operator<<(std::ostream& os, Raw x) {
    return os << std::hex << std::setfill('0') << std::setw(4) << x.se << ':'
              << std::setw(16) << x.sig;
}

bool binary(Op op) { return op == Op::add || op == Op::mul; }

u32 mask(const FpCodecFacts& f) {
    return static_cast<u32>(f.inexact | (f.magnitude_up << 1) | (f.input_subnormal << 2) |
                            (f.tiny_before << 3) | (f.tiny_after << 4) | (f.overflow << 5));
}

bool check(std::size_t i, bool reverse, bool observed, bool diagnose) {
    const Case& c = cases[i];
    const Raw a = reverse ? c.b : c.a;
    const Raw b = reverse ? c.a : c.b;
    // On success start with the complement of every expected output bit.
    // On refusal require the destination and observation fields to stay intact.
    const Raw seed = c.op == Op::narrow
        ? Raw{0, static_cast<u32>(~c.result.sig)}
        : Raw{static_cast<u16>(~c.result.se), ~c.result.sig};
    const auto f0 = ~c.flags & (binary(c.op) ? 3u : 63u);
    FpCodecFacts f{bool(f0 & 4), bool(f0 & 1), bool(f0 & 2),
                   bool(f0 & 8), bool(f0 & 16), bool(f0 & 32)};
    Raw got;
    Status status;
    if (c.op == Op::narrow) {
        F32 dst{static_cast<u32>(seed.sig)};
        status = observed ? fp_narrow_observed(extended(a), dst, f)
                          : fp_narrow(extended(a), dst);
        got = {0, dst.bits};
    } else {
        F80 dst = extended(seed);
        if (c.op == Op::widen) {
            const F32 src{static_cast<u32>(a.sig)};
            status = observed ? fp_widen_observed(src, dst, f) : fp_widen(src, dst);
        } else if (c.op == Op::add) {
            status = observed ? fp_add_rne(extended(a), extended(b), dst, f.inexact, f.magnitude_up)
                              : fp_add(extended(a), extended(b), dst);
        } else {
            status = observed ? fp_mul_rne(extended(a), extended(b), dst, f.inexact, f.magnitude_up)
                              : fp_mul(extended(a), extended(b), dst);
        }
        got = raw(dst);
    }
    const Raw expected = c.status ? seed : c.result;
    const auto flags = c.status || !observed ? f0 : c.flags;
    if (static_cast<u32>(status) == c.status && got == expected && mask(f) == flags) return true;
    if (diagnose) {
        constexpr const char* names[] = {"widen", "narrow", "add", "mul"};
        std::cerr << "fp_vectors.inc:" << std::dec << (i + 1) << ' '
                  << names[static_cast<unsigned>(c.op)] << (observed ? " observed" : " value")
                  << " a=" << a << " b=" << b << " expected=" << expected << '/' << c.status
                  << '/' << flags << " got=" << got << '/' << static_cast<u32>(status)
                  << '/' << mask(f) << '\n';
    }
    return false;
}
}  // namespace

int main() {
    std::size_t checks = 0, failures = 0, reversed = 0, refusals = 0;
    for (std::size_t i = 0; i < std::size(cases); ++i) {
        const Case& c = cases[i];
        for (bool reverse : {false, true}) {
            if (reverse && (!binary(c.op) || c.a == c.b)) continue;
            reversed += reverse;
            refusals += c.status != 0;
            for (bool observed : {false, true}) {
                ++checks;
                if (!check(i, reverse, observed, failures < 12)) ++failures;
            }
        }
    }
    std::cout << "{\"rows\":" << std::size(cases) << ",\"reversed\":" << reversed
              << ",\"ordered_refusals_expected\":" << refusals << ",\"checks\":" << checks
              << ",\"failures\":" << failures << "}\n";
    return failures ? 1 : 0;
}
