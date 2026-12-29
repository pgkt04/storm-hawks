// Invented wire words only. --emit writes the disjoint observations for the
// independent fixed-grid integer oracle; in-place checks run in both modes.
#include "matrix_product.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <string_view>

namespace {
namespace wire = whole::matrix_wire;
using wire::Matrix;
using wire::Vector;
using wire::u32;
using Four = std::array<u32, 4>;
static_assert(sizeof(Matrix) == 64 && sizeof(Vector) == 12);
constexpr u32 sign = 0x80000000u, one = 0x3f800000u, half = 0x3f000000u,
              two = 0x40000000u, mnorm = 0x00800000u, largest = 0x7f7fffffu;
constexpr Four ones{one, one, one, one};
bool emit;
unsigned serial;

template<class T> T canary() {
    T words{};
    for (unsigned i = 0; i < words.size(); ++i) words[i] = 0xffc0b000u + i;
    return words;
}

template<class T> void dump(const T& words) {
    for (std::size_t i = 0; i < words.size(); ++i)
        std::printf(i ? ",%08x" : "%08x", static_cast<unsigned>(words[i]));
}

template<class L, class O> void observe(const char* group, const L& left, const Matrix& right,
                                        bool accepted, const O& out) {
    ++serial;
    if (!emit) return;
    std::printf("%u\t%s\t%c\t", serial, group, left.size() == 16 ? 'M' : 'N');
    dump(left); std::putchar('\t'); dump(right);
    std::printf("\t%u\t", unsigned(accepted)); dump(out); std::putchar('\n');
}

void insist(bool ok, const char* group, const char* reason) {
    if (!ok) {
        std::fprintf(stderr, "ProductBounds #%u %s: %s\n", serial, group, reason);
        std::abort();
    }
}

void matrix(const char* group, const Matrix& left, const Matrix& right,
            const std::optional<Matrix>& expected = {}) {
    const auto before = canary<Matrix>();
    Matrix a = left, b = right, out = before;
    const bool passed = wire::multiply(out, a, b);
    observe(group, left, right, passed, out);
    insist(passed == expected.has_value() && out == (expected ? *expected : before) &&
           a == left && b == right, group, "disjoint status/data");
    const bool left_ok = wire::multiply(a, a, b);
    insist(left_ok == passed && a == (expected ? *expected : left) && b == right, group, "out=left");
    a = left;
    const bool right_ok = wire::multiply(b, a, b);
    insist(right_ok == passed && b == (expected ? *expected : right) && a == left, group, "out=right");
}

void normal(const char* group, const Vector& input, const Matrix& matrix_in,
            const std::optional<Vector>& expected = {}) {
    const auto before = canary<Vector>();
    Vector v = input, out = before;
    Matrix m = matrix_in;
    const bool passed = wire::transform_normal(out, v, m);
    observe(group, input, matrix_in, passed, out);
    insist(passed == expected.has_value() && out == (expected ? *expected : before) &&
           v == input && m == matrix_in, group, "disjoint status/data");
    const bool alias_ok = wire::transform_normal(v, v, m);
    insist(alias_ok == passed && v == (expected ? *expected : input) && m == matrix_in, group, "out=input");
}

// Only used with the small signed integers in the orientation fixtures.
u32 integer(int n) {
    if (n == 0) return 0;
    const auto mag = static_cast<u32>(n < 0 ? -n : n);
    const unsigned top = std::bit_width(mag) - 1;
    return (n < 0 ? sign : 0) | ((127u + top) << 23) | ((mag << (23 - top)) & 0x7fffffu);
}

template<std::size_t N> std::array<u32, N> words(const std::array<int, N>& small) {
    std::array<u32, N> out{};
    std::transform(small.begin(), small.end(), out.begin(), integer);
    return out;
}

void dot(const char* group, Four a, Four b, std::optional<u32> expected = {}) {
    Matrix left, right;
    for (unsigned i = 0; i < 16; ++i) {
        left[i] = a[i % 4];
        right[i] = b[i / 4];
    }
    if (!expected) { matrix(group, left, right); return; }
    Matrix answer;
    answer.fill(*expected);
    matrix(group, left, right, answer);
}

void permutations(const char* group, Four terms) {
    std::array<unsigned, 4> order{0, 1, 2, 3};
    do {
        dot(group, {terms[order[0]], terms[order[1]], terms[order[2]], terms[order[3]]}, ones);
    } while (std::next_permutation(order.begin(), order.end()));
}

void cases() {
    const auto a = words<16>({1,-2,3,4,-5,6,7,-8,9,10,-11,12,13,-14,15,16});
    const auto b = words<16>({2,3,5,-7,11,-13,17,19,-23,29,31,37,41,43,-47,53});
    matrix("layout", a, b, words<16>({75,288,-124,278,-433,-234,670,-16,873,94,-690,356,183,1344,-460,1046}));
    normal("layout", words<3>({2,-3,5}), b, words<3>({-144,190,114}));

    for (unsigned pattern = 0; pattern < 16; ++pattern) {
        Four x{0,sign,0,sign}, y{};
        for (unsigned k = 0; k < 4; ++k) y[k] = one | ((pattern & (1u << k) ? sign : 0) ^ x[k]);
        dot("zero-signs", x, y, pattern == 15 ? std::nullopt : std::optional<u32>(0));
    }
    dot("cancel", {one,one|sign,two,two|sign}, ones, 0);
    dot("cancel", {largest,largest|sign,0,sign}, ones, 0);
    dot("cancel", {two,one|sign,sign,0}, ones, one);
    dot("mantissa", {one+1,0,0,0}, {two,one,one,one}, two+1);
    // Each of these has rounded or non-normal intermediates even though a
    // chosen final expression could mask the loss, including a fused pair.
    dot("bad-product", {one+1,(one+1)|sign,0,0}, {one+1,one+1,one,one});
    dot("bad-product", {largest,0,0,0}, {two,one,one,one});
    dot("bad-product", {mnorm,0,0,0}, {half,one,one,one});
    dot("bad-product", {mnorm,0,0,0}, {one-1,one,one,one});
    dot("bad-sum", {mnorm,(mnorm+1)|sign,0,0}, ones);
    dot("bad-sum", {(mnorm+1)|sign,(mnorm+1)|sign,mnorm,0}, ones); // tiny non-prefix pair, normal final
    dot("bad-sum", {largest,mnorm,0,0}, ones);
    dot("bad-sum", {one,0x2f800000u,0,0}, ones); // exponent gap 32
    dot("bad-sum", {one,0x2f000000u,0,0}, ones); // exponent gap 33
    constexpr u32 p22=0x4a800000u, p23=0x4b000000u, p24=0x4b800000u;
    permutations("pair-inexact", {p24,p24|sign,one,two});
    permutations("triple-inexact", {p23,p23|sign,one,p23}); // every pair exact
    permutations("full-inexact", {p22,p22,p22,p22+2}); // 4*2^22+1; every proper subset exact
    permutations("pair-overflow", {largest,largest|sign,largest,largest|sign});

    for (u32 exponent = 1; exponent < 255; ++exponent) {
        for (u32 s : {0u,sign}) {
            const u32 w = s | (exponent << 23) | 0x005a314du;
            dot("binade-one", {0,0,0,w}, ones, w);
            dot("binade-two", {0,0,0,w}, {one,one,one,two},
                exponent == 254 ? std::nullopt : std::optional<u32>(w + mnorm));
            dot("binade-half", {0,0,0,w}, {one,one,one,half},
                exponent == 1 ? std::nullopt : std::optional<u32>(w - mnorm));
        }
    }
    const Vector v{one,one,one};
    Matrix ident{};
    for (unsigned j = 0; j < 4; ++j) ident[5*j] = one;
    auto m = ident;
    m[15] = one+1;
    const auto similar = m; // independent input objects, only last result fails
    matrix("late-product", similar, m);
    m[12] = largest|sign; m[13] = one+3; m[14] = mnorm; m[15] = largest;
    normal("no-translation", v, m, v);
    m[3] = p24; m[7] = p24|sign; m[11] = one;
    normal("hidden", v, m); // visible answers all exact; hidden pair inexact
    m[3] = largest; m[7] = m[11] = 0;
    normal("hidden", Vector{two,one,one}, m); // overflow only in hidden product
    m[3] = m[7] = m[11] = sign;
    normal("hidden", v, m); // all -0 without seed, +0 with seed
    m[7] = 0;
    normal("hidden", v, m, v); // mixed zeros => always +0 under RN
    m[3] = one; m[7] = one|sign; m[11] = 0;
    normal("hidden", v, m, v);

    for (u32 bad : {1u,0x807fffffu,0x7f800000u,0xff800000u,0x7f800001u,0xffc04321u}) {
        for (unsigned j = 0; j < 16; ++j) {
            m = ident; m[j] = bad;
            matrix("input-class", m, ident); matrix("input-class", ident, m);
            normal("input-class", v, m); // includes elements in ignored row 3
        }
        for (unsigned j = 0; j < 3; ++j) {
            auto u = v; u[j] = bad; normal("input-class", u, ident);
        }
    }
}
} // namespace

int main(int argc, char** argv) {
    if (argc > 2 || (argc == 2 && std::string_view(argv[1]) != "--emit")) return 2;
    emit = argc == 2;
    cases();
    if (emit) std::printf("END\t%u\n", serial);
    return 0;
}
