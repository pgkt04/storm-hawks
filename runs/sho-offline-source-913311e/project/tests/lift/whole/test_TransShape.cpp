// Artificial API transitions, not a guest/IR interpreter.
#include "x87_unit.hpp"
#include <cstdio>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
constexpr Insn first{0x1230, 2}, second{0x1250, 2}, third{0x1260, 2};
constexpr auto ok = Status::ok;
#define CHECK(e) do { if (!(e)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #e); return false; } } while (false)

F80 value(u16 exp_sign, u8 high_sig) {
    F80 v{};
    v.bytes[7] = high_sig;
    v.bytes[8] = static_cast<u8>(exp_sign);
    v.bytes[9] = static_cast<u8>(exp_sign >> 8);
    return v;
}
Unit::Image seed() {
    Unit::Image s{};
    s.cw = 0x005f; // PC=24, nearest-even, precision unmasked
    s.sw = 0x4701; // all four condition bits initially known/set; masked sticky IE
    s.known = 0x4700;
    s.fip = 0x5a5a;
    for (unsigned i = 0; i < 8; ++i)
        s.physical[i] = value(static_cast<u16>(0x4000 + i), 0x80);
    return s;
}
bool same(const Unit::Image& a, const Unit::Image& b) {
    if (a.sw != b.sw || a.cw != b.cw || a.fip != b.fip || a.known != b.known ||
        a.occupied != b.occupied) return false;
    for (unsigned i = 0; i < 8; ++i)
        if (a.physical[i].bytes != b.physical[i].bytes) return false;
    return true;
}
bool site(std::optional<Site> at, Insn insn, u16 op) {
    return at && at->va == insn.va && at->length == insn.length && at->op == op;
}

bool push_refusal_pop() {
    // tan(-0)=-0, followed by an exact +1 push wrapping TOP to 7.
    Unit unit;
    GuestMemory ram;
    auto h = unit.with_memory(ram);
    auto s = seed();
    s.occupied = 0x55;
    s.physical[0] = value(0x8000, 0);
    CHECK(unit.restore(s) == ok && h.fptan(first, 0, 1) == ok);
    auto pushed = unit.snapshot();
    CHECK(pushed.fip == first.va && site(unit.fip_site(), first, 0));
    CHECK(pushed.occupied == 0xd5 && pushed.known == 0x0600 &&
          (pushed.sw & 0x3e3f) == 0x3801);
    CHECK(pushed.physical[7].bytes == value(0x3fff, 0x80).bytes);
    for (unsigned i = 0; i < 7; ++i) CHECK(pushed.physical[i].bytes == s.physical[i].bytes);

    // A masked clone proves that precision, not an unrelated numerical refusal,
    // prevents retirement in the original. Bound cos(1) by the partial sums
    // through n=13 and n=14 of (-1)^n/(2n)!; both scaled by 2^64 lie strictly
    // between 0x8a51407da8345c91+1/2 and 0x8a51407da8345c92.
    auto masked = pushed;
    masked.cw |= 32;
    Unit clone;
    CHECK(clone.restore(masked) == ok && clone.with_memory(ram).fcos(second, 0, 1) == ok);
    const auto cosine = clone.snapshot();
    CHECK(cosine.known == 0x0600 && (cosine.sw & 0x3e3f) == 0x3a21);
    const F80 cos_one{{0x92, 0x5c, 0x34, 0xa8, 0x7d, 0x40, 0x51, 0x8a, 0xfe, 0x3f}};
    CHECK(cosine.physical[7].bytes == cos_one.bytes);
    CHECK(h.fcos(second, 0, 1) == FpStatus::unsupported && same(pushed, unit.snapshot()));
    CHECK(site(unit.fip_site(), first, 0) && site(unit.last_fault_site(), second, 1));

    // atan2(-0,+1)=-0. The failed middle operation must not poison the ledger.
    CHECK(h.fpatan(third, 0, 1) == ok && site(unit.fip_site(), third, 0));
    auto after = unit.snapshot();
    CHECK(after.occupied == s.occupied && after.fip == third.va && after.known == 0x0200 &&
          (after.sw & 0x3a3f) == 1);
    for (unsigned i = 0; i < 8; ++i) CHECK(after.physical[i].bytes == pushed.physical[i].bytes);
    return true;
}

bool incomplete_then_exact() {
    Unit unit;
    GuestMemory ram;
    auto h = unit.with_memory(ram);
    auto s = seed();
    s.occupied = 3;
    s.sw &= static_cast<u16>(~0x0400u); // prove C2 set, not just preserved
    s.physical[0] = value(0x403e, 0x80); // +2^63, inclusive range boundary
    s.physical[1] = value(0, 0);
    CHECK(unit.restore(s) == ok && h.fptan(first, 0, 1) == ok);
    auto held = unit.snapshot();
    CHECK(held.fip == first.va && site(unit.fip_site(), first, 0));
    CHECK(held.known == 0x0400 && (held.sw & 0x3c3f) == 0x0401 && held.occupied == 3);
    for (unsigned i = 0; i < 8; ++i) CHECK(held.physical[i].bytes == s.physical[i].bytes);
    // atan2(+0,+2^63)=+0; then cos(+0)=+1, full result independent of PC.
    CHECK(h.fpatan(second, 0, 1) == ok && h.fcos(third, 0, 1) == ok);
    auto done = unit.snapshot();
    CHECK(done.known == 0x0600 && (done.sw & 0x3e3f) == 0x0801 && done.occupied == 2);
    CHECK(done.physical[1].bytes == value(0x3fff, 0x80).bytes && done.fip == third.va &&
          site(unit.fip_site(), third, 0));
    return true;
}
bool no_spurious_incomplete() {
    // High exponent alone is not a valid incomplete-range witness. Test the
    // infinity, NaN and unnormal classes at an occupied, push-capable TOP.
    Unit unit;
    GuestMemory ram;
    auto h = unit.with_memory(ram);
    auto s = seed();
    s.occupied = 1;
    for (auto x : {value(0x7fff, 0x80), value(0xffff, 0xc0), value(0x403e, 0x40)}) {
        s.physical[0] = x;
        CHECK(unit.restore(s) == ok && h.fptan(first, 0, 1) != ok);
        CHECK(same(unit.snapshot(), s) && !unit.fip_site() && site(unit.last_fault_site(), first, 1));
    }
    return true;
}
bool rounded_direction() {
    // t = -2^-40. 0 < |t|-|sin(t)| < |t|^3/6, and
    // 0 < |tan(t)|-|t| < |t|^3 (integrate tan^2, using |tan(u)| < 3|u|/2).
    // Both differences are below the smaller half-ulp at this binade boundary.
    // Both round to t, but only sin grows in *magnitude*: C1 must change.
    Unit unit;
    GuestMemory ram;
    auto h = unit.with_memory(ram);
    auto s = seed();
    s.cw |= 32;
    s.occupied = 1;
    s.physical[0] = value(0xbfd7, 0x80);
    CHECK(unit.restore(s) == ok && h.fsin(first, 0, 1) == ok);
    auto sine = unit.snapshot();
    CHECK(sine.known == 0x0600 && (sine.sw & 0x3e3f) == 0x0221 && sine.occupied == 1);
    CHECK(sine.physical[0].bytes == s.physical[0].bytes);
    CHECK(h.fptan(second, 0, 1) == ok);
    auto tangent = unit.snapshot();
    CHECK(tangent.known == 0x0600 && (tangent.sw & 0x3e3f) == 0x3821 && tangent.occupied == 0x81);
    CHECK(tangent.physical[0].bytes == s.physical[0].bytes &&
          tangent.physical[7].bytes == value(0x3fff, 0x80).bytes);
    return true;
}
} // namespace

int main() {
    return push_refusal_pop() && incomplete_then_exact() && no_spurious_incomplete() && rounded_direction() ? 0 : 1;
}
