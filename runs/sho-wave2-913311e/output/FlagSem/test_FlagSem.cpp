#include "flags.hpp"

#include <cstdio>

namespace {
using namespace pcode;
using F = Flags;

constexpr bool exact(const F& flags, u16 defined, u16 values) {
    return flags.defined_mask() == defined && flags.read(defined) == values;
}

constexpr bool hook_transitions() {
    F f;
    if (f.defined_mask() != 0 || f.read(F::af).has_value()) return false;
    f.add_adjust_flag({}, 0x7fffffff, 1);
    if (!exact(f, F::af, F::af) || f.read(F::cf | F::af).has_value()) return false;
    f.add_adjust_flag({}, 0xffffff00, 0x100);
    if (!exact(f, F::af, 0)) return false;

    // AF-only hook cannot overwrite other defined flags or set undefined ones.
    f.add<u32>(0x80000000u, 0x80000000u);
    constexpr u16 other = F::cf | F::of | F::zf | F::pf;
    f.add_adjust_flag({}, 0x0f, 0x01);
    if (!exact(f, F::arithmetic, other | F::af)) return false;
    f.add_adjust_flag({}, 0x07, 0x08);
    if (!exact(f, F::arithmetic, other)) return false;

    f.imul_from_halves<u32>(0x80000000u, 0);
    if (f.read(F::af).has_value() || f.read(F::zf).has_value()) return false;
    f.add_adjust_flag({}, 0x123a, 0x26);
    if (!exact(f, F::cf | F::of | F::af, F::cf | F::of | F::af)) return false;
    if (f.read(F::af | F::sf).has_value() || f.read(0x200).has_value()) return false;
    f.add<u32>(0, 0);
    return exact(f, F::arithmetic, F::zf | F::pf);
}
static_assert(hook_transitions());

template<class T>
constexpr bool wide_edges() {
    constexpr T max = std::numeric_limits<T>::max();
    constexpr T sign = max / 2 + T{1};
    F f;
    f.add(max, T{1});
    if (!exact(f, F::arithmetic, F::cf | F::pf | F::af | F::zf)) return false;
    f.add(static_cast<T>(sign - 1), T{1});
    if (!exact(f, F::arithmetic, F::of | F::sf | F::af | F::pf)) return false;
    f.add(sign, sign);
    if (!exact(f, F::arithmetic, F::cf | F::of | F::zf | F::pf)) return false;
    f.add(T{0xf0}, T{0x10});  // 0x100: parity considers only the low byte.
    if (!exact(f, F::arithmetic, F::pf)) return false;

    constexpr u16 both = F::cf | F::of;
    f.imul_from_halves(sign, max); // Most negative representable result.
    if (!exact(f, both, 0)) return false;
    f.imul_from_halves(sign, T{0}); // Same low half, actually positive.
    if (!exact(f, both, both)) return false;
    f.imul_from_halves(static_cast<T>(sign - 1), T{0});
    if (!exact(f, both, 0)) return false;
    f.imul_from_halves(static_cast<T>(sign - 1), max);
    if (!exact(f, both, both)) return false;
    f.imul_from_halves(T{0}, T{1});
    return exact(f, both, both);
}
static_assert(wide_edges<u16>() && wide_edges<u32>() && wide_edges<std::uint64_t>());

// Reference arithmetic on small signed ints, not host CPU status flags.
constexpr int signed_byte(unsigned n) {
    return n < 128 ? static_cast<int>(n) : static_cast<int>(n) - 256;
}
constexpr bool even_byte(unsigned n) {
    bool even = true;
    for (unsigned bit = 1; bit <= 128; bit *= 2)
        if (n & bit) even = !even;
    return even;
}

bool byte_pairs() {
    F flags;
    for (unsigned a = 0; a < 256; ++a) {
        for (unsigned b = 0; b < 256; ++b) {
            const unsigned sum = a + b;
            const unsigned low = sum % 256;
            const int signed_sum = signed_byte(a) + signed_byte(b);
            const u16 expected = static_cast<u16>((sum > 255 ? F::cf : 0) |
                (even_byte(low) ? F::pf : 0) | ((a ^ b ^ low) & F::af) |
                (low == 0 ? F::zf : 0) | (signed_byte(low) < 0 ? F::sf : 0) |
                (signed_sum < -128 || signed_sum > 127 ? F::of : 0));
            flags.add(static_cast<u8>(a), static_cast<u8>(b));
            if (!exact(flags, F::arithmetic, expected)) {
                std::fprintf(stderr, "ADD8 flag mismatch: a=%u b=%u expected=%u\n",
                             a, b, static_cast<unsigned>(expected));
                return false;
            }
            flags.add_adjust_flag({}, a, b);
            if (!exact(flags, F::arithmetic, expected)) {
                std::fprintf(stderr, "AF hook mismatch: a=%u b=%u\n", a, b);
                return false;
            }

            const int product = signed_byte(a) * signed_byte(b);
            const u16 halves = static_cast<u16>(product);
            flags.imul_from_halves(static_cast<u8>(halves), static_cast<u8>(halves >> 8));
            constexpr u16 both = F::cf | F::of;
            const u16 overflow = product < -128 || product > 127 ? both : 0;
            if (!exact(flags, both, overflow) || flags.read(F::sf).has_value() ||
                flags.read(F::pf).has_value() || flags.read(F::af).has_value() ||
                flags.read(F::zf).has_value() || flags.read(F::cf | F::sf).has_value()) {
                std::fprintf(stderr, "IMUL8 flag mismatch: a=%u b=%u product=%d\n",
                             a, b, product);
                return false;
            }
        }
    }
    return true;
}
} // namespace

int main() { return byte_pairs() ? 0 : 1; }
