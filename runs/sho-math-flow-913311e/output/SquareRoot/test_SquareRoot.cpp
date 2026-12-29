#include "x87_unit.hpp"

#include <cstdio>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using Word = std::uint64_t;
constexpr Word one = Word{1} << 63;
constexpr Word all = ~Word{0};
constexpr Status ok = Status::ok;
constexpr Insn insn{0x11200u, 2};  // Synthetic sites, no client bytes.
constexpr Insn later{0x11202u, 2};
#define REQUIRE(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); return false; } } while (false)

F80 ext(u16 sign_exp, Word sig) {
    F80 x{};
    for (unsigned i = 0; i != 8; ++i) x.bytes[i] = static_cast<u8>(sig >> (i * 8));
    x.bytes[8] = static_cast<u8>(sign_exp);
    x.bytes[9] = static_cast<u8>(sign_exp >> 8);
    return x;
}

// Independent integer midpoint-square oracle: check_square_math.py. The three
// neighbors of each true PC24 midpoint distinguish tie parity from sticky.
struct Case { unsigned bits; u16 exp; Word sig; u16 result_exp; Word result_sig; bool inexact, up; };
constexpr Case cases[] = {
    {24,0x3fff,0x8000010000007fffull,0x3fff,one,true,false},
    {24,0x3fff,0x8000010000008000ull,0x3fff,one,true,false},
    {24,0x3fff,0x8000010000008001ull,0x3fff,0x8000010000000000ull,true,true},
    {24,0x3fff,0x8000030000047fffull,0x3fff,0x8000010000000000ull,true,false},
    {24,0x3fff,0x8000030000048000ull,0x3fff,0x8000020000000000ull,true,true},
    {24,0x3fff,0x8000030000048001ull,0x3fff,0x8000020000000000ull,true,true},
    {24,0x4000,0xffffff0000003fffull,0x3fff,0xffffff0000000000ull,true,false},
    {24,0x4000,0xffffff0000004000ull,0x4000,one,true,true}, // tie at a binade boundary
    {24,0x4000,0xffffff0000004001ull,0x4000,one,true,true},
    {24,0x4000,one,0x3fff,0xb504f30000000000ull,true,false},
    {24,0x4000,all,0x4000,one,true,true},
    {24,1,one,0x2000,one,false,false},
    {24,0x7ffe,all,0x5fff,one,true,true},
    {53,0x4000,one,0x3fff,0xb504f333f9de6800ull,true,true},
    {53,0x4000,all,0x4000,one,true,true},
    {53,1,one,0x2000,one,false,false},
    {53,0x7ffe,all,0x5fff,one,true,true},
    {64,0x4000,one,0x3fff,0xb504f333f9de6484ull,true,false},
    {64,0x4000,all,0x3fff,all,true,false},
    {64,1,one,0x2000,one,false,false},
    {64,0x7ffe,all,0x5ffe,all,true,false},
    {53,0x3fff,one+6144,0x3fff,one+2048,true,false}, // false tie if rounded first to PC64
    {53,0x3ffe,0x9000000000000000ull,0x3ffe,0xc000000000000000ull,false,false},
    {64,0x3ffe,one,0x3ffe,0xb504f333f9de6484ull,true,false},
    {64,0x3fff,one+1,0x3fff,one,true,false},
    {64,0x4000,0xe414da4f468482ffull,0x3fff,0xf1a34a70471d21c0ull,true,true}, // 65-bit remainder
    {24,0,0,0,0,false,false}, {53,0x8000,0,0x8000,0,false,false},
    {64,0x4001,one,0x4000,one,false,false},
};

Image state(unsigned t, unsigned bits) {
    Image x{};
    x.cw = static_cast<u16>(0x007fu | (bits == 64 ? 0x300u : bits == 53 ? 0x200u : 0u));
    x.sw = static_cast<u16>((t << 11) | 0x4701u);  // preset C1, all four CC known, masked sticky IE
    x.known = FpStatus::conditions;
    x.occupied = static_cast<u8>(0x51u | (1u << t));
    x.fip = 0xfee100u;
    for (unsigned i = 0; i < x.physical.size(); ++i) x.physical[i] = ext(0x3fff, one + i);
    return x;
}
bool same(const Image& a, const Image& b) {
    if (a.cw != b.cw || a.sw != b.sw || a.occupied != b.occupied || a.fip != b.fip || a.known != b.known)
        return false;
    for (unsigned i = 0; i < a.physical.size(); ++i) if (a.physical[i].bytes != b.physical[i].bytes) return false;
    return true;
}
bool at(const std::optional<Site>& s, Site expected) {
    return s && s->va == expected.va && s->length == expected.length && s->op == expected.op;
}

bool numbers_and_status() {
    Unit unit;
    GuestMemory ram;
    auto host = unit.with_memory(ram);
    unsigned n = 0;
    for (const auto& c : cases) {
        const auto src = ext(c.exp, c.sig), want = ext(c.result_exp, c.result_sig);
        auto value = src;  // supported in-place call
        bool pe = !c.inexact, up = !c.up;
        REQUIRE(fp_sqrt_rne(c.bits, value, value, pe, up) == ok);
        REQUIRE(value.bytes == want.bytes && pe == c.inexact && up == c.up);

        const unsigned t = n++ % 8;
        auto expected = state(t, c.bits);
        expected.physical[t] = src;
        if (n % 2) expected.sw |= 0x20u; // never clear already-sticky PE, even for exact results
        if (n % 3) expected.known = 0x0100u; // C0 known, others previously unknown
        REQUIRE(unit.restore(expected) == ok);
        REQUIRE(host.fsqrt(insn, 0, 1) == ok);
        expected.physical[t] = want;
        expected.fip = insn.va;
        expected.known = 0x0200u;
        expected.sw = static_cast<u16>((expected.sw & ~0x0200u) | (up ? 0x0200u : 0u) | (pe ? 0x20u : 0u));
        REQUIRE(same(unit.snapshot(), expected) && at(unit.fip_site(), insn.at(0)));
        u16 ax = 0xbabe;
        REQUIRE(host.fnstsw(later, ax) == FpStatus::unknown_condition);
        REQUIRE(ax == 0xbabe && same(unit.snapshot(), expected));
    }
    return true;
}

bool refusal() {
    Unit unit;
    GuestMemory ram;
    auto host = unit.with_memory(ram);
    REQUIRE(host.fsqrt(insn, 0, 1) == FpStatus::bad_phase);
    REQUIRE(!unit.initialized() && !unit.fip_site() && at(unit.last_fault_site(), insn.at(Site::whole_instruction)));
    const auto refuse = [&](Image before, Status reason, u16 op, Insn at_insn = insn, u16 fip = 0, u16 calc = 1) {
        return unit.restore(before) == ok && host.fsqrt(at_insn, fip, calc) == reason &&
            same(unit.snapshot(), before) && !unit.fip_site() && at(unit.last_fault_site(), at_insn.at(op));
    };
    auto init = state(7, 64);
    const F80 invalid[] = {
        ext(0xbfff, one), ext(0, 1), ext(0x8000, 1), ext(0, one), ext(1, 0), ext(0x3fff, 7),
        ext(0x7fff, one), ext(0xffff, one), ext(0x7fff, one+1), ext(0x7fff, one | (one >> 1)),
        ext(0x7fff, 1), ext(0x7fff, 0),
    };
    for (const auto& v : invalid) {
        const auto sentinel = ext(0x517f, 0xaddba5eull);
        auto dst = sentinel;
        bool pe = false, up = true;
        REQUIRE(fp_sqrt_rne(64, v, dst, pe, up) != ok && dst.bytes == sentinel.bytes && !pe && up);
        init.physical[7] = v;
        REQUIRE(refuse(init, fp_arith_detail::unsupported, 1));
        auto unmasked = init;
        unmasked.cw &= static_cast<u16>(~3u); // no masked invalid substitute, no unmasked exception delivery
        unmasked.sw &= static_cast<u16>(~1u); // no preexisting pending exception
        REQUIRE(refuse(unmasked, fp_arith_detail::unsupported, 1));
    }
    for (unsigned bad : {0u, 23u, 32u, 65u}) {
        auto dst = ext(0, 0);
        bool pe = true, up = false;
        REQUIRE(fp_sqrt_rne(bad, ext(0x3fff, one), dst, pe, up) != ok && dst.bytes == ext(0, 0).bytes && pe && !up);
    }
    init.physical[7] = ext(0x3fff, one);
    REQUIRE(refuse(init, FpStack::unsupported_shape, Site::whole_instruction, {insn.va, 3}));
    REQUIRE(refuse(init, FpStack::unsupported_shape, Site::whole_instruction, insn, 1, 0));
    REQUIRE(refuse(init, FpStack::unsupported_shape, Site::whole_instruction, insn, Site::whole_instruction));
    for (u16 rc : {0x0400u, 0x0800u, 0x0c00u}) {
        auto other = init;
        other.cw |= rc;
        REQUIRE(refuse(other, FpStatus::unsupported, 1));
    }
    auto empty = init;
    empty.occupied &= 0x7fu;
    REQUIRE(refuse(empty, FpStack::stack_underflow, Site::whole_instruction));
    auto pending = empty;
    pending.cw &= static_cast<u16>(~1u); // existing sticky IE now unmasked, waiting check wins
    pending.sw |= 0x8080u;
    REQUIRE(refuse(pending, FpStatus::pending_exception, Site::whole_instruction));

    // Unmasked precision permits exact sqrt(4), refuses inexact sqrt(2).
    // Neither a prior successful FIP site nor its C1 may be replaced on refusal.
    init.cw &= static_cast<u16>(~0x20u);
    init.physical[7] = ext(0x4001, one);
    REQUIRE(unit.restore(init) == ok && host.fsqrt(insn, 0, 1) == ok);
    const auto before = unit.snapshot();
    REQUIRE(before.physical[7].bytes == ext(0x4000, one).bytes && before.known == 0x0200u);
    REQUIRE(host.fsqrt(later, 0, 1) == FpStatus::unsupported);
    REQUIRE(same(unit.snapshot(), before) && at(unit.fip_site(), insn.at(0)) && at(unit.last_fault_site(), later.at(1)));
    return true;
}
}  // namespace

int main() { return numbers_and_status() && refusal() ? 0 : 1; }
