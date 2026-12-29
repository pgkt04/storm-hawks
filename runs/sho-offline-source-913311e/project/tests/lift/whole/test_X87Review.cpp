// Synthetic checks of the W6 scalar interface against physical x87 state.
// Expected encodings are integer constants, never results from the FP codecs.
#include "x87_unit.hpp"

#include <cstdio>
#include <optional>

namespace {
using pcode::F80;
using pcode::GuestMemory;
using pcode::Insn;
using pcode::Site;
using pcode::Status;
using pcode::u8;
using pcode::u16;
using pcode::u32;
using u64 = std::uint64_t;
using whole::X87Unit;
using Image = X87Unit::Image;
using Rights = GuestMemory::Rights;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); return false; } } while (false)

constexpr Site setup{0x1000, 2, Site::whole_instruction};
constexpr Insn literal{0x1100, 2}, load32{0x1200, 6}, load64{0x1300, 6};
constexpr Insn pop32{0x1400, 3}, pop64{0x1500, 4};
constexpr u64 poison = 0x9876543210abcdefull;
constexpr u64 leading = u64{1} << 63;
constexpr u16 preserved = 0x4504;  // C3, C2, C0 and a prior masked ZE

constexpr F80 ext(u16 sign_exp, u64 sig) {
    F80 x{};
    for (unsigned i = 0; i < 8; ++i) x.bytes[i] = static_cast<u8>(sig >> (8*i));
    x.bytes[8] = static_cast<u8>(sign_exp);
    x.bytes[9] = static_cast<u8>(sign_exp >> 8);
    return x;
}

Image seed(unsigned top, unsigned tags) {
    Image x{};
    x.cw = 0x037f;
    x.sw = static_cast<u16>(preserved | 0x0200 | (top << 11));
    x.occupied = static_cast<u8>(tags);
    x.fip = 0xfeed1234;
    // Distinct physical values 2^(3+p), including in the empty registers.
    for (unsigned p = 0; p < 8; ++p) x.physical[p] = ext(static_cast<u16>(0x4002 + p), leading);
    return x;
}

bool same(const Image& a, const Image& b) {
    if (a.cw != b.cw || a.sw != b.sw || a.occupied != b.occupied || a.fip != b.fip) return false;
    for (unsigned i = 0; i < 8; ++i)
        if (a.physical[i].bytes != b.physical[i].bytes) return false;
    return true;
}

bool at(std::optional<Site> actual, Site expected) {
    return actual && actual->va == expected.va && actual->length == expected.length && actual->op == expected.op;
}

bool word_is(GuestMemory& ram, u32 ea, u64 expected) {
    u64 value{};
    return ram.load(setup, ea, value) == Status::ok && value == expected;
}

bool physical_ring() {
    GuestMemory ram;
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == Status::ok);
    X87Unit unit;
    auto host = unit.with_memory(ram);
    constexpr u32 ea = 0x2223;
    for (unsigned top = 0; top < 8; ++top) {
        const unsigned dest = (top + 7) % 8;
        for (unsigned tags = 0; tags < 256; ++tags) {
            const auto before = seed(top, tags);
            CHECK(unit.restore(before) == Status::ok);
            const bool room = !(tags & (1u << dest));
            CHECK((host.fld1(literal, 0, 1) == Status::ok) == room);
            auto pushed = before;
            if (room) {
                pushed.sw = static_cast<u16>(preserved | (dest << 11));
                pushed.occupied |= static_cast<u8>(1u << dest);
                pushed.physical[dest] = ext(0x3fff, leading);
                pushed.fip = literal.va;
                CHECK(at(unit.fip_site(), literal.at(0)));
            } else {
                CHECK(!unit.fip_site() && at(unit.last_fault_site(), literal.at(Site::whole_instruction)));
            }
            CHECK(same(unit.snapshot(), pushed));

            CHECK(unit.restore(before) == Status::ok);
            CHECK(ram.store(setup, ea, poison) == Status::ok);
            const bool present = tags & (1u << top);
            CHECK((host.fstp_m32(pop32, 0, 1, 2, ea) == Status::ok) == present);
            auto popped = before;
            if (present) {
                popped.sw = static_cast<u16>(preserved | (((top + 1) % 8) << 11));
                popped.occupied &= static_cast<u8>(~(1u << top));
                popped.fip = pop32.va;  // No physical lane changes, even at the empty tail.
                CHECK(at(unit.fip_site(), pop32.at(0)));
            } else {
                CHECK(!unit.fip_site() && at(unit.last_fault_site(), pop32.at(Site::whole_instruction)));
            }
            CHECK(same(unit.snapshot(), popped));
            const u64 stored = (poison & 0xffffffff00000000ull) | ((130u + top) << 23);
            CHECK(word_is(ram, ea, present ? stored : poison));
        }
    }
    return true;
}

bool late_store() {
    GuestMemory ram;
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == Status::ok);
    constexpr u8 last[]{0x57};
    CHECK(ram.map_page(setup, 0x3000, Rights::read, last) == Status::ok);
    CHECK(ram.store(setup, 0x2ff8, poison) == Status::ok);
    X87Unit unit;
    auto expected = seed(6, 0xc5);
    // Negative halfway case: odd retained significand, so round away from zero.
    expected.physical[7] = ext(0xbfff, leading + 0xc00);
    CHECK(unit.restore(expected) == Status::ok);
    auto host = unit.with_memory(ram);
    CHECK(host.fstp_m32(pop32, 0, 1, 2, 0x2100) == Status::ok);
    expected.sw = preserved | 0x3800;
    expected.occupied = 0x85;
    expected.fip = pop32.va;
    CHECK(same(unit.snapshot(), expected));

    // Seven writable bytes. A u32 preflight or two separate stores is insufficient.
    CHECK(host.fstp_m64(pop64, 3, 4, 5, 0x2ff9) != Status::ok);
    const auto fault = ram.last_fault();
    CHECK(fault && fault->status == GuestMemory::denied && fault->access == GuestMemory::Access::store);
    CHECK(fault->size == 8 && fault->address == 0x2ff9 && fault->failed_at == 0x3000);
    CHECK(at(fault->site, pop64.at(5)) && at(unit.last_fault_site(), pop64.at(5)));
    CHECK(at(unit.fip_site(), pop32.at(0)) && same(unit.snapshot(), expected));
    CHECK(word_is(ram, 0x2ff8, poison) && word_is(ram, 0x2ff9, 0x579876543210abcdull));

    // Same operation, valid destination. PE and C1 must now commit, TOP wraps.
    CHECK(host.fstp_m64(pop64, 3, 4, 5, 0x2123) == Status::ok);
    CHECK(word_is(ram, 0x2123, 0xbff0000000000002ull));
    expected.sw = preserved | 0x0220;
    expected.occupied = 0x05;
    expected.fip = pop64.va;
    CHECK(at(unit.fip_site(), pop64.at(3)) && same(unit.snapshot(), expected));
    CHECK(host.fld_m64(load64, 1, 12, 11, 0x2123) == Status::ok);
    expected.sw = preserved | 0x3820;
    expected.occupied = 0x85;
    expected.fip = load64.va;
    expected.physical[7] = ext(0xbfff, leading + 0x1000);
    CHECK(at(unit.fip_site(), load64.at(1)) && same(unit.snapshot(), expected));
    return true;
}

bool conversion_refusals() {
    GuestMemory ram;
    CHECK(ram.map_page(setup, 0x4000, Rights::read_write) == Status::ok);
    CHECK(ram.map_page(setup, 0x5000, Rights::read_write) == Status::ok);
    constexpr u32 ea = 0x4ffd;
    CHECK(ram.store(setup, ea, poison) == Status::ok);
    X87Unit unit;
    auto host = unit.with_memory(ram);
    struct Rejection { u16 cw; F80 single_source, double_source; };
    constexpr Rejection cases[]{
        // Codec refusal before any numerical facts: pseudo-denormal and quiet NaN.
        {0x037f, ext(0, leading), ext(0, leading)},
        {0x037f, ext(0x7fff, leading + (leading >> 1)), ext(0x7fff, leading + (leading >> 1))},
        // Just below min-normal, yet rounds to min-normal. tiny_after alone misses it.
        {0x037f, ext(0x3f80, ~u64{}), ext(0x3c00, ~u64{})},
        // Top exponent still in range, but significand rounding carries into infinity.
        {0x037f, ext(0x407e, ~u64{}), ext(0x43fe, ~u64{})},
        // Inexact with unmasked PE, or a directed mode unsupported by RNE.
        {0x035f, ext(0x3fff, leading + 1), ext(0x3fff, leading + 1)},
        {0x077f, ext(0x3fff, leading + 1), ext(0x3fff, leading + 1)},
    };
    for (const auto& c : cases) {
        auto before = seed(3, 0x29);
        before.cw = c.cw;
        before.physical[3] = c.single_source;
        CHECK(unit.restore(before) == Status::ok);
        CHECK(host.fstp_m32(pop32, 0, 1, 2, ea) != Status::ok);
        CHECK(at(unit.last_fault_site(), pop32.at(1)) && same(unit.snapshot(), before));
        CHECK(word_is(ram, ea, poison));
        before.physical[3] = c.double_source;
        CHECK(unit.restore(before) == Status::ok);
        CHECK(host.fstp_m64(pop64, 3, 4, 5, ea) != Status::ok);
        CHECK(at(unit.last_fault_site(), pop64.at(4)) && same(unit.snapshot(), before));
        CHECK(word_is(ram, ea, poison));
    }
    CHECK(!ram.last_fault());

    // Reject both a subnormal and a NaN after the load, not at its memory op.
    CHECK(unit.restore(seed(2, 0x44)) == Status::ok);
    CHECK(host.fldz(literal, 0, 1) == Status::ok);
    auto expected = seed(2, 0x44);
    expected.fip = literal.va;
    expected.sw = preserved | 0x0800;
    expected.occupied = 0x46;
    expected.physical[1] = F80{};
    CHECK(same(unit.snapshot(), expected));
    for (u64 bits : {0x8000000000000001ull, 0x7ff800007fc00001ull}) {
        CHECK(ram.store(setup, ea, bits) == Status::ok);
        CHECK(host.fld_m64(load64, 1, 12, 11, ea) != Status::ok);
        CHECK(at(unit.last_fault_site(), load64.at(12)) && same(unit.snapshot(), expected));
        CHECK(host.fld_m32(load32, 0, 10, 10, ea) != Status::ok);
        CHECK(at(unit.last_fault_site(), load32.at(10)) && same(unit.snapshot(), expected));
        CHECK(at(unit.fip_site(), literal.at(0)) && word_is(ram, ea, bits));
    }
    CHECK(host.fld_m64(load64, 1, 12, 11, 0x5ff9) != Status::ok);
    CHECK(at(unit.last_fault_site(), load64.at(11)) && same(unit.snapshot(), expected));
    CHECK(ram.store(setup, ea, u32{0x80000000}) == Status::ok);
    CHECK(host.fld_m32(load32, 0, 10, 10, ea) == Status::ok);
    expected.fip = load32.va;
    expected.sw = preserved;
    expected.occupied = 0x47;
    expected.physical[0] = ext(0x8000, 0);
    CHECK(same(unit.snapshot(), expected) && at(unit.fip_site(), load32.at(0)));
    return true;
}
}  // namespace

int main() {
    return physical_ring() && late_store() && conversion_refusals() ? 0 : 1;
}
