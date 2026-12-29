#include "fp_sqrt.hpp"

#include <cstdint>
#include <cstdio>

namespace {
using Word = std::uint64_t;
constexpr Word one = Word{1} << 63;
constexpr Word last = ~Word{0};
constexpr unsigned precisions[]{24, 53, 64};

pcode::F80 raw(unsigned exp, Word sig) {
    pcode::F80 v{};
    for (unsigned i = 0; i < 8; ++i) v.bytes[i] = static_cast<pcode::u8>(sig >> (8 * i));
    v.bytes[8] = static_cast<pcode::u8>(exp);
    v.bytes[9] = static_cast<pcode::u8>(exp >> 8);
    return v;
}

// Compare the backend directly with constructed roots, without a second root algorithm.
bool expect(unsigned p, unsigned exp, Word sig, unsigned root_exp, Word floor_sig, bool pe, bool up) {
    const bool carry = up && floor_sig == (last << (64 - p));
    const auto result = raw(root_exp + carry, carry ? one : floor_sig + (Word{up} << (64 - p)));
    pcode::F80 out{};
    bool actual_pe = !pe, actual_up = !up;
    if (pcode::fp_sqrt_rne(p, raw(exp, sig), out, actual_pe, actual_up) == pcode::Status::ok &&
        out.bytes == result.bytes && actual_pe == pe && actual_up == up) return true;
    std::fprintf(stderr, "sqrt mismatch: PC=%u exp=%x sig=%llx\n", p, exp,
                 static_cast<unsigned long long>(sig));
    return false;
}

bool boundaries(unsigned exp, unsigned root_exp) {
    // PC24: square exact roots and true halfway roots. Select the binade AFTER
    // squaring, independently for each family; 0xb504f3 straddles the split.
    constexpr Word roots[]{0x800000, 0x800001, 0x95a3f2, 0xb504f2, 0xb504f3,
                           0xb504f4, 0xc00001, 0xfffffd, 0xfffffe, 0xffffff};
    for (Word k : roots) {
        const Word square = k * k;
        const unsigned parity = square >= (Word{1} << 47);
        for (unsigned p : precisions)
            if (!expect(p, exp + parity, square << (17 - parity), root_exp, k << 40, false, false))
                return false;
        const Word mid_square = (2 * k + 1) * (2 * k + 1);
        const unsigned r = mid_square >= (Word{1} << 49);
        const Word mid = mid_square << (15 - r);
        if (!expect(24, exp + r, mid - 1, root_exp, k << 40, true, false) ||
            !expect(24, exp + r, mid, root_exp, k << 40, true, (k & 1) != 0) ||
            !expect(24, exp + r, mid + 1, root_exp, k << 40, true, true)) return false;
    }

    // At p=53/64 a midpoint square cannot be encoded. For a=2j+1 and
    // h=2^(64-p), its input significand is 2^63+a*h+a^2/2^(2p-63)
    // near one and 2^64-a*h+a^2/2^(2p-62) near four. The fractional
    // terms are strictly in (0,1/2). Test both neighboring encodings.
    constexpr Word offsets[]{0, 1, 2, 511, 512, 1023, 1024, 2047, 2048, 0xffffe, 0xfffff};
    constexpr unsigned wide[]{53, 64};
    for (unsigned p : wide) {
        const Word h = Word{1} << (64 - p);
        for (Word j : offsets) {
            const Word d = (2 * j + 1) * h;
            const Word near_one = one + d, near_four = last - (d - 1);
            const Word low = one + j * h, high = last - ((j + 1) * h - 1);
            if (!expect(p, exp, near_one, root_exp, low, true, false) ||
                !expect(p, exp, near_one + 1, root_exp, low, true, true) ||
                !expect(p, exp + 1, near_four, root_exp, high, true, false) ||
                (near_four != last && !expect(p, exp + 1, near_four + 1, root_exp, high, true, true)))
                return false;
        }
    }
    return true;
}
}  // namespace

int main() {
    // Both parity choices at either extreme of the finite normal exponent range.
    return boundaries(1, 0x2000) && boundaries(0x7ffd, 0x5ffe) ? 0 : 1;
}
