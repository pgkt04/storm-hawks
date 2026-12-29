// Synthetic wire words only. No client, import, native FP or graphics runtime.
#include "matrix_wire.hpp"

#include <array>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
namespace wire = whole::matrix_wire;
using wire::Matrix;
using wire::u32;
#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "MatrixWire:%d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

constexpr u32 neg_zero = 0x80000000u, one = 0x3f800000u;
constexpr Matrix original{
    0x7f7fffffu, neg_zero,    0x80800000u, 0,
    0x00800000u, 0xc152bdd5u, one,         0xbfa98765u,
    0x3e000337u, 0x40012345u, 0x417fedcbu, 0x91000222u,
    0xc05a4321u, 0x3f450765u, 0xff7fffffu, 0x81800101u};
constexpr Matrix transposed{
    0x7f7fffffu, 0x00800000u, 0x3e000337u, 0xc05a4321u,
    neg_zero,    0xc152bdd5u, 0x40012345u, 0x3f450765u,
    0x80800000u, one,         0x417fedcbu, 0xff7fffffu,
    0,           0xbfa98765u, 0x91000222u, 0x81800101u};

Matrix canary() {
    Matrix result;
    result.fill(0x7fc00badu);
    return result;
}

void accepted() {
    Matrix m = canary();
    m[0] = neg_zero;
    m[5] = 0xff7fffffu;
    m[10] = 0x00800000u;
    // Supply words from the destination; these positions must be overwritten.
    CHECK(wire::translation(m, m[0], m[5], m[10]));
    const Matrix moved{one, 0, 0, 0, 0, one, 0, 0, 0, 0, one, 0,
                       neg_zero, 0xff7fffffu, 0x00800000u, one};
    CHECK(m == moved);

    CHECK(wire::scaling(m, m[14], m[12], m[13]));
    const Matrix scaled{0x00800000u, 0, 0, 0, 0, neg_zero, 0, 0,
                        0, 0, 0xff7fffffu, 0, 0, 0, 0, one};
    CHECK(m == scaled);

    // A supplied zero is not a fixed structural zero: keep its sign in each lane.
    for (unsigned mask = 0; mask < 8; ++mask) {
        const u32 x = (mask & 1u) ? neg_zero : 0u;
        const u32 y = (mask & 2u) ? neg_zero : 0u;
        const u32 z = (mask & 4u) ? neg_zero : 0u;
        CHECK(wire::translation(m, x, y, z));
        CHECK(m[12] == x && m[13] == y && m[14] == z);
        CHECK(wire::scaling(m, x, y, z));
        CHECK(m[0] == x && m[5] == y && m[10] == z);
    }

    m = canary();
    Matrix source = original;
    CHECK(wire::transpose(m, source));
    CHECK(m == transposed && source == original);
    CHECK(wire::transpose(source, source));
    CHECK(source == transposed);
    CHECK(wire::transpose(source, source));
    CHECK(source == original);
}

void rejected() {
    const Matrix untouched = canary();
    constexpr std::array constructors{&wire::translation, &wire::scaling};
    // Smallest/largest subnormals, infinity, signaling NaN and quiet NaNs.
    for (u32 magnitude : {1u, 0x007fffffu, 0x7f800000u, 0x7f800001u,
                          0x7fc00000u, 0x7fffffffu}) {
        for (u32 sign : {u32{0}, neg_zero}) {
            const u32 invalid = sign | magnitude;
            for (const auto build : constructors) {
                for (std::size_t i = 0; i < 3; ++i) {
                    std::array<u32, 3> args{0x41001824u, neg_zero, one};
                    args[i] = invalid;
                    Matrix out = untouched;
                    CHECK(!build(out, args[0], args[1], args[2]));
                    CHECK(out == untouched);
                }
            }
            for (std::size_t i = 0; i < original.size(); ++i) {
                Matrix source = original;
                source[i] = invalid;
                const Matrix before = source;
                Matrix out = untouched;
                CHECK(!wire::transpose(out, source));
                CHECK(out == untouched && source == before);
                CHECK(!wire::transpose(source, source));
                CHECK(source == before);
            }
        }
    }
}
} // namespace

int main() {
    accepted();
    rejected();
}
