// Synthetic memory objects, register identities, and instruction sites only.
#include "packed_move.hpp"
#include "guest_heap.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
using whole::packed_move::load_aligned;
#define REQUIRE(expr) do { if (!(expr)) { std::fprintf(stderr, "AlignedBits:%d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

constexpr Site seed{0, 0, Site::whole_instruction};
constexpr u32 pc = 0x1800, page = 0x91000;
constexpr ImportDefinition identity{0x1010, 0x1030, 0x3200, 24};
constexpr XmmRegister old{{9, 8, 7, 6}, 0x5};
constexpr GuestMemory::Bytes16 bits{0x01, 0, 0x80, 0xff, 0, 0, 0, 0x80,
                                     0xff, 0xff, 0xff, 0xff, 1, 2, 3, 4};
constexpr XmmRegister expected{{0xff800001, 0x80000000, 0xffffffff, 0x04030201}, xmm_all_lanes};

bool same(const XmmRegister& x, const XmmRegister& y) {
    return x.known == y.known && x.lanes == y.lanes;
}

void read(Machine& m, unsigned dst, Word ea) {
    Step s(m, pc, 3);
    load_aligned(m, s, pc, dst, ea);
}

template<class F>
void fails(Machine& m, Stop reason, Status status, F attempt) {
    const auto remaining = m.remaining;
    const auto before = m.xmm;
    try { attempt(); }
    catch (const Fault& fault) {
        REQUIRE(fault.pc == pc && fault.reason == reason && fault.memory == status);
        REQUIRE(m.remaining == remaining);
        for (unsigned j = 0; j < xmm_count; ++j) REQUIRE(same(before[j], m.xmm[j]));
        return;
    }
    REQUIRE(false);
}

void identity_and_exact_bytes() {
    Machine m({}, 0x1000, 0x2000, page, page + GuestMemory::page_size, 4);
    // All surrounding heap bytes remain outside the 16-byte allocation.
    u32 addr{};
    REQUIRE(GuestHeap::allocate(m.ram, seed, 16, addr) == Status::ok && (addr & 15u) == 0);
    REQUIRE(m.ram.store_bytes(seed, addr, bits) == Status::ok);
    Step init(m, 0x1040, 1);
    init.invalidate_volatile();
    init.set_flag(flags_base, 1);
    init.retire();
    Step(m, identity.load_pc, 6).retire_import(identity);
    m.xmm.fill(old);
    m.mxcsr = 0xffc0;
    const auto regs = m.regs;

    // Opaque ESI and undefined EAX are not readable effective addresses.
    for (unsigned base : {24u, 0u}) {
        fails(m, base == 24 ? Stop::unsupported : Stop::undefined_gpr, Status::ok, [&] {
            Step s(m, pc, 3);
            load_aligned(m, s, pc, 2, s.reg(base, 4));
        });
        REQUIRE(!m.ram.last_fault());
    }
    read(m, 2, addr);
    REQUIRE(m.remaining == 1 && Step(m, pc, 3).holds_import(identity));
    REQUIRE(m.mxcsr == 0xffc0 && m.regs.gpr == regs.gpr && m.regs.gpr_known == regs.gpr_known);
    REQUIRE(m.regs.flags == regs.flags);
    for (unsigned f = flags_base; f < flags_end; ++f) REQUIRE(m.regs.known.defined(f) == regs.known.defined(f));
    for (unsigned j = 0; j < xmm_count; ++j) REQUIRE(same(m.xmm[j], j == 2 ? expected : old));
    GuestMemory::Bytes16 after{};
    REQUIRE(m.ram.load(seed, addr, after) == Status::ok && after == bits);
}

void terminal_address_window() {
    Machine m({}, 0x1000, 0x2000, page, page + GuestMemory::page_size, 1);
    constexpr u32 start = UINT32_MAX - GuestMemory::page_size + 1;
    constexpr u32 ea = UINT32_MAX - 15;
    constexpr u32 offset = ea - start;
    std::array<u8, GuestMemory::page_size> initial{};
    std::copy(bits.begin(), bits.end(), initial.begin() + offset);
    // Only the final m128 is readable. Its end is exactly one past IA32 RAM.
    REQUIRE(m.ram.map_page(seed, start, GuestMemory::Rights::read, initial,
                           offset, GuestMemory::page_size) == Status::ok);
    read(m, 0, ea);
    REQUIRE(same(m.xmm[0], expected) && m.remaining == 0);
}

void fault_precedence() {
    Machine m({}, 0x1000, 0x2000, page, page + GuestMemory::page_size, 1);
    m.xmm.fill(old);
    // Unmapped and misaligned: the alignment guard must win without a RAM fault.
    for (unsigned n = 1; n < 16; ++n) {
        fails(m, Stop::unsupported, Status::ok, [&] { read(m, 1, page + n); });
        REQUIRE(!m.ram.last_fault());
    }
    fails(m, Stop::unsupported, Status::ok, [&] { read(m, xmm_count, page); });
    REQUIRE(!m.ram.last_fault());
    fails(m, Stop::memory, GuestMemory::wrap, [&] { read(m, 1, (Word{1} << 32) + page); });
    REQUIRE(!m.ram.last_fault());
    u32 addr{};
    REQUIRE(GuestHeap::allocate(m.ram, seed, 16, addr) == Status::ok && (addr & 15u) == 0);
    REQUIRE(m.ram.store_bytes(seed, addr, std::span(bits).first(15)) == Status::ok);
    fails(m, Stop::memory, GuestMemory::uninitialized, [&] { read(m, 1, addr); });
    const auto f = m.ram.last_fault();
    REQUIRE(f && f->site.va == pc && f->site.length == 3 && f->site.op == Site::whole_instruction);
    REQUIRE(f->access == GuestMemory::Access::load && f->size == 16 && f->address == addr && f->failed_at == addr + 15);
    REQUIRE(m.ram.store(seed, addr + 15, bits.back()) == Status::ok);
    read(m, 1, addr);
    REQUIRE(m.remaining == 0 && same(m.xmm[1], expected));
    fails(m, Stop::exhausted, Status::ok, [&] { read(m, 1, page + 1); });
}
} // namespace

int main() {
    identity_and_exact_bytes();
    terminal_address_window();
    fault_precedence();
}
