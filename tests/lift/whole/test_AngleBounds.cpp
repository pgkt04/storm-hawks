// Invented binary80 components. Rational certificates: certify_angle.py.
#include "fp_angle.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
using namespace pcode;
using Word = std::uint64_t;
constexpr Word unit = Word{1} << 63, full = ~Word{0};
constexpr Word pi_sig = 0xc90fdaa22168c235ULL;
constexpr int top = 16383;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); std::exit(EXIT_FAILURE); } } while (false)

constexpr F80 normal(Word sig, int exponent, bool neg = false) {
    const auto se = static_cast<unsigned>(16383 + exponent) | (neg ? 0x8000u : 0u);
    F80 x{};
    for (unsigned i = 0; i < 8; ++i) x.bytes[i] = static_cast<u8>(sig >> (8*i));
    x.bytes[8] = static_cast<u8>(se);
    x.bytes[9] = static_cast<u8>(se >> 8);
    return x;
}

void expect(F80 y, F80 x, F80 expected, bool up) {
    bool pe = false, inc = !up;
    F80 alias = y;
    CHECK(fp_atan2_rne(alias, x, alias, pe, inc) == Status::ok);
    CHECK(alias.bytes == expected.bytes && pe && inc == up);
    pe = false;
    inc = !up;
    CHECK(fp_atan2_rne(y, x, x, pe, inc) == Status::ok);
    CHECK(x.bytes == expected.bytes && pe && inc == up);
}

void tiny(F80 y, F80 x) {
    for (bool seed : {false, true}) {
        bool pe = seed, inc = !seed;
        F80 alias = x;
        CHECK(fp_atan2_rne(y, alias, alias, pe, inc) == fp_arith_detail::tiny);
        CHECK(alias.bytes == x.bytes && pe == seed && inc == !seed);
    }
}

void polynomial() {
    // Two distinct approaches to 1/2 from below, then r just below
    // powers of two across the adaptive series and binade boundaries.
    struct Row { int gap; Word sig; int exponent; bool up; };
    constexpr Row rows[] = {
        { 1, 0xed63382b0dda7b44ULL,  -2, true},
        { 2, 0xed63382b0dda7b45ULL,  -2, true},
        { 3, 0xfadbafc96406eb14ULL,  -3, false},
        { 4, 0xfeadd4d5617b6e32ULL,  -4, true},
        { 7, 0xfffaaadddb94d5bbULL,  -7, true},
        {10, 0xffffeaaaaddddd4bULL, -10, true},
        {20, 0xfffffffffeaaaaaaULL, -20, true},
        {27, 0xfffffffffffffaaaULL, -27, true},
        {28, 0xfffffffffffffeaaULL, -28, true},
        {31, 0xfffffffffffffffaULL, -31, true},
        {32, 0xfffffffffffffffeULL, -32, true},
    };
    for (bool neg : {false, true}) {
        for (const auto& r : rows) {
            const auto y = normal(r.gap == 1 ? unit : full, top-r.gap, neg);
            const auto x = normal(r.gap == 1 ? unit+1 : unit, top);
            expect(y, x, normal(r.sig, r.exponent, neg), r.up);
        }
        for (int d : {33, 40, 41, 65, 66, 67, 16381, 16382})
            expect(normal(full, top-d, neg), normal(unit, top), normal(full, -d, neg), true);
    }
}

void near_minimum() {
    constexpr Word three_halves = 0xc000000000000000ULL;
    constexpr Word seven_fourths = 0xe000000000000000ULL;
    struct Row { Word y, x, sig; int offset; bool up; };
    constexpr Row ratios[] = {
        {unit, unit, unit, 0, true},
        {unit+1, unit, unit+1, 0, true},
        {full, full-1, unit+1, 0, true},
        {full-1, full, full, -1, true},
        {unit, seven_fourths, 0x9249249249249249ULL, -1, false},
        {unit, three_halves, 0xaaaaaaaaaaaaaaabULL, -1, true},
        {seven_fourths, three_halves, 0x9555555555555555ULL, 0, false},
    };
    // The quotient may be exactly min-normal even though atan is tiny;
    // neighboring rational quotients on the upper side must still succeed.
    for (bool neg : {false, true}) {
        for (int d : {65, 66, 16381, 16382}) for (const auto& r : ratios) {
            const auto y = normal(r.y, top-d, neg), x = normal(r.x, top);
            if (d == 16382 && r.y <= r.x) tiny(y, x);
            else expect(y, x, normal(r.sig, r.offset-d, neg), r.up);
        }
        for (int d : {16383, 32765}) tiny(normal(full, top-d, neg), normal(unit, top));
    }
}

void reflections() {
    // At gap 65 the positive offset above pi/2 crosses its rounded
    // representative. At 66 it does not. The result bits alone miss this.
    for (bool neg : {false, true}) for (int d : {65, 66, 80, 81, 97, 98, 160, 161, 32765}) {
        expect(normal(unit, top-d, neg), normal(unit, top, true), normal(pi_sig, 1, neg), true);
        for (bool nx : {false, true}) {
            expect(normal(unit, top, neg), normal(unit, top-d, nx), normal(pi_sig, 0, neg),
                   !nx || d != 65);
        }
    }
    F80 both{};
    both.bytes[9] = 0x80;
    bool pe = false, inc = false;
    CHECK(fp_atan2_rne(both, both, both, pe, inc) == Status::ok);
    CHECK(both.bytes == normal(pi_sig, 1, true).bytes && pe && inc);
    both = {};
    CHECK(fp_atan2_rne(both, both, both, pe, inc) == Status::ok);
    CHECK(both.bytes == F80{}.bytes && !pe && !inc);
}
} // namespace

int main() {
    polynomial();
    near_minimum();
    reflections();
}
