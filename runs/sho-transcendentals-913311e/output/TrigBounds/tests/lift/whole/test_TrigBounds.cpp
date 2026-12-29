#include "fp_trig.hpp"

#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
using namespace pcode;
using Word = std::uint64_t;
constexpr Word j = Word{1} << 63;
constexpr TrigOp ops[] = {TrigOp::sine, TrigOp::cosine, TrigOp::tangent};
#define CHECK(e) do { if (!(e)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #e); std::abort(); } } while (false)

F80 ext(u16 se, Word sig) {
    F80 v{};
    for (unsigned i = 0; i < 8; ++i) v.bytes[i] = static_cast<u8>(sig >> (8 * i));
    v.bytes[8] = static_cast<u8>(se);
    v.bytes[9] = static_cast<u8>(se >> 8);
    return v;
}

void tiny_angle(u16 se, Word sig) {
    const F80 x = ext(se, sig);
    for (const auto op : ops) {
        // At the very least normal the exact nonzero sine is tiny *before*
        // rounding. Values one input ulp away are safely normal, both signs.
        const bool tiny_sin = op == TrigOp::sine && (se & 0x7fffu) == 1 && sig == j;
        const F80 expected = op == TrigOp::cosine ? ext(0x3fff, j) : x;
        const bool wanted_pe = sig != 0;
        const bool wanted_up = wanted_pe && op != TrigOp::tangent;
        bool pe = !wanted_pe, up = !wanted_up;
        F80 y = x;  // destructive destination may legally alias the input
        const Status status = fp_trig_rne(op, y, y, pe, up);
        if (tiny_sin) {
            CHECK(status != Status::ok && y.bytes == x.bytes);
            CHECK(pe == !wanted_pe && up == !wanted_up);
        } else {
            CHECK(status == Status::ok && y.bytes == expected.bytes);
            CHECK(pe == wanted_pe && up == wanted_up);
        }
    }
}

void refusal(const F80& x) {
    const F80 sentinel = ext(0xbfff, 0xdeadbeefeeddccbbull);
    for (const auto op : ops) {
        for (const bool initial : {false, true}) {
            F80 y = sentinel;
            bool pe = initial, up = !initial;
            CHECK(fp_trig_rne(op, x, y, pe, up) != Status::ok);
            CHECK(y.bytes == sentinel.bytes && pe == initial && up == !initial);
        }
    }
}
}  // namespace

int main() {
    for (const u16 sign : {u16{0}, u16{0x8000}}) {
        tiny_angle(sign, 0);
        tiny_angle(sign | 1u, j);
        tiny_angle(sign | 1u, j + 1);
        tiny_angle(sign | 2u, j);
        tiny_angle(sign | (0x3fffu - 34u), ~Word{}); // predecessor of 2^-33
        tiny_angle(sign | (0x3fffu - 33u), j);       // RNE cell unchanged at switch
        for (const auto x : {ext(sign, 1), ext(sign, j), ext(sign | 1u, 0),
                             ext(sign | 0x3fffu, j - 1), ext(sign | 0x7fffu, j),
                             ext(sign | 0x7fffu, j + 1)}) refusal(x);
        // A large finite input inside the instruction's C2 limit, but no
        // certified int32 quadrant. Also test failed Q32 ingress at 2^32.
        refusal(ext(sign | (0x3fffu + 31u), 0xe000000000000000ull));
        refusal(ext(sign | (0x3fffu + 32u), j));
    }
}
