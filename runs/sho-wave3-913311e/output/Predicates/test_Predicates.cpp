// Synthetic tests for predicates.hpp. Exits 0 only when every check passes.
#include "predicates.hpp"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <type_traits>

namespace {

namespace pi = pcode::integer;
using pi::Word;

unsigned long long checks = 0;
unsigned long long failures = 0;

void expect(bool got, bool want, const char* name, Word a, Word b, unsigned bits) {
    ++checks;
    if (got == want) {
        return;
    }
    ++failures;
    if (failures <= 20) {
        std::cerr << "FAIL " << name << " bits=" << bits << std::hex << " a=0x" << a << " b=0x" << b
                  << std::dec << " got=" << got << " want=" << want << '\n';
    }
}

struct Expected {
    bool equal;
    bool less;
    bool sless;
    bool carry;
    bool scarry;
    bool sborrow;
};

void expect_all(Word a, Word b, unsigned bits, const Expected& want) {
    expect(pi::equal(a, b, bits), want.equal, "equal", a, b, bits);
    expect(pi::not_equal(a, b, bits), !want.equal, "not_equal", a, b, bits);
    expect(pi::less(a, b, bits), want.less, "less", a, b, bits);
    expect(pi::less_equal(a, b, bits), want.less || want.equal, "less_equal", a, b, bits);
    expect(pi::sless(a, b, bits), want.sless, "sless", a, b, bits);
    expect(pi::sless_equal(a, b, bits), want.sless || want.equal, "sless_equal", a, b, bits);
    expect(pi::carry(a, b, bits), want.carry, "carry", a, b, bits);
    expect(pi::scarry(a, b, bits), want.scarry, "scarry", a, b, bits);
    expect(pi::sborrow(a, b, bits), want.sborrow, "sborrow", a, b, bits);
}

// Every 8-bit pair against plain int arithmetic, which cannot overflow here.
void exhaustive_bytes() {
    for (int a = 0; a < 256; ++a) {
        for (int b = 0; b < 256; ++b) {
            const int sa = a < 128 ? a : a - 256;
            const int sb = b < 128 ? b : b - 256;
            const Expected want{a == b,
                                a < b,
                                sa < sb,
                                a + b > 255,
                                sa + sb < -128 || sa + sb > 127,
                                sa - sb < -128 || sa - sb > 127};
            expect_all(static_cast<Word>(a), static_cast<Word>(b), 8U, want);
        }
    }
}

struct Edge {
    unsigned bits;
    Word a;
    Word b;
    int equal;
    int less;
    int sless;
    int carry;
    int scarry;
    int sborrow;
};

// 0, 1, maximum unsigned, minimum signed and maximum signed pairs.
constexpr Edge edges[] = {
    {8U, 0x00U, 0x00U, 1, 0, 0, 0, 0, 0},
    {8U, 0x00U, 0x01U, 0, 1, 1, 0, 0, 0},
    {8U, 0x01U, 0x00U, 0, 0, 0, 0, 0, 0},
    {8U, 0xffU, 0x00U, 0, 0, 1, 0, 0, 0},
    {8U, 0x00U, 0xffU, 0, 1, 0, 0, 0, 0},
    {8U, 0xffU, 0x01U, 0, 0, 1, 1, 0, 0},
    {8U, 0x01U, 0xffU, 0, 1, 0, 1, 0, 0},
    {8U, 0xffU, 0xffU, 1, 0, 0, 1, 0, 0},
    {8U, 0x7fU, 0x01U, 0, 0, 0, 0, 1, 0},
    {8U, 0x01U, 0x7fU, 0, 1, 1, 0, 1, 0},
    {8U, 0x7fU, 0xffU, 0, 1, 0, 1, 0, 1},
    {8U, 0x80U, 0x01U, 0, 0, 1, 0, 0, 1},
    {8U, 0x01U, 0x80U, 0, 1, 0, 0, 0, 1},
    {8U, 0x80U, 0xffU, 0, 1, 1, 1, 1, 0},
    {8U, 0xffU, 0x80U, 0, 0, 0, 1, 1, 0},
    {8U, 0x80U, 0x80U, 1, 0, 0, 1, 1, 0},
    {8U, 0x7fU, 0x80U, 0, 1, 0, 0, 0, 1},
    {8U, 0x80U, 0x7fU, 0, 0, 1, 0, 0, 1},
    {8U, 0x7fU, 0x7fU, 1, 0, 0, 0, 1, 0},
    {8U, 0x00U, 0x80U, 0, 1, 0, 0, 0, 1},
    {8U, 0x80U, 0x00U, 0, 0, 1, 0, 0, 0},
    {16U, 0x0000U, 0x0000U, 1, 0, 0, 0, 0, 0},
    {16U, 0x0000U, 0x0001U, 0, 1, 1, 0, 0, 0},
    {16U, 0x0001U, 0x0000U, 0, 0, 0, 0, 0, 0},
    {16U, 0xffffU, 0x0000U, 0, 0, 1, 0, 0, 0},
    {16U, 0x0000U, 0xffffU, 0, 1, 0, 0, 0, 0},
    {16U, 0xffffU, 0x0001U, 0, 0, 1, 1, 0, 0},
    {16U, 0x0001U, 0xffffU, 0, 1, 0, 1, 0, 0},
    {16U, 0xffffU, 0xffffU, 1, 0, 0, 1, 0, 0},
    {16U, 0x7fffU, 0x0001U, 0, 0, 0, 0, 1, 0},
    {16U, 0x0001U, 0x7fffU, 0, 1, 1, 0, 1, 0},
    {16U, 0x7fffU, 0xffffU, 0, 1, 0, 1, 0, 1},
    {16U, 0x8000U, 0x0001U, 0, 0, 1, 0, 0, 1},
    {16U, 0x0001U, 0x8000U, 0, 1, 0, 0, 0, 1},
    {16U, 0x8000U, 0xffffU, 0, 1, 1, 1, 1, 0},
    {16U, 0xffffU, 0x8000U, 0, 0, 0, 1, 1, 0},
    {16U, 0x8000U, 0x8000U, 1, 0, 0, 1, 1, 0},
    {16U, 0x7fffU, 0x8000U, 0, 1, 0, 0, 0, 1},
    {16U, 0x8000U, 0x7fffU, 0, 0, 1, 0, 0, 1},
    {16U, 0x7fffU, 0x7fffU, 1, 0, 0, 0, 1, 0},
    {16U, 0x0000U, 0x8000U, 0, 1, 0, 0, 0, 1},
    {16U, 0x8000U, 0x0000U, 0, 0, 1, 0, 0, 0},
    {32U, 0x00000000U, 0x00000000U, 1, 0, 0, 0, 0, 0},
    {32U, 0x00000000U, 0x00000001U, 0, 1, 1, 0, 0, 0},
    {32U, 0x00000001U, 0x00000000U, 0, 0, 0, 0, 0, 0},
    {32U, 0xffffffffU, 0x00000000U, 0, 0, 1, 0, 0, 0},
    {32U, 0x00000000U, 0xffffffffU, 0, 1, 0, 0, 0, 0},
    {32U, 0xffffffffU, 0x00000001U, 0, 0, 1, 1, 0, 0},
    {32U, 0x00000001U, 0xffffffffU, 0, 1, 0, 1, 0, 0},
    {32U, 0xffffffffU, 0xffffffffU, 1, 0, 0, 1, 0, 0},
    {32U, 0x7fffffffU, 0x00000001U, 0, 0, 0, 0, 1, 0},
    {32U, 0x00000001U, 0x7fffffffU, 0, 1, 1, 0, 1, 0},
    {32U, 0x7fffffffU, 0xffffffffU, 0, 1, 0, 1, 0, 1},
    {32U, 0x80000000U, 0x00000001U, 0, 0, 1, 0, 0, 1},
    {32U, 0x00000001U, 0x80000000U, 0, 1, 0, 0, 0, 1},
    {32U, 0x80000000U, 0xffffffffU, 0, 1, 1, 1, 1, 0},
    {32U, 0xffffffffU, 0x80000000U, 0, 0, 0, 1, 1, 0},
    {32U, 0x80000000U, 0x80000000U, 1, 0, 0, 1, 1, 0},
    {32U, 0x7fffffffU, 0x80000000U, 0, 1, 0, 0, 0, 1},
    {32U, 0x80000000U, 0x7fffffffU, 0, 0, 1, 0, 0, 1},
    {32U, 0x7fffffffU, 0x7fffffffU, 1, 0, 0, 0, 1, 0},
    {32U, 0x00000000U, 0x80000000U, 0, 1, 0, 0, 0, 1},
    {32U, 0x80000000U, 0x00000000U, 0, 0, 1, 0, 0, 0},
    {64U, 0x0000000000000000U, 0x0000000000000000U, 1, 0, 0, 0, 0, 0},
    {64U, 0x0000000000000000U, 0x0000000000000001U, 0, 1, 1, 0, 0, 0},
    {64U, 0x0000000000000001U, 0x0000000000000000U, 0, 0, 0, 0, 0, 0},
    {64U, 0xffffffffffffffffU, 0x0000000000000000U, 0, 0, 1, 0, 0, 0},
    {64U, 0x0000000000000000U, 0xffffffffffffffffU, 0, 1, 0, 0, 0, 0},
    {64U, 0xffffffffffffffffU, 0x0000000000000001U, 0, 0, 1, 1, 0, 0},
    {64U, 0x0000000000000001U, 0xffffffffffffffffU, 0, 1, 0, 1, 0, 0},
    {64U, 0xffffffffffffffffU, 0xffffffffffffffffU, 1, 0, 0, 1, 0, 0},
    {64U, 0x7fffffffffffffffU, 0x0000000000000001U, 0, 0, 0, 0, 1, 0},
    {64U, 0x0000000000000001U, 0x7fffffffffffffffU, 0, 1, 1, 0, 1, 0},
    {64U, 0x7fffffffffffffffU, 0xffffffffffffffffU, 0, 1, 0, 1, 0, 1},
    {64U, 0x8000000000000000U, 0x0000000000000001U, 0, 0, 1, 0, 0, 1},
    {64U, 0x0000000000000001U, 0x8000000000000000U, 0, 1, 0, 0, 0, 1},
    {64U, 0x8000000000000000U, 0xffffffffffffffffU, 0, 1, 1, 1, 1, 0},
    {64U, 0xffffffffffffffffU, 0x8000000000000000U, 0, 0, 0, 1, 1, 0},
    {64U, 0x8000000000000000U, 0x8000000000000000U, 1, 0, 0, 1, 1, 0},
    {64U, 0x7fffffffffffffffU, 0x8000000000000000U, 0, 1, 0, 0, 0, 1},
    {64U, 0x8000000000000000U, 0x7fffffffffffffffU, 0, 0, 1, 0, 0, 1},
    {64U, 0x7fffffffffffffffU, 0x7fffffffffffffffU, 1, 0, 0, 0, 1, 0},
    {64U, 0x0000000000000000U, 0x8000000000000000U, 0, 1, 0, 0, 0, 1},
    {64U, 0x8000000000000000U, 0x0000000000000000U, 0, 0, 1, 0, 0, 0},
};

void edge_widths() {
    for (const Edge& e : edges) {
        const Expected want{e.equal != 0, e.less != 0, e.sless != 0,
                            e.carry != 0, e.scarry != 0, e.sborrow != 0};
        expect_all(e.a, e.b, e.bits, want);
        if (e.bits == 64U) {
            continue;
        }
        // Bits above the operand width must not affect any result.
        const Word high = ~Word{0} << e.bits;
        const Word pattern = Word{0xa5a5a5a5a5a5a5a5U} << e.bits;
        expect_all(e.a | high, e.b, e.bits, want);
        expect_all(e.a, e.b | high, e.bits, want);
        expect_all(e.a | pattern, e.b | high, e.bits, want);
    }
}

void booleans() {
    constexpr Word values[] = {0U, 1U, 2U, 3U, 0xffU, 0x100U, Word{1} << 32U, Word{1} << 63U, ~Word{0}};
    for (std::size_t i = 0; i < std::size(values); ++i) {
        const bool a = i != 0;  // only values[0] is false
        expect(pi::bool_negate(values[i]), !a, "bool_negate", values[i], 0U, 0U);
        for (std::size_t j = 0; j < std::size(values); ++j) {
            const bool b = j != 0;
            expect(pi::bool_and(values[i], values[j]), a && b, "bool_and", values[i], values[j], 0U);
            expect(pi::bool_or(values[i], values[j]), a || b, "bool_or", values[i], values[j], 0U);
            expect(pi::bool_xor(values[i], values[j]), a != b, "bool_xor", values[i], values[j], 0U);
        }
    }
}

using Predicate = bool (*)(Word, Word, unsigned);

void unsupported_widths() {
    constexpr Predicate predicates[] = {pi::equal,       pi::not_equal, pi::less,   pi::sless,  pi::less_equal,
                                        pi::sless_equal, pi::carry,     pi::scarry, pi::sborrow};
    constexpr unsigned widths[] = {0U, 1U, 7U, 9U, 24U, 48U, 63U, 65U, 80U, 128U, ~0U};
    for (const Predicate predicate : predicates) {
        for (const unsigned bits : widths) {
            bool rejected = false;
            try {
                static_cast<void>(predicate(1U, 1U, bits));
            } catch (const std::invalid_argument&) {
                rejected = true;
            }
            expect(rejected, true, "unsupported width rejected", 1U, 1U, bits);
        }
    }
}

// Usable in constant expressions, and results are exactly bool.
static_assert(pi::equal(0x100U, 0U, 8U) && pi::not_equal(0x100U, 0U, 16U));
static_assert(pi::less(1U, 0xffffU, 16U) && pi::sless(0xffffU, 1U, 16U));
static_assert(pi::less_equal(5U, 5U, 32U) && pi::sless_equal(0x80000000U, 0U, 32U));
static_assert(pi::carry(~Word{0}, 1U, 64U) && !pi::scarry(~Word{0}, 1U, 64U));
static_assert(pi::sborrow(Word{1} << 63U, 1U, 64U));
static_assert(pi::bool_and(2U, 4U) && pi::bool_or(0U, 4U) && !pi::bool_xor(2U, 4U) && !pi::bool_negate(2U));
static_assert(std::is_same_v<decltype(pi::bool_xor(2U, 1U)), bool>);

}  // namespace

int main() {
    exhaustive_bytes();
    edge_widths();
    booleans();
    unsupported_widths();
    std::cout << "predicates: checks=" << checks << " failures=" << failures << '\n';
    return failures == 0 ? 0 : 1;
}
