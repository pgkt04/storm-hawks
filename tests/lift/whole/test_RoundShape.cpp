#include "x87_unit.hpp"

#include <cstdint>
#include <cstdio>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Word = std::uint64_t;
constexpr Word one = Word{1} << 63;

F80 raw(unsigned e, Word sig, bool negative) {
    F80 v{};
    for (unsigned i = 0; i < 8; ++i) v.bytes[i] = static_cast<u8>(sig >> (8 * i));
    v.bytes[8] = static_cast<u8>(e + 0x3fffu);
    v.bytes[9] = static_cast<u8>(((e + 0x3fffu) >> 8) | (negative ? 0x80u : 0u));
    return v;
}

// Each first input is nonintegral. Repeating the operation must then clear
// C1 without losing sticky PE, even when the first rounding carried to 2^63.
bool twice(F80 input, F80 expected, u16 cw, bool increment) {
    GuestMemory ram;
    Unit unit;
    constexpr u16 initial = 0x7501;  // TOP=6; C3/C2/C0 set; masked IE already sticky
    Unit::Image img{cw, static_cast<u16>(initial | (increment ? 0 : 0x200)),
                    0x40, 0, {}, FpStatus::conditions};
    img.physical[6] = input;
    if (unit.restore(img) != Status::ok) return false;
    auto host = unit.with_memory(ram);
    for (u32 pc : {0x1200u, 0x1202u}) {
        if (host.frndint(Insn{pc, 2}, 0, 1) != Status::ok) return false;
        const auto got = unit.snapshot();
        const bool c1 = pc == 0x1200 && increment;
        if (got.sw != (initial | 0x20 | (c1 ? 0x200 : 0)) || got.known != 0x200 ||
            got.physical[6].bytes != expected.bytes || got.cw != cw ||
            got.occupied != img.occupied || got.fip != pc) return false;
    }
    return true;
}

bool boundary(unsigned e, bool odd, bool negative, unsigned pc, unsigned rc) {
    // Pick the last two integers in [2^e,2^(e+1)). Their midpoint to the
    // next integer and its two adjacent encodings discriminate parity,
    // double rounding through PC, and renormalization at the binade edge.
    const Word stride = Word{1} << (63 - e);
    const Word floor_sig = ~(stride - 1) - (odd ? 0 : stride);
    const Word mid = floor_sig + stride / 2;
    const auto cw = static_cast<u16>(0x7fu | (pc << 8) | (rc << 10));
    const Word radius = stride > 2 ? 1 : 0;  // at stride=2 both neighbors are integral
    for (Word i = 0; i <= 2 * radius; ++i) {
        const Word sig = mid - radius + i;
        const bool nearest = sig > mid || (sig == mid && odd);
        const bool up[] = {nearest, negative, !negative, false};
        const bool carry = odd && up[rc];
        const auto expected = raw(e + carry, carry ? one : floor_sig + (up[rc] ? stride : 0), negative);
        if (!twice(raw(e, sig, negative), expected, cw, up[rc])) {
            std::fprintf(stderr, "FRNDINT mismatch: e=%u sig=%llx negative=%d cw=%x\n",
                         e, static_cast<unsigned long long>(sig), int(negative), unsigned(cw));
            return false;
        }
    }
    return true;
}
}  // namespace

int main() {
    for (unsigned e = 1; e <= 62; ++e)
        for (bool odd : {false, true})
            for (bool negative : {false, true})
                for (unsigned pc : {0u, 2u, 3u})
                    for (unsigned rc = 0; rc < 4; ++rc)
                        if (!boundary(e, odd, negative, pc, rc)) return 1;
    return 0;
}
