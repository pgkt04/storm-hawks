// Invented binary32 words only. No client, guest memory, D3DX or host FP.
#include "matrix_product.hpp"

#include <array>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
namespace wire = whole::matrix_wire;
using wire::Matrix;
using wire::Vector;
using wire::u32;
#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "ExactProduct:%d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

constexpr u32 sign = 0x80000000u, one = 0x3f800000u, two = 0x40000000u;
constexpr u32 three = 0x40400000u, four = 0x40800000u, half = 0x3f000000u;
constexpr u32 least = 0x00800000u, greatest = 0x7f7fffffu, limit = 0x4b800000u; // 2^24

void matrix_hold(const Matrix& left, const Matrix& right) {
    Matrix a = left, b = right, out;
    out.fill(0x7fc00055u);
    const Matrix before = out;
    CHECK(!wire::multiply(out, a, b));
    CHECK(out == before && a == left && b == right);
    CHECK(!wire::multiply(a, a, b));
    CHECK(a == left && b == right);
    CHECK(!wire::multiply(b, a, b));
    CHECK(a == left && b == right);
}

void normal_hold(const Vector& in, const Matrix& right) {
    Vector v = in;
    Matrix m = right;
    constexpr Vector before{0x7fc00011u, 0x7fc00022u, 0x7fc00033u};
    Vector out = before;
    CHECK(!wire::transform_normal(out, v, m));
    CHECK(out == before && v == in && m == right);
    CHECK(!wire::transform_normal(v, v, m));
    CHECK(v == in && m == right);
}

void row_order_and_alias() {
    constexpr Matrix left{
        one, sign | two, three, four,
        two, one, 0, sign | one,
        0, one, sign | one, two,
        sign | one, 0, two, one};
    constexpr Matrix right{
        one, two, three, four,
        sign | one, one, 0, two,
        two, 0, sign | one, one,
        three, sign | two, one, 0};
    // [21 -8 4 3; -2 7 5 10; 3 -3 3 1; 6 -4 -4 -2].
    constexpr Matrix expected{
        0x41a80000u, 0xc1000000u, four, three,
        sign | two, 0x40e00000u, 0x40a00000u, 0x41200000u,
        three, sign | three, three, one,
        0x40c00000u, sign | four, sign | four, sign | two};
    Matrix a = left, b = right, out;
    CHECK(wire::multiply(out, a, b));
    CHECK(out == expected && a == left && b == right);
    CHECK(wire::multiply(a, a, b));
    CHECK(a == expected && b == right);
    a = left;
    CHECK(wire::multiply(b, a, b));
    CHECK(b == expected && a == left);

    // (1,-2,3) gives (9,+0,+0); no translation, division or normalization.
    struct Box { Vector v; u32 guard; } src{{one, sign | two, three}, 0x7fc00001u}, dst{{}, 0x7fc00002u};
    const Vector original = src.v, result{0x41100000u, 0, 0};
    CHECK(wire::transform_normal(dst.v, src.v, right));
    CHECK(dst.v == result && dst.guard == 0x7fc00002u && src.v == original);
    CHECK(wire::transform_normal(src.v, src.v, right));
    CHECK(src.v == result && src.guard == 0x7fc00001u);
}

void exact_extremes() {
    const Matrix diag{0x3fc00000u, 0, 0, 0, 0, least, 0, 0, 0, 0, greatest, 0, 0, 0, 0, one + 1};
    const Matrix scale{half, 0, 0, 0, 0, sign | one, 0, 0, 0, 0, sign | one, 0, 0, 0, 0, two};
    const Matrix expected{0x3f400000u, 0, 0, 0, 0, sign | least, 0, 0,
                          0, 0, sign | greatest, 0, 0, 0, 0, two + 1};
    Matrix out;
    CHECK(wire::multiply(out, diag, scale) && out == expected);
    Vector v{diag[0], least, greatest};
    const Vector normal{expected[0], expected[5], expected[10]};
    CHECK(wire::transform_normal(v, v, scale) && v == normal);
}

void zero_signs() {
    // Every dot has the same product signs. Test both multiplication orders
    // and every sign pattern, including -0 proper subsets with a +0 sibling.
    for (unsigned a = 0; a < 16; ++a) {
        for (unsigned b = 0; b < 16; ++b) {
            for (u32 magnitude : {0u, one}) {
                Matrix left, right;
                Vector in;
                for (std::size_t i = 0; i < 4; ++i) {
                    const u32 x = magnitude | ((a >> i) & 1u ? sign : 0u);
                    const u32 y = (one ^ magnitude) | ((b >> i) & 1u ? sign : 0u);
                    if (i < 3) in[i] = x;
                    for (std::size_t j = 0; j < 4; ++j) {
                        left[4 * j + i] = x;
                        right[4 * i + j] = y;
                    }
                }
                if ((a ^ b) == 15) matrix_hold(left, right);
                else {
                    Matrix out;
                    CHECK(wire::multiply(out, left, right) && out == Matrix{});
                }
                if (((a ^ b) & 7) == 7) normal_hold(in, right);
                else {
                    Vector out;
                    CHECK(wire::transform_normal(out, in, right) && out == Vector{});
                }
            }
        }
    }
    Matrix inactive{};
    inactive[3] = inactive[7] = inactive[11] = sign;
    normal_hold({one, one, one}, inactive);
}

// Only the last matrix row has nonzero coefficients. Test both the last
// visible and the discarded normal column against the same refusal rule.
void bad_sum(const std::array<u32, 4>& terms) {
    Matrix a{}, b{};
    for (std::size_t i = 0; i < 4; ++i) {
        a[12 + i] = one;
        b[4 * i + 3] = terms[i];
    }
    matrix_hold(a, b);
}

void bad_normal_sum(const Vector& terms) {
    for (std::size_t col : {2u, 3u}) {
        Matrix b{};
        for (std::size_t i = 0; i < 3; ++i) b[4 * i + col] = terms[i];
        normal_hold({one, one, one}, b);
    }
}

void subsets() {
    // Exactly one bad pair, even though the full result is exact. Move it
    // through every pair of positions (including nonadjacent leaves).
    for (std::size_t i = 0; i < 4; ++i) {
        for (std::size_t j = i + 1; j < 4; ++j) {
            std::array<u32, 4> terms;
            terms.fill(sign | two);
            terms[i] = limit;
            terms[j] = one;
            bad_sum(terms);
            if (j < 3) bad_normal_sum({terms[0], terms[1], terms[2]});
        }
    }
    // Exactly one bad triple: (2^24 - 2) + 1 + 2. A fourth -2 hides it.
    std::array<u32, 4> terms{limit - 2, one, two, sign | two};
    bad_normal_sum({terms[0], terms[1], terms[2]});
    for (std::size_t i = 0; i < 4; ++i) {
        bad_sum(terms);
        terms = {terms[3], terms[0], terms[1], terms[2]};
    }
    // Proper subsets all exact, full sum 2^24 + 1.
    bad_sum({limit - 3, one, one, two});
    bad_sum({greatest, sign | greatest, greatest, 0}); // hidden overflow
    // In units of 2^-149 take L = 2^23. L + (2L+2) - (L+2) = 2L;
    // every prefix is exact and normal but the outside pair sums to -2.
    bad_normal_sum({least, 0x01000001u, sign | (least + 2)});
    bad_normal_sum({one, sign | one, least}); // hidden sticky bit across a large gap
}

void products() {
    // Force a failure at the last multiplication, after earlier rows or
    // columns would already have replaced the destination in a streaming loop.
    const auto reject = [](u32 x, u32 y) {
        Matrix left{}, right{};
        left.fill(one);
        left[15] = x;
        right[15] = y;
        matrix_hold(left, right);
        for (std::size_t col : {2u, 3u}) {
            Matrix m{};
            m[8 + col] = y;
            normal_hold({one, one, x}, m);
        }
    };
    reject(one + 1, one + 1); // inexact in the low half of the product
    reject(greatest, two);
    reject(least, half); // exact but subnormal
    reject(least, one - 1); // inexact tie rounding up to smallest normal
    reject(least, least);

    // Inexact individual products cannot be excused by exact cancellation.
    Matrix m{};
    m[2] = one + 1;
    m[6] = sign | (one + 1);
    normal_hold({one + 1, one + 1, one}, m);
}

void invalid_inputs() {
    for (u32 mag : {1u, 0x007fffffu, 0x7f800000u, 0x7f800001u, 0x7fc00001u}) {
        for (u32 s : {0u, sign}) {
            for (std::size_t i = 0; i < 16; ++i) {
                // Zero coefficients must not bypass validation of either
                // operand, even for the unused translation row of a normal.
                Matrix bad{};
                bad[i] = s | mag;
                matrix_hold(bad, Matrix{});
                matrix_hold(Matrix{}, bad);
                normal_hold(Vector{}, bad);
                if (i < 3) {
                    Vector v{};
                    v[i] = s | mag;
                    normal_hold(v, Matrix{});
                }
            }
        }
    }
}
} // namespace

int main() {
    row_order_and_alias();
    exact_extremes();
    zero_signs();
    subsets();
    products();
    invalid_inputs();
}
