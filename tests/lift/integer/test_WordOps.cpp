#include "word_ops.hpp"

#include <cstdint>
#include <cstdio>
#include <stdexcept>

namespace {
namespace wi = pcode::integer;
using wi::Word;

struct WidthCase {
    unsigned bits;
    Word maximum;
    Word after_low_write;
};

constexpr Word original = 0x0123456789abcdefULL;
constexpr Word incoming = 0xfedcba9876543210ULL;
constexpr WidthCase widths[] = {
    { 8, 0xff,                0x0123456789abcd10ULL},
    {16, 0xffff,              0x0123456789ab3210ULL},
    {32, 0xffffffff,          0x0123456776543210ULL},
    {64, 0xffffffffffffffffULL, incoming},
};

constexpr bool width_boundaries() {
    for (const auto& [bits, maximum, after_low_write] : widths) {
        const Word sign = maximum / 2 + 1;
        const Word dirty = ~maximum | 0xa5;
        if (wi::mask(bits) != maximum || wi::trunc_word(dirty, bits) != 0xa5 ||
            ((original & ~wi::mask(bits)) | wi::trunc_word(incoming, bits)) != after_low_write)
            return false;
        if (wi::add(maximum, 1, bits) != 0 || wi::add(sign - 1, 1, bits) != sign ||
            wi::sub(0, 1, bits) != maximum || wi::sub(sign, 1, bits) != sign - 1 ||
            wi::mul(maximum, maximum, bits) != 1 || wi::mul(sign, 2, bits) != 0 ||
            wi::negate(sign, bits) != sign || wi::negate(1, bits) != maximum ||
            wi::invert(1, bits) != maximum - 1 || wi::invert(maximum, bits) != 0)
            return false;
        if (wi::bit_and(dirty, ~maximum | 0x3c, bits) != 0x24 ||
            wi::bit_or(dirty, 0x3c, bits) != 0xbd || wi::bit_xor(dirty, 0x3c, bits) != 0x99 ||
            wi::popcount(~Word{0}, bits) != bits || wi::popcount(dirty, bits) != 4 ||
            wi::popcount(0, bits) != 0)
            return false;
        for (const auto& dst : widths) {
            if (dst.bits < bits) continue;
            const Word negative = sign + 5;
            const Word positive = ~maximum | (sign - 1);
            if (wi::sext(negative, bits, dst.bits) != dst.maximum - (maximum - negative) ||
                wi::sext(positive, bits, dst.bits) != sign - 1 ||
                wi::sext(maximum, bits, dst.bits) != dst.maximum ||
                wi::zext(~maximum | negative, bits, dst.bits) != negative ||
                wi::zext(~Word{0}, bits, dst.bits) != maximum)
                return false;
        }
    }
    return true;
}

static_assert(width_boundaries());
static_assert(wi::mul(incoming, original, 64) == 0x2236d88fe5618cf0ULL);
static_assert(wi::subpiece(original, 0, 64) == original);
static_assert(wi::subpiece(original, 0, 32) == 0x89abcdef);
static_assert(wi::subpiece(original, 4, 32) == 0x01234567);
static_assert(wi::subpiece(original, 3, 16) == 0x6789);
static_assert(wi::subpiece(original, 7, 8) == 0x01);
static_assert(wi::subpiece(original, 8, 8) == 0);
static_assert(wi::subpiece(original, ~0u, 8) == 0);

template<class F>
bool rejects_width(F operation) {
    try {
        operation();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}
}  // namespace

int main() {
    if (!rejects_width([] { wi::mask(0); }) ||
        !rejects_width([] { wi::sext(1, 65, 64); }) ||
        !rejects_width([] { wi::zext(1, 8, 24); }) ||
        !rejects_width([] { wi::subpiece(1, 8, 7); })) {
        std::fputs("accepted an unsupported word width\n", stderr);
        return 1;
    }
    // Compute expectations with small signed ints and independent byte conversions.
    using Byte = std::uint8_t;
    for (int x = 0; x < 256; ++x) {
        const Word a = 0xa5a5a5a5a5a5a500ULL | static_cast<Word>(x);
        for (int y = 0; y < 256; ++y) {
            const Word b = 0xcccccccccccccc00ULL | static_cast<Word>(y);
            if (wi::add(a, b, 8) != Byte(x + y) || wi::sub(a, b, 8) != Byte(x - y) ||
                wi::mul(a, b, 8) != Byte(x * y) || wi::bit_and(a, b, 8) != Byte(x & y) ||
                wi::bit_or(a, b, 8) != Byte(x | y) || wi::bit_xor(a, b, 8) != Byte(x ^ y)) {
                std::fprintf(stderr, "byte arithmetic mismatch: x=%d y=%d\n", x, y);
                return 1;
            }
        }
    }
    return 0;
}
