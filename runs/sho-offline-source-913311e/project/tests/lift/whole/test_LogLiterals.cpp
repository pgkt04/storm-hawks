#include "x87_unit.hpp"

#include <cstdio>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Host = Unit::Host;
using Image = Unit::Image;
constexpr Status ok = Status::ok;
constexpr Insn first{0x12200, 2}, second{0x12202, 2};
#define REQUIRE(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); return false; } } while (false)

// Full extended encodings, little endian. In particular FLDLG2 rounds UP
// for RN, whereas rounding to 66 significant bits and then to 64 gives a tie.
struct Case {
    Status (Host::*load)(Insn, u16, u16) noexcept;
    F80 rn, down;
};
constexpr Case cases[] = {
    {&Host::fldln2, {{0xac,0x79,0xcf,0xd1,0xf7,0x17,0x72,0xb1,0xfe,0x3f}},
                    {{0xab,0x79,0xcf,0xd1,0xf7,0x17,0x72,0xb1,0xfe,0x3f}}},
    {&Host::fldl2e, {{0xbc,0xf0,0x17,0x5c,0x29,0x3b,0xaa,0xb8,0xff,0x3f}},
                    {{0xbb,0xf0,0x17,0x5c,0x29,0x3b,0xaa,0xb8,0xff,0x3f}}},
    {&Host::fldlg2, {{0x99,0xf7,0xcf,0xfb,0x84,0x9a,0x20,0x9a,0xfd,0x3f}},
                    {{0x98,0xf7,0xcf,0xfb,0x84,0x9a,0x20,0x9a,0xfd,0x3f}}},
};

bool same(const Image& a, const Image& b) {
    if (a.cw != b.cw || a.sw != b.sw || a.known != b.known || a.occupied != b.occupied || a.fip != b.fip)
        return false;
    for (unsigned i = 0; i < 8; ++i) if (a.physical[i].bytes != b.physical[i].bytes) return false;
    return true;
}
bool at(const std::optional<Site>& site, Site want) {
    return site && site->va == want.va && site->length == want.length && site->op == want.op;
}

bool loads(const Case& c) {
    Unit unit;
    GuestMemory ram;
    auto host = unit.with_memory(ram);
    for (unsigned pc : {0u, 0x200u, 0x300u}) for (unsigned rc = 0; rc < 4; ++rc)
    for (unsigned t = 0; t < 8; ++t) for (bool masked : {false, true}) {
        const unsigned slot = t == 0 ? 7 : t - 1;
        Image want{};
        want.cw = static_cast<u16>(pc | (rc << 10) | (masked ? 0x7fu : 0x40u));
        // No exception may be raised with precision unmasked; all masked
        // sticky bits including PE and a preexisting SF must survive.
        const unsigned sticky = masked ? 0x7fu : 0u;
        want.sw = static_cast<u16>((t << 11) | 0x4700u | sticky);
        want.known = masked ? FpStatus::conditions : 0;
        want.fip = 0xdecaf;
        want.occupied = static_cast<u8>(0xa5u & ~(1u << slot));
        for (unsigned i = 0; i < 8; ++i) want.physical[i].bytes.fill(static_cast<u8>(i + 1));
        REQUIRE(unit.restore(want) == ok);
        REQUIRE((host.*c.load)(first, 0, 1) == ok);
        want.physical[slot] = rc == 0 || rc == 2 ? c.rn : c.down;
        want.occupied |= static_cast<u8>(1u << slot);
        want.sw = static_cast<u16>((slot << 11) | 0x4500u | sticky);
        want.known = 0x0200;
        want.fip = first.va;
        REQUIRE(same(unit.snapshot(), want) && at(unit.fip_site(), first.at(0)));
        REQUIRE(!unit.last_fault_site() && !ram.last_fault());
        u16 ax = 0xbabe;
        REQUIRE(host.fnstsw(second, ax) == FpStatus::unknown_condition);
        REQUIRE(ax == 0xbabe && same(unit.snapshot(), want));
    }
    return true;
}

bool refusals(const Case& c) {
    Unit unit;
    GuestMemory ram;
    auto host = unit.with_memory(ram);
    constexpr u16 whole_op = Site::whole_instruction;
    REQUIRE((host.*c.load)(first, 0, 1) == FpStatus::bad_phase);
    REQUIRE(!unit.initialized() && !unit.fip_site() && at(unit.last_fault_site(), first.at(whole_op)));
    Image x{};
    x.cw = 0x037f;
    x.sw = 0x4700;
    x.known = FpStatus::conditions;
    x.fip = 0x13370;
    x.occupied = 0x40; // TOP 0, empty ST(0); only the second push would collide.
    x.physical[6].bytes.fill(0x6d);
    const auto refuse = [&](Insn insn, u16 fip, u16 cvt, Status reason) {
        return unit.restore(x) == ok && (host.*c.load)(insn, fip, cvt) == reason &&
            same(unit.snapshot(), x) && !unit.fip_site() && at(unit.last_fault_site(), insn.at(whole_op));
    };
    REQUIRE(refuse({first.va, 3}, 0, 1, FpStack::unsupported_shape));
    REQUIRE(refuse(first, 1, 0, FpStack::unsupported_shape));
    REQUIRE(refuse(first, whole_op, 1, FpStack::unsupported_shape));
    REQUIRE(refuse(first, 0, 2, FpStack::unsupported_shape));
    REQUIRE(refuse(first, 0, whole_op, FpStack::unsupported_shape));
    REQUIRE(unit.restore(x) == ok && (host.*c.load)(first, 0, 1) == ok);
    const auto before = unit.snapshot();
    REQUIRE((host.*c.load)(second, 0, 1) == FpStack::stack_overflow);
    REQUIRE(same(unit.snapshot(), before) && at(unit.fip_site(), first.at(0)));
    REQUIRE(at(unit.last_fault_site(), second.at(whole_op)));
    x.occupied = 0xff;
    x.cw = 0x037e; // Unmasked invalid also refuses; no fabricated result or #IS handling.
    REQUIRE(refuse(first, 0, 1, FpStack::stack_overflow));
    x.sw = 0x8081; // Pending unmasked exception wins even over a full destination.
    REQUIRE(refuse(first, 0, 1, FpStatus::pending_exception));
    x.occupied = 0;
    REQUIRE(refuse(first, 0, 1, FpStatus::pending_exception));
    REQUIRE(!ram.last_fault());
    return true;
}
} // namespace

int main() {
    for (const auto& c : cases) if (!loads(c) || !refusals(c)) return 1;
    return 0;
}
