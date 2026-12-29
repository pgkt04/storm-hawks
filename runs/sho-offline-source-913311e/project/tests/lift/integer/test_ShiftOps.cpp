#include "shifts.hpp"

#include <array>
#include <cstdio>

using namespace pcode::integer;

static_assert(shl(3, 64, 64) == 0);
static_assert(shr(0xff00, 1, 8) == 0);
static_assert(sar(0xf100, 8, 8) == 0);
static_assert(sar(0x80, 8, 8) == 0xff);
static_assert(sar(Word{1} << 63, 1, 64) == (Word{3} << 62));

// Independent bit-routing oracle: select the source for each destination bit.
// Compare bounds before indexing, including for counts near UINT64_MAX.
static bool check(Word v, Word n, unsigned w) {
    Word left = 0, right = 0, arith = 0;
    for (unsigned i = 0; i < w; ++i) {
        const Word bit = Word{1} << i;
        if (n <= i && ((v >> (i - n)) & 1u)) left |= bit;
        if (n < w - i) {
            if ((v >> (i + n)) & 1u) {
                right |= bit;
                arith |= bit;
            }
        } else if ((v >> (w - 1u)) & 1u) {
            arith |= bit;
        }
    }
    if (shl(v, n, w) == left && shr(v, n, w) == right && sar(v, n, w) == arith)
        return true;
    std::fprintf(stderr, "shift mismatch: width=%u value=%llx count=%llx\n", w,
                 static_cast<unsigned long long>(v), static_cast<unsigned long long>(n));
    return false;
}

int main() {
    for (unsigned width : {8u, 16u, 32u, 64u}) {
        const auto counts = [width](Word value) {
            for (Word n = 0; n <= width + 1u; ++n)
                if (!check(value, n, width)) return false;
            for (Word n : std::array<Word, 6>{127, 255, 256, Word{1} << 32,
                                               (Word{1} << 32) + 1, ~Word{0}})
                if (!check(value, n, width)) return false;
            return true;
        };
        for (Word v : std::array<Word, 4>{0, ~Word{0}, 0x3c6996c33c96693cULL,
                                          0xa5f081027f408517ULL})
            if (!counts(v)) return 1;
        for (unsigned i = 0; i < 64; ++i) {
            const Word single = Word{1} << i;
            if (!counts(single) || !counts(~single)) return 1;
        }
    }
    return 0;
}
