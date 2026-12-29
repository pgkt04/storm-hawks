// Invented binary32 words only. No client, dispatch, native FP or D3DX calls.
#include "matrix_wire.hpp"

#include <array>
#include <cstddef>
#include <cstdio>
#include <cstdlib>

namespace {
namespace wire = whole::matrix_wire;
using wire::Matrix;
using pcode::u32;

// Every old destination word is distinct and impossible in a successful result.
constexpr Matrix untouched{
    0xffc00100u, 0xffc00101u, 0xffc00102u, 0xffc00103u,
    0xffc00104u, 0xffc00105u, 0xffc00106u, 0xffc00107u,
    0xffc00108u, 0xffc00109u, 0xffc0010au, 0xffc0010bu,
    0xffc0010cu, 0xffc0010du, 0xffc0010eu, 0xffc0010fu,
};

void check(bool ok, const char* operation, std::size_t lane, u32 bits) {
    if (!ok) {
        std::fprintf(stderr, "WireProof: %s, input %zu = 0x%08x\n", operation, lane,
                     static_cast<unsigned>(bits));
        std::abort();
    }
}

void affine(std::size_t axis, u32 bits, bool accept) {
    std::array<u32, 3> xyz{0x80abcde1u, 0x7f7fffffu, 0x80000000u};
    xyz[axis] = bits;
    const auto [x, y, z] = xyz;
    Matrix translated{}, scaled{};
    translated[15] = scaled[15] = 0x3f800000u;
    for (std::size_t i = 0; i < xyz.size(); ++i) {
        translated[5 * i] = 0x3f800000u;
        translated[12 + i] = xyz[i];
        scaled[5 * i] = xyz[i];
    }

    Matrix out = untouched;
    check(wire::translation(out, x, y, z) == accept, "translation status", axis, bits);
    check(out == (accept ? translated : untouched), "translation data", axis, bits);
    out = untouched;
    check(wire::scaling(out, x, y, z) == accept, "scaling status", axis, bits);
    check(out == (accept ? scaled : untouched), "scaling data", axis, bits);
}

void transpose(std::size_t lane, u32 bits, bool accept) {
    // Distinct asymmetric tags. In particular, swapping +0 and -0 must be visible.
    Matrix original{
        0x00800000u, 0x80000000u, 0x3f800001u, 0xbfffffffu,
        0x00000000u, 0x7f7fffffu, 0x80800001u, 0x4813579bu,
        0x3f7fffffu, 0x81234567u, 0xff7fffffu, 0xc92468acu,
        0xdeadbeefu, 0x80800000u, 0x00800001u, 0x4b7fffffu,
    };
    original[lane] = bits;
    Matrix expected = untouched;
    if (accept) {
        constexpr std::array<std::size_t, 16> source{
            0, 4, 8, 12,  1, 5, 9, 13,  2, 6, 10, 14,  3, 7, 11, 15,
        };
        for (std::size_t i = 0; i < source.size(); ++i) expected[i] = original[source[i]];
    }

    Matrix in = original;
    Matrix out = untouched;
    check(wire::transpose(out, in) == accept, "disjoint status", lane, bits);
    check(in == original, "disjoint source", lane, bits);
    check(out == expected, "disjoint output", lane, bits);
    check(wire::transpose(in, in) == accept, "in-place status", lane, bits);
    check(in == (accept ? expected : original), "in-place output", lane, bits);
}
} // namespace

int main() {
    // Both signs, every exponent, fractions on both sides of the quiet bit,
    // a mixed-bit payload and both ends of each exponent bin.
    constexpr std::array<u32, 7> fractions{
        0, 1, 0x003fffffu, 0x00400000u, 0x0055aa55u, 0x007ffffeu, 0x007fffffu,
    };
    for (u32 prefix = 0; prefix < 512; ++prefix) {
        for (u32 fraction : fractions) {
            // Decide from the generator fields, before assembling the input word.
            const u32 exponent = prefix & 255u;
            const bool accept = exponent == 0 ? fraction == 0 : exponent != 255;
            const u32 bits = (prefix << 23) | fraction;
            for (std::size_t axis = 0; axis < 3; ++axis) affine(axis, bits, accept);
            for (std::size_t lane = 0; lane < 16; ++lane) transpose(lane, bits, accept);
        }
    }
}
