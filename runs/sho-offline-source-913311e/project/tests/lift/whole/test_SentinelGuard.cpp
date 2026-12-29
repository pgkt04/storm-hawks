// Storage/adapter tests only. No guest instruction stream, dispatch, image,
// translated function or loader. Successful adapter calls require a test-only
// npos_sites.hpp at compile time; an ordinary build tests refusals and RAM.
#include "program.hpp"
#include "tls_layout.hpp"

#include <array>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <type_traits>

namespace {
using namespace whole;
using Page = npos_guest::Page;
using Rights = GuestMemory::Rights;
constexpr auto ok = Status::ok;
constexpr u32 page = GuestMemory::page_size, base = 0x301000, iat = 0x8a4000;
constexpr u32 narrow = 0x8a434c, wide = 0x8a4258;
constexpr Site setup{0x321, 0, Site::whole_instruction};
constexpr u32 unknown = 0x1237;
#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "SentinelGuard:%d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

static_assert(!std::is_copy_constructible_v<Page> && !std::is_copy_assignable_v<Page> &&
              !std::is_move_constructible_v<Page> && !std::is_move_assignable_v<Page>);
static_assert(base == command_page + page && base + page <= tls32::image.begin);
static_assert(base + page <= GuestHeap::base && base + page <= tls32::teb.value &&
              base + page <= tls32::block_page.base.value && base + page <= tls32::vector_page.base.value &&
              base + page <= StreamWords::window_begin && base + page <= cursor_resource::Table::window_begin &&
              base + page <= GuestMemory::mutex_band_begin);

constexpr bool has_slot(u32 slot) {
    for (const auto r : npos_guest::rules) if (r.slot == slot) return true;
    return false;
}
constexpr u32 first = has_slot(narrow) ? 0 : 4, limit = has_slot(wide) ? 8 : 4;
static_assert(first < limit);
static_assert([] { for (const auto r : npos_guest::rules) if (r.pc == unknown) return false; return true; }());

struct Fixture : Client {
    explicit Fixture(Word credit = 7) : Client({}, 0x1000, 0x2000, 0x50000, 0x51000, credit) {
        for (unsigned i = 0; i < regs.gpr.size(); ++i) regs.gpr[i] = u8(0x83 + i);
        regs.gpr_known = 0xa50c5312u;
        for (unsigned off = flags_base; off < flags_end; ++off) {
            regs.flags[off - flags_base] = u8(off & 1u);
            if ((off & 2u) != 0) regs.known.define(off);
        }
        // Distinguish both a successful local data operation and a refusal
        // from a service boundary that clears unrelated machine state.
        mxcsr = 0x1f80;
        xmm[6].known = xmm_all_lanes;
        xmm[6].lanes = {19, 29, 39, 49};
        environment.command_line_address = 0x65020;
    }
};

void state_is(const Fixture& m, const Registers& expected, Word credit) {
    CHECK(m.remaining == credit && m.regs.gpr == expected.gpr && m.regs.gpr_known == expected.gpr_known);
    CHECK(m.regs.flags == expected.flags);
    for (unsigned off = flags_base; off < flags_end; ++off)
        CHECK(m.regs.known.defined(off) == expected.known.defined(off));
    constexpr std::array<u32, 4> lanes{19, 29, 39, 49};
    CHECK(m.xmm[6].known == xmm_all_lanes && m.xmm[6].lanes == lanes && m.mxcsr == 0x1f80u);
    CHECK(m.environment.command_line_address == 0x65020 && m.policy.depth() == 0);
}

enum class Rejection { blocked, exhausted };
void refused(Fixture& m, u32 pc, Rejection expected) {
    const auto regs = m.regs;
    const auto credit = m.remaining;
    CHECK(!m.ram.last_fault());
    try { load_npos_cell(m, pc); CHECK(false); }
    catch (const Blocked& b) { CHECK(expected == Rejection::blocked && b.site == pc); }
    catch (const Fault& f) { CHECK(expected == Rejection::exhausted && f.reason == Stop::exhausted && f.pc == pc); }
    state_is(m, regs, credit);
    CHECK(!m.ram.last_fault());
}

void storage_bounds() {
    Fixture m;
    const std::array<u8, 4> decoy{0x12, 0x34, 0x56, 0x78};
    CHECK(m.ram.map_page(setup, command_page, Rights::read_write, decoy, 0, 4) == ok);
    CHECK(m.ram.map_page(setup, iat, Rights::read, {}, 0xa48) == ok);
    const auto epoch = m.ram.snapshot_epoch();
    m.npos.emplace(m.ram, setup);
    CHECK(m.npos->bound_to(m.ram) && m.ram.snapshot_epoch() == epoch);
    u32 word{};
    CHECK(m.ram.load(setup, command_page, word) == ok && word == 0x78563412u);
    CHECK(m.ram.load(setup, base - 1, word) == GuestMemory::denied && word == 0x78563412u);
    CHECK(m.ram.load(setup, base + page, word) == GuestMemory::unmapped && word == 0x78563412u);
    for (const u32 slot : {wide, narrow}) {
        CHECK(m.ram.load(setup, slot, word) == GuestMemory::denied && word == 0x78563412u);
        CHECK(m.ram.store(setup, slot, u32{0}) == GuestMemory::denied);
    }
    for (u32 k = 0; k < page; ++k) {
        const bool live = k - first < limit - first;
        CHECK(m.ram.is_read_only(base + k) == live);
        u8 b = 0x34;
        CHECK(m.ram.store(setup, base + k, u8{0x34}) == GuestMemory::denied);
        if (live) {
            CHECK(m.ram.load(setup, base + k, b) == ok && b == 0xff);
        } else {
            CHECK(m.ram.load(setup, base + k, b) == GuestMemory::denied && b == 0x34);
        }
    }
    CHECK(m.ram.store_bytes(setup, base + limit - 2, decoy) == GuestMemory::denied);
    CHECK(m.ram.store_partial(setup, base + first, {}, 4) == GuestMemory::denied);
    for (u32 k = first; k < limit; k += 4) {
        CHECK(m.ram.store(setup, base + k, u32{1}) == GuestMemory::denied);
        CHECK(m.ram.load(setup, base + k, word) == ok && word == UINT32_MAX);
    }
    word = 0x51d8;
    CHECK(m.ram.load(setup, base + limit - 3, word) == GuestMemory::denied && word == 0x51d8);
    CHECK(m.ram.load(setup, base + first - 1, word) == GuestMemory::denied && word == 0x51d8);
}

void map_collisions() {
    for (const unsigned mode : {0u, 1u, 2u}) {
        Fixture m;
        // Existing denied reservation, disjoint window, or byte-for-byte twin.
        constexpr std::array<u8, 8> ones{255,255,255,255,255,255,255,255};
        const auto result = mode == 0 ? m.ram.reserve_page(setup, base) :
                            mode == 1 ? m.ram.map_page(setup, base, Rights::read_write, {}, 42, 43) :
                                        m.ram.map_page(setup, base, Rights::read, ones, first, limit);
        CHECK(result == ok);
        if (mode == 1) CHECK(m.ram.store(setup, base + 42, u8{0x5e}) == ok);
        const auto regs = m.regs;
        const auto epoch = m.ram.snapshot_epoch();
        try { m.npos.emplace(m.ram, setup); CHECK(false); }
        catch (const Fault& f) { CHECK(f.reason == Stop::memory && f.memory == GuestMemory::alias && f.pc == setup.va); }
        CHECK(!m.npos && m.ram.snapshot_epoch() == epoch);
        state_is(m, regs, 7);
        const auto err = m.ram.last_fault();
        CHECK(err && err->site.va == setup.va && err->access == GuestMemory::Access::map && err->address == base);
        u8 byte = 3;
        if (mode == 1) CHECK(m.ram.load(setup, base + 42, byte) == ok && byte == 0x5e);
        if (mode != 2) CHECK(m.ram.load(setup, base + first, byte) == GuestMemory::denied && byte == (mode == 1 ? 0x5e : 3));
        else CHECK(m.ram.load(setup, base + first, byte) == ok && byte == 255);
    }
}

void identity_and_epoch() {
    Fixture m;
    GuestMemory foreign;
    m.npos.emplace(m.ram, setup);
    Page twin(foreign, setup);
    CHECK(twin.bound_to(foreign) && m.ram.snapshot_epoch() == foreign.snapshot_epoch());
    CHECK(!m.npos->bound_to(foreign) && !twin.bound_to(m.ram));
    GuestMemory copy = m.ram;
    CHECK(!m.npos->bound_to(copy));
    m.ram = copy;
    CHECK(!m.npos->bound_to(m.ram));
    u32 bytes = 0;
    CHECK(m.ram.load(setup, base + first, bytes) == ok && bytes == UINT32_MAX);
}

#ifdef SENTINEL_GUARD_SET
// This guard prevents a misconfigured include order from exercising an image PC.
constexpr bool invented_table() {
    unsigned matches = 0;
    for (const auto r : npos_guest::rules) {
        if (!((r.pc == 0x1100 && r.slot == narrow && r.reg == 0) ||
              (r.pc == 0x1220 && r.slot == narrow && r.reg == 8) ||
              (r.pc == 0x1380 && r.slot == narrow && r.reg == 4) ||
              (r.pc == 0x1440 && r.slot == wide && r.reg == 4) ||
              (r.pc == 0x1510 && r.slot == wide && r.reg == 0) ||
              (r.pc == 0x16c0 && r.slot == wide && r.reg == 8))) return false;
        ++matches;
    }
    return matches == (SENTINEL_GUARD_SET == 3 ? 6u : 3u) &&
           has_slot(narrow) == bool(SENTINEL_GUARD_SET & 1) && has_slot(wide) == bool(SENTINEL_GUARD_SET & 2);
}
static_assert(invented_table());

void synthetic_rows() {
    for (const auto r : npos_guest::rules) {
        const u32 pointer = base + (r.slot == wide ? 4 : 0);
        Fixture m(1);
        CHECK(m.ram.map_page(setup, iat, Rights::read, {}, 0xa48) == ok);
        m.npos.emplace(m.ram, setup);
        const u32 mask = 15u << r.reg;
        m.regs.gpr_known &= ~mask;
        auto expected = m.regs;
        const auto bytes = std::bit_cast<std::array<u8,4>>(pointer);
        for (unsigned i = 0; i < 4; ++i) expected.gpr[r.reg + i] = bytes[i];
        expected.gpr_known |= mask;
        load_npos_cell(m, r.pc);
        state_is(m, expected, 0); // exactly one retirement, no adjacent dereference
        CHECK(!m.ram.last_fault());
        u32 address = 0, value = 0;
        for (unsigned i = 0; i < 4; ++i) address |= u32(m.regs.gpr[r.reg + i]) << (8 * i);
        CHECK(address == pointer && address != r.slot && address != UINT32_MAX);
        CHECK(m.ram.load(setup, address, value) == ok && value == UINT32_MAX);
        refused(m, r.pc, Rejection::exhausted);
        refused(m, r.pc + 1, Rejection::blocked);
        m.remaining = 2;
        refused(m, r.pc + 1, Rejection::blocked);
        refused(m, r.pc + (r.reg == 0 ? 5u : 6u), Rejection::blocked);
    }
}

// Invented, unrelated nonnumeric state. A data load is not a call boundary
// and cannot turn this metadata into an ordinary numeric register value.
void synthetic_tag() {
    constexpr ImportDefinition other{0x1000, 0x1080, 0x34000, 24};
    Fixture m(3);
    Step(m, other.load_pc, 6).retire_import(other);
    CHECK(m.opaque_owner() == other.owner);
    m.npos.emplace(m.ram, setup);
    load_npos_cell(m, npos_guest::rules[0].pc);
    CHECK(m.remaining == 1 && Step(m, 0x17a0, 1).holds_import(other));
}
void synthetic_refusals() {
    constexpr u32 pc = npos_guest::rules[0].pc;
    Fixture m(0);
    Page decoy(m.ram, setup); // bytes are present but no per-Client receipt
    refused(m, pc, Rejection::exhausted);
    m.remaining = 4;
    refused(m, pc, Rejection::blocked);
    GuestMemory foreign;
    m.npos.emplace(foreign, setup);
    CHECK(decoy.bound_to(m.ram) && m.ram.snapshot_epoch() == foreign.snapshot_epoch());
    refused(m, pc, Rejection::blocked);
    Fixture restored(4);
    restored.npos.emplace(restored.ram, setup);
    GuestMemory copy = restored.ram;
    restored.ram = copy;
    refused(restored, pc, Rejection::blocked);
    restored.remaining = 0;
    refused(restored, pc, Rejection::exhausted);
}
#endif
} // namespace

int main() {
    storage_bounds();
    map_collisions();
    identity_and_epoch();
    Fixture m(0);
    refused(m, unknown, Rejection::blocked);
    m.npos.emplace(m.ram, setup);
    m.remaining = 3;
    refused(m, unknown, Rejection::blocked);
#ifdef SENTINEL_GUARD_SET
    synthetic_rows();
    synthetic_refusals();
    synthetic_tag();
#endif
}
