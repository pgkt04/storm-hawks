// Invented dyadic numbers only. Expected encodings do not use host FP or codecs.
#include "fp_arith.hpp"

#include <cstdint>
#include <cstdio>
#include <initializer_list>

namespace {
using pcode::F80;
using pcode::FpOp;
using pcode::Status;
using Word = std::uint64_t;
constexpr Word unit = Word{1} << 63;
constexpr Word full = ~Word{0};

constexpr F80 raw(unsigned se, Word sig) {
    F80 v{};
    for (unsigned i = 0; i < 8; ++i) v.bytes[i] = static_cast<pcode::u8>(sig >> (8*i));
    v.bytes[8] = static_cast<pcode::u8>(se);
    v.bytes[9] = static_cast<pcode::u8>(se >> 8);
    return v;
}
constexpr F80 n(int exp, Word sig = unit, bool neg = false) {
    return raw(static_cast<unsigned>(exp + 16383) | (neg ? 0x8000u : 0u), sig);
}
constexpr F80 zero{}, minus_zero = raw(0x8000, 0), one = n(0);
constexpr FpOp add = FpOp::add, sub = FpOp::subtract, mul = FpOp::multiply;

bool value(const char* label, unsigned bits, FpOp op, F80 a, F80 b, F80 want,
           bool lost = false, bool incremented = false) {
    bool ix = !lost, up = !incremented;
    // Alias the destination with the RHS; compare all 80 bits, including the zero sign.
    const Status s = pcode::fp_calculate_rne(op, bits, a, b, b, ix, up);
    if (s == Status::ok && b.bytes == want.bytes && ix == lost && up == incremented) return true;
    std::fprintf(stderr, "%s (p=%u): status=%u, inexact=%d, incremented=%d\n",
                 label, bits, static_cast<unsigned>(s), int(ix), int(up));
    return false;
}

bool refused(const char* label, unsigned bits, FpOp op, F80 a, F80 b, unsigned want) {
    const F80 seed = raw(0x9271, 0xabcdef0123456789ULL);
    for (bool flag : {false, true}) {
        F80 dst = seed;
        bool ix = flag, up = !flag;
        const Status s = pcode::fp_calculate_rne(op, bits, a, b, dst, ix, up);
        if (static_cast<unsigned>(s) != want || dst.bytes != seed.bytes || ix != flag || up != !flag) {
            std::fprintf(stderr, "%s (p=%u): wrong refusal or mutated output\n", label, bits);
            return false;
        }
    }
    return true;
}

bool at_precision(unsigned p) {
    const Word q = Word{1} << (64 - p); // 1 ulp of target precision in the input significand
    const int k = static_cast<int>(p);
    return value("like signed zero", p, add, minus_zero, minus_zero, minus_zero) &&
           value("mixed signed zero", p, add, minus_zero, zero, zero) &&
           value("zero difference", p, sub, minus_zero, zero, minus_zero) &&
           value("self difference", p, sub, minus_zero, minus_zero, zero) &&
           value("exact cancellation", p, sub, n(-5000, full), n(-5000, full), zero) &&
           value("zero sign product", p, mul, minus_zero, n(-9000), minus_zero) &&
           value("half even", p, add, one, n(-k), one, true, false) &&
           value("half odd negative", p, add, n(0, unit+q, true), n(-k, unit, true),
                 n(0, unit+2*q, true), true, true) &&
           value("just past half", p, add, one, n(-k, unit+1), n(0, unit+q), true, true) &&
           value("borrow and renormalize", p, sub, one, n(-k-1, unit+1),
                 n(-1, Word{0}-q), true, false) &&
           value("distant addend below predecessor midpoint", p, sub, one, n(-10000), one, true, true) &&
           value("full input cancellation", p, sub, n(-10000, unit+1), n(-10000), n(-10063)) &&
           value("unbounded by single/double exponent", p, mul, n(7500), n(8500, unit, true),
                 n(16000, unit, true)) &&
           refused("pre-round tiny", p, mul, n(-16382), n(-1, full), 0x221) &&
           refused("normal exponent overflow", p, add, n(16383), n(16383), 0x222) &&
           refused("malformed operand not absorbed by zero", p, mul, zero, raw(1, 0), 0x220);
}

bool reduced(unsigned p) {
    const Word q = Word{1} << (64 - p);
    const Word half = q/2;
    // At 1, q/2 low-word units is exactly the reduced midpoint. Perturbations
    // smaller than half an extended ulp disappear if the result is rounded twice.
    return value("subtract just below odd midpoint", p, sub, n(0, unit+q+half), n(-100),
                 n(0, unit+q), true, false) &&
           // (1+a)(1+b)=1+a+b+ab, where a+b is the midpoint and 0<ab<2^-64.
           value("product just above even midpoint", p, mul, n(0, unit+1), n(0, unit+half-1),
                 n(0, unit+q), true, true) &&
           value("zero plus halfway odd", p, add, minus_zero, n(-14000, unit+q+half),
                 n(-14000, unit+2*q), true, true) &&
           value("zero minus halfway even", p, sub, zero, n(14000, unit+half),
                 n(14000, unit, true), true, false) &&
           value("rounding carries exponent", p, mul, n(12000, full), one,
                 n(12001), true, true) &&
           refused("rounding overflows at identity addition", p, add, n(16383, full), zero, 0x222);
}
} // namespace

int main() {
    for (unsigned p : {24u, 53u, 64u}) if (!at_precision(p)) return 1;
    for (unsigned p : {24u, 53u}) if (!reduced(p)) return 1;
    for (unsigned p : {0u, 32u, 52u, 63u, 65u})
        if (!refused("invalid precision", p, sub, one, one, 0x220)) return 1;
    return refused("invalid operation", 64, static_cast<FpOp>(9), zero, zero, 0x220) ? 0 : 1;
}
