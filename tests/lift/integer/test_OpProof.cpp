// Differential test for word_ops.hpp and predicates.hpp. Synthetic inputs only.
//
// Expected values come from a bit-serial oracle that never applies the operation
// under test to whole words. The oracle is itself checked against plain int
// arithmetic for every 8-bit pair and against literal vectors at all widths.
// Deliberately wrong implementations must be caught by the same sweeps.
//
// Behaviour the two headers document beyond the operations themselves is checked
// too: operand bits above the width are ignored, unsupported widths throw
// std::invalid_argument, any nonzero boolean operand is true, and subpiece reads
// zero past the end of the word. Extensions with src > dst are not checked.
//
// Exit status: 0 = every check passed, 1 = at least one mismatch.

#include "predicates.hpp"
#include "word_ops.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace {

namespace pc = pcode::integer;
using Word = std::uint64_t;

static_assert(std::is_same_v<pc::Word, Word>);
static_assert(std::is_same_v<decltype(pc::mask(8U)), Word>);
static_assert(std::is_same_v<decltype(pc::add(Word{}, Word{}, 8U)), Word>);
static_assert(std::is_same_v<decltype(pc::subpiece(Word{}, 0U, 8U)), Word>);
static_assert(std::is_same_v<decltype(pc::popcount(Word{}, 8U)), Word>);
static_assert(std::is_same_v<decltype(pc::equal(Word{}, Word{}, 8U)), bool>);
static_assert(std::is_same_v<decltype(pc::sborrow(Word{}, Word{}, 8U)), bool>);
static_assert(std::is_same_v<decltype(pc::bool_and(Word{}, Word{})), bool>);
static_assert(std::is_same_v<decltype(pc::bool_negate(Word{})), bool>);

constexpr std::array<unsigned, 4> kWidths{8, 16, 32, 64};
constexpr unsigned kBadWidths[] = {0, 1, 7, 9, 24, 63, 65, 128, 0xffffffff};

// The last one is a multiple of 2^32 when converted to bits.
constexpr unsigned kByteOffsets[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0x20000000};

enum class Op {
    trunc, negate, invert, popcount,  // unary: b is ignored
    add, sub, mul, bit_and, bit_or, bit_xor,
    equal, not_equal, less, sless, less_equal, sless_equal,
    carry, scarry, sborrow,
};

struct OpInfo {
    Op op;
    const char* name;
    bool unary;
};

constexpr OpInfo kOps[] = {
    {Op::trunc, "trunc_word", true},
    {Op::negate, "negate", true},
    {Op::invert, "invert", true},
    {Op::popcount, "popcount", true},
    {Op::add, "add", false},
    {Op::sub, "sub", false},
    {Op::mul, "mul", false},
    {Op::bit_and, "bit_and", false},
    {Op::bit_or, "bit_or", false},
    {Op::bit_xor, "bit_xor", false},
    {Op::equal, "equal", false},
    {Op::not_equal, "not_equal", false},
    {Op::less, "less", false},
    {Op::sless, "sless", false},
    {Op::less_equal, "less_equal", false},
    {Op::sless_equal, "sless_equal", false},
    {Op::carry, "carry", false},
    {Op::scarry, "scarry", false},
    {Op::sborrow, "sborrow", false},
};

constexpr const OpInfo& info(Op op) {
    for (const OpInfo& entry : kOps) {
        if (entry.op == op) return entry;
    }
    std::abort();
}

// Code under test.
constexpr Word subject(Op op, Word a, Word b, unsigned w) {
    switch (op) {
        case Op::trunc: return pc::trunc_word(a, w);
        case Op::negate: return pc::negate(a, w);
        case Op::invert: return pc::invert(a, w);
        case Op::popcount: return pc::popcount(a, w);
        case Op::add: return pc::add(a, b, w);
        case Op::sub: return pc::sub(a, b, w);
        case Op::mul: return pc::mul(a, b, w);
        case Op::bit_and: return pc::bit_and(a, b, w);
        case Op::bit_or: return pc::bit_or(a, b, w);
        case Op::bit_xor: return pc::bit_xor(a, b, w);
        case Op::equal: return pc::equal(a, b, w) ? 1U : 0U;
        case Op::not_equal: return pc::not_equal(a, b, w) ? 1U : 0U;
        case Op::less: return pc::less(a, b, w) ? 1U : 0U;
        case Op::sless: return pc::sless(a, b, w) ? 1U : 0U;
        case Op::less_equal: return pc::less_equal(a, b, w) ? 1U : 0U;
        case Op::sless_equal: return pc::sless_equal(a, b, w) ? 1U : 0U;
        case Op::carry: return pc::carry(a, b, w) ? 1U : 0U;
        case Op::scarry: return pc::scarry(a, b, w) ? 1U : 0U;
        case Op::sborrow: return pc::sborrow(a, b, w) ? 1U : 0U;
    }
    std::abort();
}

// ---- Bit-serial oracle ----------------------------------------------------

struct Bits {
    std::array<int, 65> bit{};  // least significant first; one spare for w+1
    unsigned size = 0;

    void push(int value) { bit[size++] = value; }
    int top() const { return bit[size - 1]; }
};

Bits decode(Word v, unsigned w) {
    Bits out;
    for (unsigned i = 0; i < w; ++i) out.push(static_cast<int>((v >> i) % 2));
    return out;
}

Word encode(const Bits& in) {
    Word out = 0;
    for (unsigned i = in.size; i-- > 0;) out = out * 2 + static_cast<Word>(in.bit[i]);
    return out;
}

Bits serial_add(const Bits& a, const Bits& b) {
    Bits out;
    int carried = 0;
    for (unsigned i = 0; i < a.size; ++i) {
        const int column = a.bit[i] + b.bit[i] + carried;
        out.push(column % 2);
        carried = column / 2;
    }
    return out;
}

Bits serial_sub(const Bits& a, const Bits& b) {
    Bits out;
    int borrowed = 0;
    for (unsigned i = 0; i < a.size; ++i) {
        const int column = a.bit[i] - b.bit[i] - borrowed;
        borrowed = column < 0 ? 1 : 0;
        out.push(column + 2 * borrowed);
    }
    return out;
}

Bits serial_mul(const Bits& a, const Bits& b) {
    Bits out;
    int carried = 0;
    for (unsigned k = 0; k < a.size; ++k) {
        int column = carried;
        for (unsigned i = 0; i <= k; ++i) column += a.bit[i] * b.bit[k - i];
        out.push(column % 2);
        carried = column / 2;
    }
    return out;
}

// -1, 0 or 1, decided by the highest differing bit. In a signed comparison a set
// sign bit makes the value smaller.
int order(const Bits& a, const Bits& b, bool is_signed) {
    for (unsigned i = a.size; i-- > 0;) {
        if (a.bit[i] == b.bit[i]) continue;
        const bool sign_bit = is_signed && i + 1 == a.size;
        return (a.bit[i] == 1) != sign_bit ? 1 : -1;
    }
    return 0;
}

// Signed overflow: the exact w+1 bit result does not fit in w bits.
Word overflows(const Bits& exact) {
    return exact.bit[exact.size - 1] != exact.bit[exact.size - 2] ? 1U : 0U;
}

Word oracle(Op op, Word a_word, Word b_word, unsigned w) {
    Bits a = decode(a_word, w);
    Bits b = decode(b_word, w);
    switch (op) {
        case Op::trunc: return encode(a);
        case Op::negate: return encode(serial_sub(decode(0, w), a));
        case Op::invert:
            for (unsigned i = 0; i < w; ++i) a.bit[i] = 1 - a.bit[i];
            return encode(a);
        case Op::popcount: {
            Word count = 0;
            for (unsigned i = 0; i < w; ++i) count += static_cast<Word>(a.bit[i]);
            return count;
        }
        case Op::add: return encode(serial_add(a, b));
        case Op::sub: return encode(serial_sub(a, b));
        case Op::mul: return encode(serial_mul(a, b));
        case Op::bit_and:
            for (unsigned i = 0; i < w; ++i) a.bit[i] = a.bit[i] + b.bit[i] == 2 ? 1 : 0;
            return encode(a);
        case Op::bit_or:
            for (unsigned i = 0; i < w; ++i) a.bit[i] = a.bit[i] + b.bit[i] > 0 ? 1 : 0;
            return encode(a);
        case Op::bit_xor:
            for (unsigned i = 0; i < w; ++i) a.bit[i] = a.bit[i] + b.bit[i] == 1 ? 1 : 0;
            return encode(a);
        case Op::equal: return order(a, b, false) == 0 ? 1U : 0U;
        case Op::not_equal: return order(a, b, false) != 0 ? 1U : 0U;
        case Op::less: return order(a, b, false) < 0 ? 1U : 0U;
        case Op::sless: return order(a, b, true) < 0 ? 1U : 0U;
        case Op::less_equal: return order(a, b, false) <= 0 ? 1U : 0U;
        case Op::sless_equal: return order(a, b, true) <= 0 ? 1U : 0U;
        case Op::carry:
            a.push(0);
            b.push(0);
            return static_cast<Word>(serial_add(a, b).top());
        case Op::scarry:
            a.push(a.top());
            b.push(b.top());
            return overflows(serial_add(a, b));
        case Op::sborrow:
            a.push(a.top());
            b.push(b.top());
            return overflows(serial_sub(a, b));
    }
    std::abort();
}

// Second reference, 8 bits only: ordinary int arithmetic on the mathematical values.
int native8(Op op, int a, int b) {
    const int sa = a > 127 ? a - 256 : a;
    const int sb = b > 127 ? b - 256 : b;
    const auto outside = [](int v) { return v < -128 || v > 127 ? 1 : 0; };
    switch (op) {
        case Op::trunc: return a;
        case Op::negate: return (256 - a) % 256;
        case Op::invert: return 255 - a;
        case Op::popcount: {
            int count = 0;
            for (int v = a; v != 0; v /= 2) count += v % 2;
            return count;
        }
        case Op::add: return (a + b) % 256;
        case Op::sub: return (a - b + 256) % 256;
        case Op::mul: return (a * b) % 256;
        case Op::bit_and: return a & b;
        case Op::bit_or: return a | b;
        case Op::bit_xor: return a ^ b;
        case Op::equal: return a == b ? 1 : 0;
        case Op::not_equal: return a != b ? 1 : 0;
        case Op::less: return a < b ? 1 : 0;
        case Op::sless: return sa < sb ? 1 : 0;
        case Op::less_equal: return a <= b ? 1 : 0;
        case Op::sless_equal: return sa <= sb ? 1 : 0;
        case Op::carry: return a + b > 255 ? 1 : 0;
        case Op::scarry: return outside(sa + sb);
        case Op::sborrow: return outside(sa - sb);
    }
    std::abort();
}

// ---- Width conversions ----------------------------------------------------

enum class Conv { sext, zext, subpiece };

constexpr const char* conv_name(Conv conv) {
    switch (conv) {
        case Conv::sext: return "sext";
        case Conv::zext: return "zext";
        case Conv::subpiece: return "subpiece";
    }
    std::abort();
}

// from = source width in bits, or the byte offset for subpiece.
constexpr Word subject(Conv conv, Word v, unsigned from, unsigned dst) {
    switch (conv) {
        case Conv::sext: return pc::sext(v, from, dst);
        case Conv::zext: return pc::zext(v, from, dst);
        case Conv::subpiece: return pc::subpiece(v, from, dst);
    }
    std::abort();
}

Word oracle(Conv conv, Word v, unsigned from, unsigned dst) {
    if (conv == Conv::subpiece) {
        const Bits all = decode(v, 64);
        Bits piece;
        for (unsigned i = 0; i < dst; ++i) {
            const Word position = Word{from} * 8 + i;
            piece.push(position < 64 ? all.bit[position] : 0);
        }
        return encode(piece);
    }
    Bits bits = decode(v, from);
    const int fill = conv == Conv::sext ? bits.top() : 0;
    while (bits.size < dst) bits.push(fill);
    return encode(bits);
}

// ---- Literal vectors ------------------------------------------------------

struct Golden {
    Op op;
    unsigned w;
    Word a, b, want;
};

constexpr Golden kGolden[] = {
    // Modular wrap at each width.
    {Op::add, 8, 0xff, 0x01, 0x00},
    {Op::add, 16, 0xffff, 0x0002, 0x0001},
    {Op::add, 32, 0xffffffff, 0x00000001, 0x00000000},
    {Op::add, 64, 0xffffffffffffffff, 0x0000000000000001, 0x0000000000000000},
    {Op::sub, 8, 0x00, 0x01, 0xff},
    {Op::sub, 16, 0x0000, 0x8000, 0x8000},
    {Op::sub, 32, 0x00000000, 0x00000001, 0xffffffff},
    {Op::sub, 64, 0x0000000000000000, 0x0000000000000001, 0xffffffffffffffff},
    {Op::mul, 8, 0xff, 0xff, 0x01},
    {Op::mul, 16, 0xffff, 0xffff, 0x0001},  // overflows int if promoted
    {Op::mul, 32, 0xffffffff, 0xffffffff, 0x00000001},
    {Op::mul, 32, 0x00010000, 0x00010000, 0x00000000},
    {Op::mul, 64, 0xfedcba9876543210, 0x0123456789abcdef, 0x2236d88fe5618cf0},
    {Op::mul, 64, 0x8000000000000000, 0x0000000000000003, 0x8000000000000000},
    // The most negative value is its own negation.
    {Op::negate, 8, 0x80, 0, 0x80},
    {Op::negate, 16, 0x8000, 0, 0x8000},
    {Op::negate, 32, 0x80000000, 0, 0x80000000},
    {Op::negate, 64, 0x8000000000000000, 0, 0x8000000000000000},
    {Op::negate, 8, 0x00, 0, 0x00},
    {Op::negate, 64, 0x0000000000000001, 0, 0xffffffffffffffff},
    {Op::invert, 16, 0x00ff, 0, 0xff00},
    {Op::invert, 64, 0x0000000000000000, 0, 0xffffffffffffffff},
    {Op::popcount, 8, 0xff, 0, 8},
    {Op::popcount, 32, 0x80000001, 0, 2},
    {Op::popcount, 64, 0xffffffffffffffff, 0, 64},
    // Bits above the operand width are not part of the operand.
    {Op::trunc, 32, 0x123456789abcdef0, 0, 0x9abcdef0},
    {Op::popcount, 8, 0xffffffffffffff01, 0, 1},
    {Op::equal, 8, 0x0000000000000142, 0x0000000000000042, 1},
    {Op::not_equal, 32, 0xffffffff00000007, 0x0000000000000007, 0},
    {Op::less, 16, 0x0000000000010000, 0x0000000000000001, 1},
    {Op::carry, 8, 0x0000000000000100, 0x00000000000000ff, 0},
    // Signed and unsigned order disagree across the sign bit.
    {Op::less, 8, 0x80, 0x7f, 0},
    {Op::sless, 8, 0x80, 0x7f, 1},
    {Op::less, 32, 0x00000000, 0xffffffff, 1},
    {Op::sless, 32, 0x00000000, 0xffffffff, 0},
    {Op::less, 64, 0x7fffffffffffffff, 0x8000000000000000, 1},
    {Op::sless, 64, 0x7fffffffffffffff, 0x8000000000000000, 0},
    {Op::less_equal, 16, 0xffff, 0xffff, 1},
    {Op::sless_equal, 16, 0x8000, 0x8000, 1},
    {Op::sless_equal, 64, 0x0000000000000000, 0xffffffffffffffff, 0},
    // Unsigned carry and signed overflow are independent.
    {Op::carry, 8, 0xff, 0x01, 1},
    {Op::scarry, 8, 0xff, 0x01, 0},
    {Op::carry, 8, 0x7f, 0x01, 0},
    {Op::scarry, 8, 0x7f, 0x01, 1},
    {Op::carry, 16, 0x8000, 0x8000, 1},
    {Op::scarry, 16, 0x8000, 0x8000, 1},
    {Op::carry, 32, 0xffffffff, 0x00000000, 0},
    {Op::scarry, 32, 0x7fffffff, 0x7fffffff, 1},
    {Op::carry, 64, 0xffffffffffffffff, 0x0000000000000001, 1},
    {Op::scarry, 64, 0x7fffffffffffffff, 0x0000000000000001, 1},
    {Op::scarry, 64, 0x8000000000000000, 0xffffffffffffffff, 1},
    {Op::scarry, 64, 0x8000000000000000, 0x7fffffffffffffff, 0},
    {Op::sborrow, 8, 0x80, 0x01, 1},
    {Op::sborrow, 8, 0x00, 0x80, 1},
    {Op::sborrow, 8, 0xff, 0x80, 0},
    {Op::sborrow, 16, 0x7fff, 0xffff, 1},
    {Op::sborrow, 32, 0x00000000, 0x00000001, 0},
    {Op::sborrow, 64, 0x8000000000000000, 0x0000000000000001, 1},
    {Op::sborrow, 64, 0x0000000000000000, 0x8000000000000000, 1},
};

struct GoldenConv {
    Conv conv;
    Word v;
    unsigned from, dst;
    Word want;
};

constexpr GoldenConv kGoldenConv[] = {
    {Conv::sext, 0x80, 8, 16, 0xff80},
    {Conv::sext, 0x7f, 8, 64, 0x000000000000007f},
    {Conv::sext, 0x8000, 16, 32, 0xffff8000},
    {Conv::sext, 0x80000000, 32, 64, 0xffffffff80000000},
    {Conv::sext, 0x0000000000000f7f, 8, 32, 0x0000007f},
    {Conv::zext, 0x80, 8, 16, 0x0080},
    {Conv::zext, 0xffffffff, 32, 64, 0x00000000ffffffff},
    {Conv::zext, 0xffffffffffffff80, 8, 64, 0x0000000000000080},
    {Conv::subpiece, 0x8877665544332211, 0, 8, 0x11},
    {Conv::subpiece, 0x8877665544332211, 1, 16, 0x3322},
    {Conv::subpiece, 0x8877665544332211, 4, 32, 0x88776655},
    {Conv::subpiece, 0x8877665544332211, 7, 8, 0x88},
    {Conv::subpiece, 0x8877665544332211, 0, 64, 0x8877665544332211},
    {Conv::subpiece, 0x8877665544332211, 6, 32, 0x00008877},
    {Conv::subpiece, 0x8877665544332211, 8, 32, 0x00000000},
};

struct GoldenBool {
    Word a, b;
    bool both, either, differ, not_a;
};

constexpr GoldenBool kGoldenBool[] = {
    {0, 0, false, false, false, true},
    {0, 1, false, true, true, true},
    {1, 0, false, true, true, false},
    {1, 1, true, true, false, false},
    // Nonzero operands with no bit in common, or with only high bits set.
    {2, 1, true, true, false, false},
    {2, 0, false, true, true, false},
    {0, 0x100, false, true, true, true},
    {0x8000000000000000, 1, true, true, false, false},
    {0xffffffffffffffff, 0xfffffffffffffffe, true, true, false, false},
};

// Constant evaluation proves the helpers are usable in constant expressions and
// that these vectors involve no undefined behaviour. The values are compared at
// run time so that a wrong one is reported by name.
constexpr auto kGoldenGot = [] {
    std::array<Word, std::size(kGolden)> got{};
    for (std::size_t i = 0; i < got.size(); ++i) {
        got[i] = subject(kGolden[i].op, kGolden[i].a, kGolden[i].b, kGolden[i].w);
    }
    return got;
}();

constexpr auto kGoldenConvGot = [] {
    std::array<Word, std::size(kGoldenConv)> got{};
    for (std::size_t i = 0; i < got.size(); ++i) {
        got[i] = subject(kGoldenConv[i].conv, kGoldenConv[i].v, kGoldenConv[i].from,
                         kGoldenConv[i].dst);
    }
    return got;
}();

constexpr auto kGoldenBoolGot = [] {
    std::array<std::array<bool, 4>, std::size(kGoldenBool)> got{};
    for (std::size_t i = 0; i < got.size(); ++i) {
        const Word a = kGoldenBool[i].a;
        const Word b = kGoldenBool[i].b;
        got[i] = {pc::bool_and(a, b), pc::bool_or(a, b), pc::bool_xor(a, b), pc::bool_negate(a)};
    }
    return got;
}();

constexpr std::array<Word, 4> kMaskGot{pc::mask(8), pc::mask(16), pc::mask(32), pc::mask(64)};
constexpr std::array<Word, 4> kMaskWant{0xff, 0xffff, 0xffffffff, 0xffffffffffffffff};

// ---- Inputs ---------------------------------------------------------------

Word low(Word v, unsigned w) { return w == 64 ? v : v & ((Word{1} << w) - 1); }
Word high(Word v, unsigned w) { return w == 64 ? 0 : v << w; }

// All 256 values at 8 bits. Wider: zero, every power of two with its predecessor
// and complement (which covers all signed and unsigned limits), alternating
// patterns, and fixed pseudo-random values with their complement, negation and
// successor.
std::vector<Word> corpus(unsigned w) {
    std::vector<Word> values;
    if (w == 8) {
        for (Word v = 0; v < 256; ++v) values.push_back(v);
        return values;
    }
    values = {0, 3, low(0x5555555555555555, w), low(0xaaaaaaaaaaaaaaaa, w)};
    for (unsigned i = 0; i < w; ++i) {
        const Word power = Word{1} << i;
        values.insert(values.end(), {power, power - 1, low(~power, w)});
    }
    Word state = w;
    for (int i = 0; i < 12; ++i) {  // splitmix64
        state += 0x9e3779b97f4a7c15;
        Word r = state;
        r = (r ^ (r >> 30)) * 0xbf58476d1ce4e5b9;
        r = (r ^ (r >> 27)) * 0x94d049bb133111eb;
        r ^= r >> 31;
        values.insert(values.end(), {low(r, w), low(~r, w), low(~r + 1, w), low(r + 1, w)});
    }
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    return values;
}

struct Pair {
    Word a, b;
};

// The same operands with different junk above the width: none, a only, b only, both.
std::array<Pair, 4> dirty(Word a, Word b, unsigned w) {
    const Word ones = high(~Word{0}, w);
    return {{{a, b},
             {a | ones, b},
             {a, b | ones},
             {a | high(0xa5a5a5a5a5a5a5a5, w), b | high(0x5a5a5a5a5a5a5a5a, w)}}};
}

// Calls on_bad(a, b, got, want) per mismatch; it returns false to stop early.
// Returns the number of comparisons made.
template <class Impl, class OnBad>
Word sweep(Op op, unsigned w, const std::vector<Word>& values, Impl impl, OnBad on_bad) {
    static const std::vector<Word> no_operand{0};
    const std::size_t variants = w == 64 ? 1 : 4;
    Word compared = 0;
    for (const Word a : values) {
        for (const Word b : info(op).unary ? no_operand : values) {
            const Word want = oracle(op, a, b, w);
            const std::array<Pair, 4> inputs = dirty(a, b, w);
            for (std::size_t i = 0; i < variants; ++i) {
                const Word got = impl(inputs[i].a, inputs[i].b, w);
                ++compared;
                if (got != want && !on_bad(inputs[i].a, inputs[i].b, got, want)) return compared;
            }
        }
    }
    return compared;
}

// Every src <= dst for the extensions, every byte offset and dst for subpiece.
template <class Impl, class OnBad>
Word sweep(Conv conv, Impl impl, OnBad on_bad) {
    Word compared = 0;
    const auto run = [&](unsigned input_width, unsigned from, unsigned dst) {
        for (const Word v : corpus(input_width)) {
            const Word want = oracle(conv, v, from, dst);
            for (const Word junk : {Word{0}, ~Word{0}, Word{0xa5a5a5a5a5a5a5a5}}) {
                const Word input = v | high(junk, input_width);
                const Word got = impl(input, from, dst);
                ++compared;
                if (got != want && !on_bad(input, from, dst, got, want)) return false;
            }
        }
        return true;
    };
    for (const unsigned dst : kWidths) {
        if (conv == Conv::subpiece) {
            for (const unsigned offset : kByteOffsets) {
                if (!run(64, offset, dst)) return compared;
            }
        } else {
            for (const unsigned src : kWidths) {
                if (src <= dst && !run(src, src, dst)) return compared;
            }
        }
    }
    return compared;
}

// ---- Negative controls ----------------------------------------------------

Word sign(Word v, unsigned w) { return (v >> (w - 1)) & 1; }

struct Mutant {
    const char* name;
    Op op;
    unsigned min_width, max_width;  // widths at which the defect is observable
    Word (*impl)(Word, Word, unsigned);
};

constexpr Mutant kMutants[] = {
    {"trunc: identity", Op::trunc, 8, 32, [](Word a, Word, unsigned) { return a; }},
    {"negate: complement", Op::negate, 8, 64, [](Word a, Word, unsigned w) { return low(~a, w); }},
    {"negate: unmasked", Op::negate, 8, 32, [](Word a, Word, unsigned) { return ~a + 1; }},
    {"invert: unmasked", Op::invert, 8, 32, [](Word a, Word, unsigned) { return ~a; }},
    {"popcount: ignores width", Op::popcount, 8, 32,
     [](Word a, Word, unsigned) { return oracle(Op::popcount, a, 0, 64); }},
    {"add: unmasked", Op::add, 8, 32, [](Word a, Word b, unsigned) { return a + b; }},
    {"sub: unmasked", Op::sub, 8, 32, [](Word a, Word b, unsigned) { return a - b; }},
    {"mul: unmasked", Op::mul, 8, 32, [](Word a, Word b, unsigned) { return a * b; }},
    {"mul: 32-bit operands", Op::mul, 64, 64,
     [](Word a, Word b, unsigned) { return low(a, 32) * low(b, 32); }},
    {"equal: unmasked", Op::equal, 8, 32,
     [](Word a, Word b, unsigned) { return Word{a == b}; }},
    {"less: unmasked", Op::less, 8, 32, [](Word a, Word b, unsigned) { return Word{a < b}; }},
    {"less: signed", Op::less, 8, 64,
     [](Word a, Word b, unsigned w) { return oracle(Op::sless, a, b, w); }},
    {"less: inclusive", Op::less, 8, 64,
     [](Word a, Word b, unsigned w) { return Word{low(a, w) <= low(b, w)}; }},
    {"sless: unsigned", Op::sless, 8, 64,
     [](Word a, Word b, unsigned w) { return Word{low(a, w) < low(b, w)}; }},
    {"sless: sign of difference", Op::sless, 8, 64,
     [](Word a, Word b, unsigned w) { return sign(a - b, w); }},
    {"less_equal: strict", Op::less_equal, 8, 64,
     [](Word a, Word b, unsigned w) { return Word{low(a, w) < low(b, w)}; }},
    {"sless_equal: strict", Op::sless_equal, 8, 64,
     [](Word a, Word b, unsigned w) { return oracle(Op::sless, a, b, w); }},
    {"carry: only out of bit 63", Op::carry, 8, 32,
     [](Word a, Word b, unsigned) { return Word{a + b < a}; }},
    {"carry: inclusive", Op::carry, 8, 64,
     [](Word a, Word b, unsigned w) { return Word{low(a + b, w) <= low(a, w)}; }},
    {"scarry: carry", Op::scarry, 8, 64,
     [](Word a, Word b, unsigned w) { return oracle(Op::carry, a, b, w); }},
    {"scarry: result sign", Op::scarry, 8, 64,
     [](Word a, Word b, unsigned w) { return sign(a + b, w); }},
    {"sborrow: borrow", Op::sborrow, 8, 64,
     [](Word a, Word b, unsigned w) { return Word{low(a, w) < low(b, w)}; }},
    {"sborrow: addition rule", Op::sborrow, 8, 64,
     [](Word a, Word b, unsigned w) { return oracle(Op::scarry, a, b, w); }},
    {"sborrow: scarry of negation", Op::sborrow, 8, 64,  // wrong only for b = minimum
     [](Word a, Word b, unsigned w) { return oracle(Op::scarry, a, low(~b + 1, w), w); }},
};

struct ConvMutant {
    const char* name;
    Conv conv;
    Word (*impl)(Word, unsigned, unsigned);
};

constexpr ConvMutant kConvMutants[] = {
    {"sext: zero fill", Conv::sext, [](Word v, unsigned src, unsigned) { return low(v, src); }},
    {"sext: result unmasked", Conv::sext,
     [](Word v, unsigned src, unsigned) { return oracle(Conv::sext, v, src, 64); }},
    {"zext: sign fill", Conv::zext,
     [](Word v, unsigned src, unsigned dst) { return oracle(Conv::sext, v, src, dst); }},
    {"zext: source unmasked", Conv::zext,
     [](Word v, unsigned, unsigned dst) { return low(v, dst); }},
    {"subpiece: offset in bits", Conv::subpiece,
     [](Word v, unsigned offset, unsigned dst) { return low(v >> (offset % 64), dst); }},
    {"subpiece: result unmasked", Conv::subpiece,
     [](Word v, unsigned offset, unsigned) { return oracle(Conv::subpiece, v, offset, 64); }},
    {"subpiece: offset wraps", Conv::subpiece,
     [](Word v, unsigned offset, unsigned dst) { return low(v >> (offset * 8 % 64), dst); }},
};

// ---- Reporting ------------------------------------------------------------

struct Report {
    Word checks = 0;
    Word failures = 0;

    static constexpr Word kPrintLimit = 40;

    bool should_print() { return ++failures <= kPrintLimit; }

    void expect(bool ok, const char* what, std::size_t index) {
        ++checks;
        if (!ok && should_print()) std::printf("FAIL %s [%zu]\n", what, index);
    }
};

unsigned long long ull(Word v) { return v; }

void check_literals(Report& report) {
    for (std::size_t i = 0; i < std::size(kGolden); ++i) {
        const Golden& g = kGolden[i];
        report.expect(oracle(g.op, g.a, g.b, g.w) == g.want, "oracle vs literal", i);
        report.expect(kGoldenGot[i] == g.want, info(g.op).name, i);
    }
    for (std::size_t i = 0; i < std::size(kGoldenConv); ++i) {
        const GoldenConv& g = kGoldenConv[i];
        report.expect(oracle(g.conv, g.v, g.from, g.dst) == g.want, "oracle vs literal conversion", i);
        report.expect(kGoldenConvGot[i] == g.want, conv_name(g.conv), i);
    }
    for (std::size_t i = 0; i < std::size(kGoldenBool); ++i) {
        const GoldenBool& g = kGoldenBool[i];
        report.expect(kGoldenBoolGot[i][0] == g.both, "bool_and", i);
        report.expect(kGoldenBoolGot[i][1] == g.either, "bool_or", i);
        report.expect(kGoldenBoolGot[i][2] == g.differ, "bool_xor", i);
        report.expect(kGoldenBoolGot[i][3] == g.not_a, "bool_negate", i);
    }
    for (std::size_t i = 0; i < kMaskGot.size(); ++i) {
        report.expect(kMaskGot[i] == kMaskWant[i], "mask", i);
    }
}

void check_oracle_8bit(Report& report) {
    for (const OpInfo& entry : kOps) {
        for (int a = 0; a < 256; ++a) {
            for (int b = 0; b < (entry.unary ? 1 : 256); ++b) {
                const Word want = static_cast<Word>(native8(entry.op, a, b));
                const Word got = oracle(entry.op, static_cast<Word>(a), static_cast<Word>(b), 8);
                ++report.checks;
                if (got != want && report.should_print()) {
                    std::printf("FAIL oracle %s/8 a=%x b=%x got=%llx want=%llx\n", entry.name,
                                static_cast<unsigned>(a), static_cast<unsigned>(b), ull(got), ull(want));
                }
            }
        }
    }
}

void check_subject(Report& report) {
    for (const unsigned w : kWidths) {
        const std::vector<Word> values = corpus(w);
        for (const OpInfo& entry : kOps) {
            const Op op = entry.op;
            report.checks += sweep(
                op, w, values, [op](Word a, Word b, unsigned bits) { return subject(op, a, b, bits); },
                [&](Word a, Word b, Word got, Word want) {
                    if (report.should_print()) {
                        std::printf("FAIL %s/%u a=%llx b=%llx got=%llx want=%llx\n", entry.name, w,
                                    ull(a), ull(b), ull(got), ull(want));
                    }
                    return true;
                });
        }
    }
    for (const Conv conv : {Conv::sext, Conv::zext, Conv::subpiece}) {
        report.checks += sweep(
            conv,
            [conv](Word v, unsigned from, unsigned dst) { return subject(conv, v, from, dst); },
            [&](Word v, unsigned from, unsigned dst, Word got, Word want) {
                if (report.should_print()) {
                    std::printf("FAIL %s v=%llx from=%u dst=%u got=%llx want=%llx\n",
                                conv_name(conv), ull(v), from, dst, ull(got), ull(want));
                }
                return true;
            });
    }
}

template <class Call>
bool rejects(Call call) {
    try {
        static_cast<void>(call());
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

void check_bad_widths(Report& report) {
    for (const unsigned bad : kBadWidths) {
        for (const OpInfo& entry : kOps) {
            report.expect(rejects([&] { return subject(entry.op, 1, 1, bad); }), entry.name, bad);
        }
        report.expect(rejects([&] { return pc::mask(bad); }), "mask", bad);
        report.expect(rejects([&] { return pc::sext(1, bad, 64); }), "sext source width", bad);
        report.expect(rejects([&] { return pc::sext(1, 8, bad); }), "sext result width", bad);
        report.expect(rejects([&] { return pc::zext(1, bad, 64); }), "zext source width", bad);
        report.expect(rejects([&] { return pc::zext(1, 8, bad); }), "zext result width", bad);
        report.expect(rejects([&] { return pc::subpiece(1, 0, bad); }), "subpiece width", bad);
    }
}

// Returns the number of (defect, width) controls run.
unsigned check_mutants(Report& report) {
    unsigned controls = 0;
    const auto expect_caught = [&](bool caught, const char* name, unsigned w) {
        ++controls;
        ++report.checks;
        if (!caught && report.should_print()) {
            std::printf("FAIL undetected defect \"%s\" width=%u\n", name, w);
        }
    };
    for (const unsigned w : kWidths) {
        const std::vector<Word> values = corpus(w);
        for (const Mutant& mutant : kMutants) {
            if (w < mutant.min_width || w > mutant.max_width) continue;
            bool caught = false;
            sweep(mutant.op, w, values, mutant.impl, [&](Word, Word, Word, Word) {
                caught = true;
                return false;
            });
            expect_caught(caught, mutant.name, w);
        }
    }
    for (const ConvMutant& mutant : kConvMutants) {
        bool caught = false;
        sweep(mutant.conv, mutant.impl, [&](Word, unsigned, unsigned, Word, Word) {
            caught = true;
            return false;
        });
        expect_caught(caught, mutant.name, 0);
    }
    return controls;
}

}  // namespace

int main() {
    Report report;
    check_literals(report);
    check_oracle_8bit(report);
    check_subject(report);
    check_bad_widths(report);
    const unsigned controls = check_mutants(report);
    std::printf("%s test_OpProof: checks=%llu failures=%llu negative_controls=%u\n",
                report.failures == 0 ? "PASS" : "FAIL", ull(report.checks), ull(report.failures),
                controls);
    return report.failures == 0 ? 0 : 1;
}
