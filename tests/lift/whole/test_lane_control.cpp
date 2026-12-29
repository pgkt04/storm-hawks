// Independent synthetic RAM windows, per-byte holes and retirement controls.
#include "packed_move.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
namespace packed = whole::packed_move;
using Rights = GuestMemory::Rights;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "LaneControl:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr Site setup{0, 0, Site::whole_instruction};
constexpr u32 pc = 0x1280, page = 0x35000;
constexpr u8 length = 4;
constexpr unsigned dst = 7;
constexpr XmmRegister prior{{51, 62, 73, 84}, 0xa};
constexpr GuestMemory::Bytes16 source{1, 3, 5, 7, 9, 11, 13, 15, 2, 4, 6, 8, 10, 12, 14, 16};
constexpr XmmRegister result{{0x07050301, 0x0f0d0b09, 0x08060402, 0x100e0c0a}, xmm_all_lanes};

Machine fresh(Word budget = 1) {
    Machine m({}, 0x1000, 0x2000, 0x9000, 0xb000, budget);
    m.xmm[dst] = prior;
    return m;
}

void check_dst(const Machine& m, const XmmRegister& expected) {
    CHECK(m.xmm[dst].known == expected.known && m.xmm[dst].lanes == expected.lanes);
}

void load(Machine& m, u32 ea) {
    Step s(m, pc, length);
    packed::load_aligned(m, s, pc, dst, ea);
}

template<class Action>
void refuse(Machine& m, Stop why, Status status, Action action) {
    const auto budget = m.remaining;
    try { action(); }
    catch (const Fault& f) {
        CHECK(f.pc == pc && f.reason == why && f.memory == status);
        CHECK(m.remaining == budget);
        check_dst(m, prior);
        return;
    }
    CHECK(false);
}

void ram_fault(Machine& m, Status status, u32 failed_at) {
    refuse(m, Stop::memory, status, [&] { load(m, page); });
    const auto f = m.ram.last_fault();
    CHECK(f && f->status == status && f->access == GuestMemory::Access::load);
    CHECK(f->site.va == pc && f->site.length == length && f->site.op == Site::whole_instruction);
    CHECK(f->address == page && f->size == 16 && f->failed_at == failed_at);
}

void source_windows() {
    auto m = fresh();
    ram_fault(m, GuestMemory::unmapped, page);
    CHECK(m.ram.map_page(setup, page, Rights::write, source) == Status::ok);
    ram_fault(m, GuestMemory::denied, page);
    for (bool omit_first : {false, true}) {
        auto clipped = fresh();
        CHECK(clipped.ram.map_page(setup, page, Rights::read, source,
                                   omit_first ? 1 : 0, omit_first ? 16 : 15) == Status::ok);
        ram_fault(clipped, GuestMemory::denied, page);
    }
    auto exact = fresh();
    CHECK(exact.ram.map_page(setup, page, Rights::read, source, 0, 16) == Status::ok);
    load(exact, page);
    check_dst(exact, result);
    CHECK(!exact.ram.last_fault() && exact.remaining == 0);
}

void interior_holes() {
    // All later bytes remain defined. A scalarized or partial read would
    // report the wrong extent, publish a prefix or miss the hole entirely.
    for (u32 i = 0; i < source.size(); ++i) {
        auto m = fresh();
        CHECK(m.ram.map_page(setup, page, Rights::read_write, source) == Status::ok);
        CHECK(m.ram.store_partial(setup, page + i, {}, 1) == Status::ok);
        ram_fault(m, GuestMemory::uninitialized, page + i);
        CHECK(m.ram.store(setup, page + i, source[i]) == Status::ok);
        load(m, page);
        check_dst(m, result);
        CHECK(m.remaining == 0);
    }
}

void pending_transaction() {
    auto m = fresh(2);
    constexpr ImportDefinition identity{0x1100, 0x1150, 0x3400, 24};
    Step(m, identity.load_pc, 6).retire_import(identity);
    CHECK(m.ram.map_page(setup, page, Rights::read_write, source) == Status::ok);
    refuse(m, Stop::unsupported, Status::ok, [&] {
        Step s(m, pc, length);
        s.put(identity.reg_offset, 4, page);
        s.set_flag(flags_base, 1);
        s.store(page + 8, 4, 0xffffffff);
        packed::load_aligned(m, s, pc, dst, s.reg(identity.reg_offset, 4));
    });
    CHECK(Step(m, pc, length).holds_import(identity));
    CHECK(!m.regs.known.defined(flags_base) && !m.ram.last_fault());
    GuestMemory::Bytes16 actual{};
    CHECK(m.ram.load(setup, page, actual) == Status::ok && actual == source);
    load(m, page);
    check_dst(m, result);
    CHECK(m.remaining == 0 && m.opaque_owner() == identity.owner);
}

void mapped_misalignment() {
    auto m = fresh();
    CHECK(m.ram.map_page(setup, page, Rights::read_write) == Status::ok);
    constexpr u32 ea = page + 8;
    CHECK(m.ram.store_bytes(setup, ea, source) == Status::ok);
    refuse(m, Stop::unsupported, Status::ok, [&] { load(m, ea); });
    CHECK(!m.ram.last_fault());
    // Same address and budget are admissible to the original unaligned load.
    Step s(m, pc, length);
    packed::load(m, s, pc, dst, ea);
    check_dst(m, result);
    CHECK(m.remaining == 0);
}

void top_of_space() {
    auto m = fresh();
    constexpr u32 ea = 0xfffffff0u;
    CHECK(m.ram.map_page(setup, 0xfffff000u, Rights::read_write, {},
                         GuestMemory::page_size - 16) == Status::ok);
    CHECK(m.ram.store_bytes(setup, ea, source) == Status::ok);
    refuse(m, Stop::unsupported, Status::ok, [&] {
        Step s(m, pc, length);
        packed::load_aligned(m, s, pc, UINT32_MAX, ea);
    });
    load(m, ea);
    check_dst(m, result);
    CHECK(m.remaining == 0 && !m.ram.last_fault());
    try { load(m, page); }
    catch (const Fault& f) {
        CHECK(f.pc == pc && f.reason == Stop::exhausted && f.memory == Status::ok);
        CHECK(!m.ram.last_fault() && m.remaining == 0);
        check_dst(m, result);
        return;
    }
    CHECK(false);
}
} // namespace

int main() {
    source_windows();
    interior_holes();
    pending_transaction();
    mapped_misalignment();
    top_of_space();
}
