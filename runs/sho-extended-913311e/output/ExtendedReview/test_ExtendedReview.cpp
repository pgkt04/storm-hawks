// Invented snapshots, bit patterns and metadata. No guest listing or recovered kernel.
#include "x87_unit.hpp"

#include <array>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <optional>
#include <span>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using U64 = std::uint64_t;
constexpr auto ok = Status::ok;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); return false; } } while (false)

F80 word(u16 se, U64 sig) {
    F80 result{};
    result.bytes[8] = static_cast<u8>(se);
    result.bytes[9] = static_cast<u8>(se >> 8);
    for (unsigned i=0; i<8; ++i) result.bytes[i] = static_cast<u8>(sig >> (i*8));
    return result;
}
bool same(const Image& a, const Image& b) {
    if (a.cw != b.cw || a.sw != b.sw || a.fip != b.fip || a.occupied != b.occupied) return false;
    for (unsigned i=0; i<8; ++i) if (a.physical[i].bytes != b.physical[i].bytes) return false;
    return true;
}
bool site(const std::optional<Site>& actual, Site expected) {
    return actual && actual->va == expected.va && actual->op == expected.op && actual->length == expected.length;
}
Image seed(unsigned top, u16 cw) {
    Image a{}; a.cw = cw; a.sw = static_cast<u16>((top << 11) | 0x4700u);
    a.fip = 0x17112233u; a.occupied = static_cast<u8>(1u << top);
    // Deliberate noncanonical payloads in empty physical lanes. They are not operands.
    for (unsigned i=0; i<8; ++i) a.physical[i] = word(static_cast<u16>(0x1230u+i),0x1133557799ull+i);
    return a;
}

bool pop_then_fault() {
    constexpr Insn arith{0x17221000u,2}, later{0x17222000u,4};
    constexpr std::array<u16,3> controls{0x007f,0x027f,0x037f};
    for (unsigned t=0; t<8; ++t) for (const unsigned distance : {1u,5u,7u}) for (bool reverse : {false,true}) {
        Unit unit; GuestMemory ram; auto h = unit.with_memory(ram);
        const unsigned dest = (t+distance)&7u, after = (t+1u)&7u;
        auto initial = seed(t,controls[t%3]);
        initial.sw |= 0x24u;  // pre-existing masked sticky bits
        initial.occupied |= static_cast<u8>(1u << dest);
        initial.physical[t] = word(0x4001,0xe000000000000000ull);     // +7
        initial.physical[dest] = word(0xc000,0xa000000000000000ull);  // -5/2
        CHECK(unit.restore(initial) == ok);
        CHECK(h.binary(arith,0,1,FpOp::subtract,distance,0,reverse,true) == ok);
        auto want=initial; want.physical[dest] = word(reverse?0x4002:0xc002,0x9800000000000000ull);  // +/-19/2
        want.occupied = static_cast<u8>(1u << dest); want.fip=arith.va;
        want.sw=static_cast<u16>((initial.sw & ~0x3a00u) | (after << 11));
        CHECK(same(unit.snapshot(),want)); CHECK(site(unit.fip_site(),arith.at(0)));
        // Not even the old FIP provenance or stale bytes can change on a failed
        // successor. Depending on the gap left by this pop the read is not reached.
        const auto st = h.binary_mem(later,0,3,2,1,0x1177fffdu,4,FpOp::subtract,true);
        CHECK(st == (dest==after ? GuestMemory::unmapped : FpStack::stack_underflow));
        CHECK(site(unit.last_fault_site(),later.at(dest==after ? 1 : Site::whole_instruction)));
        CHECK(same(unit.snapshot(),want)); CHECK(site(unit.fip_site(),arith.at(0)));
        CHECK(ram.last_fault().has_value() == (dest==after));
    }
    return true;
}

bool alias_and_precision() {
    constexpr Insn add{0x18330000u,2}, sub{0x18330034u,2};
    constexpr unsigned t=6;
    for (bool masked : {false,true}) {
        Unit unit; GuestMemory ram; auto h=unit.with_memory(ram);
        auto initial=seed(t,masked ? 0x007f : 0x005f);  // PC24; PE mask only difference
        initial.sw &= static_cast<u16>(~0x0200u);
        // (1+3*2^-25) doubled requires a magnitude increment at PC24.
        initial.physical[t]=word(0x3fff,(U64{1}<<63) | (U64{3}<<38));
        CHECK(unit.restore(initial)==ok);
        const auto st=h.binary(add,0,1,FpOp::add,0,0,false,false);
        if (!masked) {
            CHECK(st==FpStatus::unsupported); CHECK(same(unit.snapshot(),initial));
            CHECK(!unit.fip_site()); CHECK(site(unit.last_fault_site(),add.at(1)));
        } else {
            auto want=initial; want.physical[t]=word(0x4000,(U64{1}<<63) | (U64{1}<<40));
            want.sw|=0x0220u; want.fip=add.va;
            CHECK(st==ok && same(unit.snapshot(),want)); CHECK(site(unit.fip_site(),add.at(0)));
            CHECK(h.binary(sub,0,1,FpOp::subtract,0,0,false,false)==ok);
            want.physical[t]=word(0,0); want.sw &= static_cast<u16>(~0x0200u); want.fip=sub.va;
            CHECK(same(unit.snapshot(),want)); CHECK(site(unit.fip_site(),sub.at(0)));
            // Nonpop ST0 aliases are witnessed; a popped self-destination is not.
            CHECK(h.binary(add,0,1,FpOp::add,0,0,false,true)==FpStack::unsupported_shape);
            CHECK(same(unit.snapshot(),want)); CHECK(site(unit.fip_site(),sub.at(0)));
            CHECK(site(unit.last_fault_site(),add.at(Site::whole_instruction)));
        }
    }
    return true;
}

bool split_memory() {
    constexpr Insn m{0x1912b000u,3}; constexpr u32 page=0x11965000u, ea=page+4094;
    for (unsigned width : {4u,8u}) {
        Unit unit; GuestMemory ram; auto h=unit.with_memory(ram);
        auto initial=seed(1,0x027f); initial.physical[1]=word(0xc000,0xa000000000000000ull); // -5/2
        CHECK(unit.restore(initial)==ok);
        // Little endian +13/2 in either source format; first two bytes both zero.
        CHECK(ram.map_page(m.at(0),page,GuestMemory::Rights::read)==ok);
        const bool multiply=width==8;
        const u16 mem=multiply?0:1, cvt=multiply?1:2, calc=multiply?2:3, fip=multiply?3:0;
        const auto op=multiply?FpOp::multiply:FpOp::subtract;
        CHECK(h.binary_mem(m,fip,calc,cvt,mem,ea,width,op,!multiply)==GuestMemory::unmapped);
        const auto fault=ram.last_fault();
        CHECK(fault && fault->failed_at==page+4096 && fault->size==width && fault->address==ea);
        CHECK(fault->access==GuestMemory::Access::load && fault->site.op==mem);
        CHECK(site(unit.last_fault_site(),m.at(mem)) && !unit.fip_site() && same(unit.snapshot(),initial));
        const std::array<u8,6> binary64_tail{0,0,0,0,0x1a,0x40};
        const std::array<u8,2> binary32_tail{0xd0,0x40};
        const auto tail=multiply ? std::span<const u8>(binary64_tail) : std::span<const u8>(binary32_tail);
        CHECK(ram.map_page(m.at(0),page+4096,GuestMemory::Rights::read,tail)==ok);
        CHECK(h.binary_mem(m,fip,calc,cvt,mem,ea,width,op,!multiply)==ok);
        auto want=initial; want.fip=m.va; want.sw &= static_cast<u16>(~0x0200u);
        want.physical[1]=multiply ? word(0xc003,0x8200000000000000ull)  // -65/4
                                  : word(0x4002,0x9000000000000000ull); // (13/2) - (-5/2) = 9
        CHECK(same(unit.snapshot(),want)); CHECK(site(unit.fip_site(),m.at(fip)));
    }
    return true;
}
}  // namespace

int main() { return pop_then_fault() && alias_and_precision() && split_memory() ? 0 : 1; }
