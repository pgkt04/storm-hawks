#include "x87_unit.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using U64 = std::uint64_t;
using Rights = GuestMemory::Rights;
constexpr U64 one = U64{1} << 63;
constexpr Site setup{0, 0, Site::whole_instruction};
constexpr Insn normal{0x1000, 4};
constexpr u32 ea = 0x2003;
constexpr auto ok = Status::ok;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

F80 ext(u16 sign_exp, U64 sig) {
    F80 x{};
    for (unsigned i = 0; i < 8; ++i) x.bytes[i] = static_cast<u8>(sig >> (8 * i));
    x.bytes[8] = static_cast<u8>(sign_exp);
    x.bytes[9] = static_cast<u8>(sign_exp >> 8);
    return x;
}

Image image(F80 value, u16 cw, u8 top) {
    Image img{cw, static_cast<u16>(0x4701u | (top << 11)), 0x95, 0x9988, {}, FpStatus::conditions};
    img.physical[2] = ext(0x4012, one);
    img.physical[top] = value;
    return img;
}

void check_image(const Unit& unit, const Image& expected) {
    const auto actual = unit.snapshot();
    CHECK(actual.cw == expected.cw && actual.sw == expected.sw && actual.known == expected.known);
    CHECK(actual.occupied == expected.occupied && actual.fip == expected.fip);
    for (unsigned i = 0; i < 8; ++i) CHECK(actual.physical[i].bytes == expected.physical[i].bytes);
}

bool at(std::optional<Site> actual, Site wanted) {
    return actual && actual->op == wanted.op && actual->va == wanted.va && actual->length == wanted.length;
}

template<class UInt>
Status call(Unit::Host host, Insn insn, u16 fip, u32 address) {
    if constexpr (sizeof(UInt) == 4) return host.fistp_m32(insn, fip, fip + 1, fip + 10, address);
    else return host.fistp_m64(insn, fip, fip + 1, fip + 10, address);
}

template<class UInt>
void success(F80 value, u16 cw, UInt expected, bool inexact, bool up, u8 length = 4, bool sticky = false) {
    Unit unit;
    GuestMemory ram;
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    CHECK(ram.store(setup, ea - 1, u8{0xc1}) == ok);
    CHECK(ram.store(setup, ea, static_cast<UInt>(~expected)) == ok);
    CHECK(ram.store(setup, ea + sizeof(UInt), u8{0xd2}) == ok);
    constexpr u8 top = sizeof(UInt) == 4 ? 0 : 7;
    auto img = image(value, cw, top);
    if (up) img.sw &= ~0x0200u;
    if (sticky) img.sw |= 32u;
    CHECK(unit.restore(img) == ok);
    const Insn insn{normal.va, length};
    const u16 fip = length == 3 ? 0 : 1;
    CHECK(call<UInt>(unit.with_memory(ram), insn, fip, ea) == ok);
    UInt actual{};
    u8 edge{};
    CHECK(ram.load(setup, ea, actual) == ok && actual == expected);
    CHECK(ram.load(setup, ea - 1, edge) == ok && edge == 0xc1);
    CHECK(ram.load(setup, ea + sizeof(UInt), edge) == ok && edge == 0xd2);
    img.sw = static_cast<u16>(0x4501u | (((top + 1u) & 7u) << 11) |
                              ((inexact || sticky) ? 32u : 0u) | (up ? 0x200u : 0u));
    img.known = 0x0200;
    img.occupied &= static_cast<u8>(~(1u << top));
    img.fip = insn.va;
    check_image(unit, img);
    CHECK(at(unit.fip_site(), insn.at(fip)) && !unit.last_fault_site());
    u16 word = 0xbeef;
    CHECK(unit.with_memory(ram).fnstsw({0x1100, 2}, word) == FpStatus::unknown_condition && word == 0xbeef);
}

template<class UInt>
void refused(const Image& img, u16 op, Status status = FpStatus::unsupported) {
    Unit unit;
    GuestMemory ram;
    constexpr U64 sentinel = 0x123456789abcdef0ull;
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    CHECK(ram.store(setup, ea, sentinel) == ok);
    CHECK(unit.restore(img) == ok);
    CHECK(call<UInt>(unit.with_memory(ram), normal, 1, ea) == status);
    U64 after{};
    CHECK(ram.load(setup, ea, after) == ok && after == sentinel);
    CHECK(at(unit.last_fault_site(), normal.at(op)) && !unit.fip_site() && !ram.last_fault());
    check_image(unit, img);
}

void rounding() {
    // The two tie parities and both directed signs. Negative increments
    // increase magnitude, not the signed value. PC=24,53,64 all occur.
    const F80 pos = ext(0x4000, 0xa000000000000000ull); // +2.5
    const F80 neg = ext(0xc000, 0xa000000000000000ull);
    success<u32>(pos, 0x037f, 2, true, false);
    success<u32>(neg, 0x037f, 0xfffffffe, true, false);
    success<u32>(pos, 0x077f, 2, true, false);
    success<u32>(neg, 0x077f, 0xfffffffd, true, true);
    success<u32>(pos, 0x0b7f, 3, true, true);
    success<u32>(neg, 0x0b7f, 0xfffffffe, true, false);
    success<u32>(pos, 0x0f7f, 2, true, false);
    success<u32>(neg, 0x0f7f, 0xfffffffe, true, false);
    success<U64>(ext(0x4000, 0xe000000000000000ull), 0x027f, 4, true, true, 3);
    success<U64>(ext(0xc000, 0xe000000000000000ull), 0x007f, ~U64{3}, true, true, 7);
    success<U64>(ext(0x3ffd, ~U64{}), 0x037f, 0, true, false);
    success<U64>(ext(0xbffe, one), 0x037f, 0, true, false);
    success<U64>(ext(0x3ffe, one + 1), 0x007f, 1, true, true);
    success<U64>(ext(0x0001, one), 0x0b7f, 1, true, true);
    success<U64>(ext(0x8001, one), 0x077f, ~U64{}, true, true);
    success<U64>(ext(0x8001, one), 0x037f, 0, true, false);
    success<u32>(ext(0x8000, 0), 0x037f, 0, false, false, 4, true);
    success<u32>(ext(0, 0), 0x035f, 0, false, false);
    refused<u32>(image(pos, 0x035f, 0), 2);  // unmasked precision
}

void limits() {
    // A single low significand bit on either side of the m32 midpoint
    // must survive until the final rounding decision, even at PC=24.
    const F80 tie = ext(0x401d, 0xffffffff00000000ull);
    success<u32>(ext(0x401d, 0xfffffffeffffffffull), 0x007f, 0x7fffffff, true, false);
    refused<u32>(image(tie, 0x037f, 0), 10);
    success<u32>(tie, 0x0f7f, 0x7fffffff, true, false);
    success<u32>(ext(0xc01d, 0xffffffff00000000ull), 0x037f, 0x80000000, true, true);
    success<u32>(ext(0xc01e, one), 0x035f, 0x80000000, false, false);
    const F80 below_min = ext(0xc01e, one + 0x80000000u);
    success<u32>(below_min, 0x037f, 0x80000000, true, false);
    refused<u32>(image(below_min, 0x077f, 0), 10);
    success<U64>(ext(0x403d, ~U64{1}), 0x005f, one - 1, false, false);
    success<U64>(ext(0xc03e, one), 0x037f, one, false, false);
    success<U64>(ext(0xc03d, ~U64{}), 0x027f, one, true, true);
    success<U64>(ext(0x403d, ~U64{}), 0x0f7f, one - 1, true, false);
    refused<U64>(image(ext(0x403d, ~U64{}), 0x037f, 7), 10);
    refused<U64>(image(ext(0x403e, one), 0x037f, 7), 10);
    refused<U64>(image(ext(0xc03e, one + 1), 0x037f, 7), 10);
    refused<U64>(image(ext(0x7ffe, ~U64{}), 0x037f, 7), 10);
}

void failures() {
    for (auto bad : {ext(0x7fff, one), ext(0xffff, one + 1), ext(0x7fff, one | (one >> 1)),
                     ext(0, 1), ext(0, one), ext(0x4000, 1)})
        refused<U64>(image(bad, 0x037f, 7), 2);
    auto img = image(ext(0x3fff, one), 0x037f, 0);
    img.occupied &= 0xfeu;
    refused<u32>(img, Site::whole_instruction, FpStack::stack_underflow);
    img.occupied |= 1;
    img.cw = 0x037e;
    img.sw |= 0x8080u;
    refused<U64>(img, Site::whole_instruction, FpStatus::pending_exception);

    Unit unit;
    GuestMemory ram;
    auto host = unit.with_memory(ram);
    CHECK(call<u32>(host, normal, 1, ea) == FpStatus::bad_phase);
    img = image(ext(0xc000, 0xe000000000000000ull), 0x037f, 7);
    CHECK(unit.restore(img) == ok);
    CHECK(call<u32>(host, {0x1000, 3}, 0, ea) == FpStack::unsupported_shape);
    CHECK(call<U64>(host, normal, 0, ea) == FpStack::unsupported_shape);
    CHECK(host.fistp_m32(normal, 1, 3, 11, ea) == FpStack::unsupported_shape);
    CHECK(host.fistp_m64(normal, 1, 2, Site::whole_instruction, ea) == FpStack::unsupported_shape);
    CHECK(!unit.fip_site() && !ram.last_fault());
    check_image(unit, img);

    // Preserve a previously published FIP site as well as all stack bytes,
    // status, tags and the first page when the last page is read-only.
    constexpr Insn prior{0x0ffe, 2};
    CHECK(host.fabs(prior, 0) == ok);
    const auto before = unit.snapshot();
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, 0x3000, Rights::read) == ok);
    CHECK(ram.store(setup, 0x2ffe, u16{0xabcd}) == ok);
    CHECK(call<U64>(host, normal, 1, 0x2ffe) == GuestMemory::denied);
    const auto fault = ram.last_fault();
    CHECK(fault && fault->size == 8 && fault->failed_at == 0x3000 && fault->site.op == 11);
    CHECK(at(unit.last_fault_site(), normal.at(11)) && at(unit.fip_site(), prior.at(0)));
    check_image(unit, before);
    U64 unchanged{};
    CHECK(ram.load(setup, 0x2ffe, unchanged) == ok && unchanged == 0xabcd);
    CHECK(ram.map_page(setup, 0xfffff000, Rights::read_write) == ok);
    CHECK(call<u32>(host, normal, 1, 0xffffffff) == GuestMemory::wrap);
    check_image(unit, before);
    CHECK(at(unit.fip_site(), prior.at(0)));
    u8 byte{};
    CHECK(ram.load(setup, 0xffffffff, byte) == ok && byte == 0);
}
}  // namespace

int main() {
    rounding();
    limits();
    failures();
}
