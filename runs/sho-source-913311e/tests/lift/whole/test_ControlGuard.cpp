// Synthetic transaction boundaries for the x87 control transfers. No guest rows.
#include "guest_heap.hpp"
#include "x87_unit.hpp"

#include <cstdio>
#include <cstdlib>
#include <optional>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using Rights = GuestMemory::Rights;
using Access = GuestMemory::Access;
constexpr auto ok = Status::ok;
constexpr Site setup{0x8000, 0, Site::whole_instruction};
constexpr Insn read_cw{0x8010, 4}, write_cw{0x8020, 4}, narrow{0x8030, 3};
constexpr u16 source = 1, sink = 2;
constexpr u32 page = 0x9000, word = page + 5, split = page + GuestMemory::page_size - 1;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); std::exit(EXIT_FAILURE); } } while (false)

bool at(std::optional<Site> site, Site expected) {
    return site && site->va == expected.va && site->length == expected.length && site->op == expected.op;
}

void unchanged(const Unit& unit, const Image& expected) {
    const auto actual = unit.snapshot();
    CHECK(actual.sw == expected.sw && actual.cw == expected.cw);
    CHECK(actual.fip == expected.fip && actual.occupied == expected.occupied);
    for (unsigned i = 0; i < 8; ++i) CHECK(actual.physical[i].bytes == expected.physical[i].bytes);
}

void split_fault(const GuestMemory& ram, const Unit& unit, Status why, Access access, u32 ea) {
    const Site site = access == Access::load ? read_cw.at(source) : write_cw.at(sink);
    const auto f = ram.last_fault();
    CHECK(f && f->status == why && f->access == access && f->address == ea && f->size == 2);
    CHECK(f->failed_at == std::uint64_t{ea} + 1);
    CHECK(at(f->site, site) && at(unit.last_fault_site(), site));
}

template<GuestMemoryWord T>
T inspect(GuestMemory& ram, u32 ea) {
    T v{};
    CHECK(ram.load(setup, ea, v) == ok);
    return v;
}

// Enumerate legal high bytes, independently of the ledger's reserved-bit mask.
// Even a refused load must leave the previous control word available for saving.
void all_encodings() {
    GuestMemory ram;
    CHECK(ram.map_page(setup, page, Rights::read_write) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    Image expected{0x027f, 0x4500, 0, 0x11223344, {}};
    CHECK(unit.restore(expected) == ok);
    for (unsigned raw = 0; raw <= 0xffffu; ++raw) {
        const auto cw = static_cast<u16>(raw);
        CHECK(ram.store(setup, word, cw) == ok);
        const auto result = host.fldcw_m16(read_cw, source, word);
        const unsigned hi = raw >> 8;
        const bool valid_hi = hi == 0 || hi == 2 || hi == 3 || hi == 4 || hi == 6 || hi == 7 ||
                              hi == 8 || hi == 10 || hi == 11 || hi == 12 || hi == 14 || hi == 15;
        if (valid_hi && (raw % 256) >= 64 && (raw % 256) < 128) {
            CHECK(result == ok);
            expected.cw = cw;
        } else {
            CHECK(result == FpStatus::bad_control && at(unit.last_fault_site(), read_cw.at(source)));
        }
        CHECK(inspect<u16>(ram, word) == cw);
        CHECK(host.fnstcw_m16(write_cw, sink, word) == ok);
        CHECK(inspect<u16>(ram, word) == expected.cw);
        unchanged(unit, expected);
    }
    CHECK(!unit.fip_site() && !ram.last_fault());
}

// Every subset of the six sticky flags against every new mask. SF accompanies
// IE here but is not a seventh exception. A latent exception is not cleared by
// FNSTCW, and cannot be hidden by a subsequent waiting load of the old masks.
void deferred_faults() {
    GuestMemory ram;
    CHECK(ram.map_page(setup, page, Rights::read_write) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    for (unsigned flags = 0; flags < 64; ++flags) {
        const auto sw = static_cast<u16>(0x6f00u | flags | ((flags & 1u) ? 0x40u : 0u));
        for (unsigned masks = 0; masks < 64; ++masks) {
            Image expected{0x037f, sw, 0x95, 0x88442211, {}};
            CHECK(unit.restore(expected) == ok);
            expected.cw = static_cast<u16>(0x0240u | masks);
            CHECK(ram.store(setup, word, expected.cw) == ok);
            CHECK(host.fldcw_m16(read_cw, source, word) == ok);
            const bool pending = (flags & masks) != flags;
            if (pending) expected.sw |= 0x8080;
            unchanged(unit, expected);
            CHECK(ram.store(setup, word, u16{0x037f}) == ok);
            if (pending) {
                CHECK(host.fldcw_m16(read_cw, source, 0) == FpStatus::pending_exception);
                CHECK(host.fldcw_m16(read_cw, source, word) == FpStatus::pending_exception);
                CHECK(at(unit.last_fault_site(), read_cw.at(Site::whole_instruction)));
            }
            CHECK(host.fnstcw_m16(write_cw, sink, word + 2) == ok);
            CHECK(inspect<u16>(ram, word + 2) == expected.cw);
            unchanged(unit, expected);
            if (!pending) {
                CHECK(host.fldcw_m16(read_cw, source, word) == ok);
                expected.cw = 0x037f;
                unchanged(unit, expected);
            }
        }
    }
    CHECK(!ram.last_fault());
}

void interrupted_inexact() {
    GuestMemory ram;
    CHECK(ram.map_page(setup, page, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, split + 1, Rights::read) == ok);
    CHECK(ram.store(setup, split, u8{0xdd}) == ok);
    constexpr u32 dst = word + 8;
    CHECK(ram.store(setup, dst, u32{0xdeadbeef}) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    Image expected{0x037f, 0x6d00, 0x25, 0x76543210, {}}; // TOP=5, C1 clear
    for (unsigned i = 0; i < 8; ++i) expected.physical[i].bytes.fill(static_cast<u8>(0xa0 + i));
    // Invented 1 + 3*2^-24. A binary32 tie with odd lower neighbor; RNE increments.
    expected.physical[5].bytes = {0, 0, 0, 0, 0x80, 1, 0, 0x80, 0xff, 0x3f};
    CHECK(unit.restore(expected) == ok);
    // A late failure after rounding cannot publish PE, C1, the pop or FIP.
    CHECK(host.fstp_m32(narrow, 0, 1, 2, split) == GuestMemory::denied);
    CHECK(at(unit.last_fault_site(), narrow.at(2)) && !unit.fip_site());
    CHECK(inspect<u8>(ram, split) == 0xdd);
    unchanged(unit, expected);
    const auto replace = [&](u16 cw) {
        CHECK(ram.store(setup, word, cw) == ok);
        CHECK(host.fldcw_m16(read_cw, source, word) == ok);
        expected.cw = cw;
    };
    replace(0x025f); // no leaked PE => no pending exception; new inexact cannot commit
    unchanged(unit, expected);
    CHECK(host.fstp_m32(narrow, 0, 1, 2, dst) == FpStatus::unsupported);
    CHECK(at(unit.last_fault_site(), narrow.at(1)) && !unit.fip_site());
    CHECK(inspect<u32>(ram, dst) == 0xdeadbeef);
    unchanged(unit, expected);
    replace(0x0e7f); // directed rounding is representable, not a grant for the RNE codec
    CHECK(host.fst_m32(narrow, 0, 1, 2, dst) == FpStatus::unsupported);
    CHECK(inspect<u32>(ram, dst) == 0xdeadbeef);
    unchanged(unit, expected);
    replace(0x037f);
    CHECK(host.fst_m32(narrow, 0, 1, 2, dst) == ok);
    CHECK(inspect<u32>(ram, dst) == 0x3f800002);
    expected.fip = narrow.va;
    expected.sw = 0x6f20;
    unchanged(unit, expected);
    // Prior masked PE becomes pending. An attempted save must still reach RAM.
    replace(0x025f);
    expected.sw = 0xefa0;
    unchanged(unit, expected);
    CHECK(host.fnstcw_m16(write_cw, sink, split) == GuestMemory::denied);
    split_fault(ram, unit, GuestMemory::denied, Access::store, split);
    CHECK(inspect<u8>(ram, split) == 0xdd);
    CHECK(host.fnstcw_m16(write_cw, sink, word + 2) == ok);
    CHECK(inspect<u16>(ram, word + 2) == 0x025f);
    CHECK(at(unit.last_fault_site(), write_cw.at(sink)));
    CHECK(host.fldcw_m16(read_cw, source, 0) == FpStatus::pending_exception);
    CHECK(at(unit.last_fault_site(), read_cw.at(Site::whole_instruction)));
    CHECK(ram.last_fault() && at(ram.last_fault()->site, write_cw.at(sink)));
    CHECK(at(unit.fip_site(), narrow.at(0)));
    unchanged(unit, expected);
}

void split_definitions() {
    GuestMemory ram;
    Unit unit;
    auto host = unit.with_memory(ram);
    Image expected{0x0b7f, 0x4504, 0x09, 0x1234abcd, {}};
    CHECK(unit.restore(expected) == ok);
    u32 base{};
    CHECK(GuestHeap::allocate(ram, setup, GuestMemory::page_size + 1, base) == ok);
    const auto ea = base + GuestMemory::page_size - 1;
    // Even a definitively invalid low byte must not outrank an unknown high byte.
    CHECK(ram.store(setup, ea, u8{0x80}) == ok);
    CHECK(host.fldcw_m16(read_cw, source, ea) == GuestMemory::uninitialized);
    split_fault(ram, unit, GuestMemory::uninitialized, Access::load, ea);
    unchanged(unit, expected);
    CHECK(host.fnstcw_m16(write_cw, sink, ea) == ok);
    CHECK(inspect<u8>(ram, ea) == 0x7f && inspect<u8>(ram, ea + 1) == 0x0b);
    CHECK(unit.select_precision53() == ok && unit.snapshot().cw == 0x0a7f);
    CHECK(host.fldcw_m16(read_cw, source, ea) == ok);
    unchanged(unit, expected);

    // Adjacent, individually accessible bytes are not one cross-allocation word.
    u32 left{}, right{};
    CHECK(GuestHeap::allocate(ram, setup, GuestMemory::page_size, left) == ok);
    CHECK(GuestHeap::allocate(ram, setup, 1, right) == ok);
    CHECK(left + GuestMemory::page_size == right);
    CHECK(ram.store(setup, right - 1, u8{0x7e}) == ok);
    CHECK(ram.store(setup, right, u8{2}) == ok);
    CHECK(host.fldcw_m16(read_cw, source, right - 1) == GuestMemory::denied);
    split_fault(ram, unit, GuestMemory::denied, Access::load, right - 1);
    CHECK(host.fnstcw_m16(write_cw, sink, right - 1) == GuestMemory::denied);
    split_fault(ram, unit, GuestMemory::denied, Access::store, right - 1);
    CHECK(inspect<u8>(ram, right - 1) == 0x7e && inspect<u8>(ram, right) == 2);
    unchanged(unit, expected);

    // Valid pages on both sides of 2^32 must not turn transfer wrap into success.
    CHECK(ram.map_page(setup, 0xfffff000, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, 0, Rights::read_write) == ok);
    CHECK(ram.store(setup, UINT32_MAX, u8{0x55}) == ok);
    CHECK(host.fldcw_m16(read_cw, source, UINT32_MAX) == GuestMemory::wrap);
    split_fault(ram, unit, GuestMemory::wrap, Access::load, UINT32_MAX);
    CHECK(host.fnstcw_m16(write_cw, sink, UINT32_MAX) == GuestMemory::wrap);
    split_fault(ram, unit, GuestMemory::wrap, Access::store, UINT32_MAX);
    CHECK(inspect<u8>(ram, UINT32_MAX) == 0x55 && inspect<u8>(ram, 0) == 0);
    unchanged(unit, expected);
}
} // namespace

int main() {
    all_encodings();
    deferred_faults();
    interrupted_inexact();
    split_definitions();
}
