#include "x87_unit.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using U64 = std::uint64_t;
constexpr auto ok = Status::ok;
constexpr u16 whole = Site::whole_instruction;
constexpr Insn reg{0x2000, 2}, mem{0x2020, 6}, other{0x2040, 2};
constexpr Site setup{0, 0, whole};
constexpr U64 j = U64{1} << 63;
constexpr u16 codes = 0x4700;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"line %d: %s\n",__LINE__,#x); std::abort(); } } while (false)

constexpr F80 ext(u16 se, U64 sig) {
    F80 out{};
    for (unsigned i = 0; i < 8; ++i) out.bytes[i] = u8(sig >> (8*i));
    out.bytes[8] = u8(se); out.bytes[9] = u8(se >> 8);
    return out;
}
constexpr F80 plus_zero{}, minus_zero = ext(0x8000, 0), one = ext(0x3fff, j);
constexpr F80 pinf = ext(0x7fff, j), ninf = ext(0xffff, j);
constexpr F80 qnan = ext(0xffff, j | (j >> 1) | 3), snan = ext(0x7fff, j | 3);
constexpr u8 bit(unsigned i) { return u8(1u << i); }

Image seed(unsigned t) {
    Image a{};
    a.cw = 0x037f; a.sw = u16(codes | 0x61 | (t << 11)); // masked SF, IE and PE stay sticky
    a.fip = 0x1080; a.occupied = bit(t); a.known = 0;
    for (unsigned i = 0; i < 8; ++i) a.physical[i] = ext(0x3fff, i + 1); // poison even in holes
    a.physical[t] = one;
    return a;
}
void same(const Image& a, const Image& b) {
    CHECK(a.cw == b.cw && a.sw == b.sw && a.known == b.known && a.occupied == b.occupied && a.fip == b.fip);
    for (unsigned i = 0; i < 8; ++i) CHECK(a.physical[i].bytes == b.physical[i].bytes);
}
bool at(std::optional<Site> a, Site b) {
    return a && a->va == b.va && a->length == b.length && a->op == b.op;
}

// Independent ranks, with neighboring 80-bit values indistinguishable at PC=24 or 53.
struct Ranked { F80 v; int rank; };
constexpr Ranked ordered[]{
    {ninf,-5},{ext(0xfffe,~U64{0}),-4},{ext(0xbfff,j+1),-3},{ext(0xbfff,j),-2},
    {ext(0x8001,j),-1},{minus_zero,0},{plus_zero,0},{ext(1,j),1},{one,2},
    {ext(0x3fff,j+1),3},{ext(0x7ffe,~U64{0}),4},{pinf,5}
};
void order_and_pop() {
    Unit u; GuestMemory ram; auto h = u.with_memory(ram);
    unsigned n = 0;
    for (auto a : ordered) for (auto b : ordered) for (unsigned p : {0u, 2u, 3u})
        for (unsigned rc = 0; rc < 4; ++rc) for (bool quiet : {false,true})
        for (unsigned pops : {0u,1u,2u}) for (bool cpu : {false,true}) {
            if (pops == 2 && cpu) continue;
            const unsigned t = n++ & 7u, src = pops == 2 ? 1u : 1u + n % 7u, r = (t + src) & 7u;
            auto before = seed(t);
            before.cw = u16(0x007fu | (p << 8) | (rc << 10));
            before.occupied |= u8(0x5au | bit(r));
            before.physical[t] = a.v; before.physical[r] = b.v;
            const u16 fip = quiet && !cpu && !pops ? whole : 3;
            u8 flags = 0xff;
            CHECK(u.restore(before) == ok);
            CHECK(h.compare(reg,fip,4,src,pops,quiet,cpu ? &flags : nullptr) == ok);
            const u8 bits = a.rank < b.rank ? 1 : a.rank == b.rank ? 0x40 : 0;
            auto expected = before;
            expected.sw = u16((before.sw & ~(0x3800u | (cpu ? 0x0200u : codes))) |
                              (((t + pops) & 7u) << 11) | (cpu ? 0u : unsigned(bits) << 8));
            expected.known = cpu ? 0x0200 : codes; expected.fip = reg.va;
            for (unsigned k = 0; k < pops; ++k) expected.occupied &= u8(~bit((t + k) & 7));
            CHECK(flags == (cpu ? bits : 0xff));
            same(u.snapshot(), expected);
            CHECK(at(u.fip_site(), reg.at(fip)) && !u.last_fault_site());
        }
    // ST(i)=ST(0) is a legitimate alias, even when that same lane is then popped.
    for (unsigned t = 0; t < 8; ++t) {
        auto a = seed(t); CHECK(u.restore(a) == ok && h.compare(reg,0,2,0,1,false,nullptr) == ok);
        a.sw = u16((a.sw & ~0x7f00u) | 0x4000u | (((t + 1u) % 8) << 11));
        a.occupied = 0; a.fip = reg.va; a.known = codes; same(u.snapshot(), a);
    }
}

void knownness_and_unordered() {
    Unit u; GuestMemory ram; auto h = u.with_memory(ram);
    for (unsigned mask = 0; mask < 16; ++mask) for (bool cpu : {false,true}) for (bool swap : {false,true}) {
        auto a = seed(7); a.sw = 0x7a00; a.cw = 0x40; // IM unmasked; FUCOM QNaN is not invalid
        a.known = u16(((mask & 7u) << 8) | ((mask & 8u) << 11)); a.occupied |= 1;
        a.physical[swap ? 0 : 7] = qnan; a.physical[swap ? 7 : 0] = pinf;
        u8 flags = 0xfe;
        CHECK(u.restore(a) == ok && h.compare(reg,1,3,1,1,true,cpu ? &flags : nullptr) == ok);
        CHECK(flags == (cpu ? 0x45 : 0xfe));
        a.fip = reg.va; a.occupied = 1; a.known = cpu ? u16(a.known | 0x0200u) : codes;
        a.sw = cpu ? 0x4000 : 0x4500; // old C3 alone set after C1 clears, TOP wraps 7 -> 0
        same(u.snapshot(), a);
        u16 word = 0xbeef;
        if (a.known == codes) { CHECK(h.fnstsw(other,word) == ok && word == a.sw); }
        else { CHECK(h.fnstsw(other,word) == FpStatus::unknown_condition && word == 0xbeef); }
    }
}

void refusal() {
    Unit u; GuestMemory ram; auto h = u.with_memory(ram); u8 f = 0xda;
    CHECK(h.compare(reg,0,1,1,1,false,&f) == FpStatus::bad_phase && f == 0xda && !u.initialized());
    const auto exercise = [&](F80 bad, F80 rhs, bool quiet, bool cpu, bool swap, bool masked) {
        auto a = seed(7); a.cw = masked ? 0x037f : 0x40; a.sw = 0x3f00; a.known = 0x4100;
        a.occupied |= 1; a.physical[swap ? 0 : 7] = bad; a.physical[swap ? 7 : 0] = rhs;
        CHECK(u.restore(a) == ok);
        CHECK(h.compare(reg,1,5,1,cpu ? 1 : 2,quiet,cpu ? &f : nullptr) == FpStatus::unsupported);
        same(u.snapshot(), a); CHECK(f == 0xda && !u.fip_site() && at(u.last_fault_site(), reg.at(5)));
    };
    for (bool cpu : {false,true}) for (bool quiet : {false,true}) for (bool swap : {false,true})
        for (bool masked : {false,true}) {
            // Signaling NaN, denormal, pseudo-denormal, unnormal, pseudo-infinity/pseudo-NaN.
            for (auto bad : {snan,ext(0,1),ext(0,j),ext(1,7),ext(0x7fff,0),ext(0x7fff,j>>1)}) {
                exercise(bad,one,quiet,cpu,swap,masked);
                exercise(bad,qnan,quiet,cpu,swap,masked); // unordered may not hide another exception
            }
            if (!quiet) exercise(qnan,one,false,cpu,swap,masked);
        }
    auto a = seed(7); a.physical[0] = one; a.occupied |= 1; a.known = 0x0500;
    for (unsigned slot : {0u,7u}) {
        auto hole = a; hole.occupied &= u8(~bit(slot));
        CHECK(u.restore(hole) == ok && h.compare(reg,0,2,1,2,false,nullptr) == FpStack::stack_underflow);
        CHECK(!u.fip_site() && at(u.last_fault_site(),reg.at(whole))); same(u.snapshot(),hole);
    }
    CHECK(u.restore(a) == ok);
    const auto shape = [&](Status s) {
        CHECK(s == FpStack::unsupported_shape && at(u.last_fault_site(), reg.at(whole)) && f == 0xda && !u.fip_site());
        same(u.snapshot(),a);
    };
    shape(h.compare(reg,0,2,8,0,false,nullptr)); shape(h.compare(reg,0,2,1,3,true,nullptr));
    shape(h.compare(reg,0,2,1,2,false,&f)); shape(h.compare(reg,0,2,0,2,true,nullptr));
    shape(h.compare(reg,whole,2,1,0,false,nullptr)); shape(h.compare(reg,whole,2,1,0,true,&f));
    shape(h.compare(reg,whole,2,1,1,true,nullptr)); shape(h.compare(reg,0,whole,1,0,false,nullptr));
    for (unsigned width : {0u,2u,10u}) shape(h.compare_mem(reg,0,2,1,1,0x9010,width,true));
    shape(h.compare_mem(reg,whole,2,1,1,0x9010,4,false)); shape(h.compare_mem(reg,0,whole,1,1,0x9010,8,false));
    shape(h.compare_mem(reg,0,2,whole,1,0x9010,4,true)); shape(h.compare_mem(reg,0,2,1,whole,0x9010,8,true));
    CHECK(!ram.last_fault());
    auto empty = a; empty.occupied = 1; // ST0 empty; the memory operand must not be fetched
    CHECK(u.restore(empty) == ok && h.compare_mem(mem,0,3,2,1,0xab00,8,true) == FpStack::stack_underflow);
    CHECK(!ram.last_fault() && !u.fip_site() && at(u.last_fault_site(),mem.at(whole))); same(u.snapshot(),empty);
    a.cw &= ~1u; a.sw |= 0x8080; // pending unmasked IE, valid snapshot
    CHECK(u.restore(a) == ok && h.compare(reg,0,2,1,1,true,&f) == FpStatus::pending_exception && f == 0xda);
    CHECK(h.compare_mem(mem,0,3,2,1,0xab00,8,true) == FpStatus::pending_exception && !ram.last_fault());
    CHECK(!u.fip_site() && at(u.last_fault_site(), mem.at(whole))); same(u.snapshot(),a);
}

template<class Word>
void memory() {
    constexpr bool wide = sizeof(Word) == 8;
    constexpr Word sign = Word{1} << (8*sizeof(Word)-1);
    constexpr Word inf = static_cast<Word>(wide ? 0x7ff0000000000000ull : 0x7f800000u);
    constexpr Word ieee_one = static_cast<Word>(wide ? 0x3ff0000000000000ull : 0x3f800000u);
    constexpr u32 cross = 0x3ffe; constexpr unsigned width = sizeof(Word);
    Unit u; GuestMemory ram; auto h = u.with_memory(ram);
    CHECK(ram.map_page(setup,0x3000,GuestMemory::Rights::read_write) == ok);
    CHECK(ram.map_page(setup,0x4000,GuestMemory::Rights::read_write) == ok);
    CHECK(ram.map_page(setup,0x5000,GuestMemory::Rights::write) == ok);
    const struct { F80 lhs; Word rhs; u16 cc; } pairs[]{
        {plus_zero,sign,0x4000},{minus_zero,0,0x4000},{pinf,inf,0x4000},{ninf,inf,0x0100},
        {one,Word(sign|inf),0},{one,inf,0x0100},{ext(0x3fff,j+1),ieee_one,0},
        {ext(0x3fff,j+1),Word(ieee_one+1),0x0100}
    };
    for (const auto& c : pairs) for (bool pop : {false,true}) {
        auto a = seed(7); a.cw = 0x0c7f; a.physical[7] = c.lhs;
        CHECK(ram.store(setup,cross,~U64{0}) == ok && ram.store(setup,cross,c.rhs) == ok);
        CHECK(u.restore(a) == ok && h.compare_mem(mem,3,6,5,4,cross,width,pop) == ok);
        a.sw = u16((a.sw & ~0x7f00u) | (pop ? 0u : 7u<<11) | c.cc);
        a.known = codes; a.fip = mem.va; if (pop) a.occupied = 0;
        same(u.snapshot(),a); CHECK(at(u.fip_site(),mem.at(3)) && !u.last_fault_site());
        U64 bits{}; CHECK(ram.load(setup,cross,bits) == ok);
        CHECK(bits == (wide ? U64(c.rhs) : (0xffffffff00000000ull | c.rhs)));
    }
    const auto a = seed(7); u8 flags{};
    CHECK(u.restore(a) == ok && h.compare(reg,0,3,0,0,true,&flags) == ok && flags == 0x40);
    const auto saved = u.snapshot();
    const auto stop = [&](u32 ea, Status expected, u16 ordinal) {
        CHECK(h.compare_mem(mem,1,6,5,4,ea,width,true) == expected);
        same(u.snapshot(),saved); CHECK(at(u.fip_site(),reg.at(0)) && at(u.last_fault_site(),mem.at(ordinal)));
    };
    CHECK(ram.store(setup,cross,Word{1}) == ok); stop(cross,FpStatus::unsupported,5); // denormal
    CHECK(ram.store(setup,cross,Word(inf+1)) == ok); stop(cross,fp_codec_detail::nonfinite,5);
    CHECK(!ram.last_fault());
    stop(0x4ffe,GuestMemory::denied,4);
    CHECK(ram.last_fault() && ram.last_fault()->failed_at == 0x5000 && ram.last_fault()->site.op == 4);
    stop(0x9000,GuestMemory::unmapped,4);
    CHECK(ram.map_page(setup,0xfffff000u,GuestMemory::Rights::read) == ok);
    stop(0xfffffffeu,GuestMemory::wrap,4);
    CHECK(ram.store(setup,cross,ieee_one) == ok);
    CHECK(h.compare_mem(mem,1,6,5,4,cross,width,true) == ok); // no leaked active phase from any refusal
    auto ready = saved; ready.sw = u16((ready.sw & ~0x7f00u) | 0x4000u);
    ready.fip = mem.va; ready.known = codes; ready.occupied = 0;
    same(u.snapshot(),ready); CHECK(at(u.fip_site(),mem.at(1)));
}
} // namespace

int main() {
    order_and_pop(); knownness_and_unordered(); refusal(); memory<u32>(); memory<U64>();
}
