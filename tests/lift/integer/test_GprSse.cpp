#include "xmm_ops.hpp"

#include <cstdio>

using namespace pcode;
using namespace pcode::integer;

struct Vm : Machine {
    using Machine::Machine;
    XmmFile xmm;
};

#include "sse_cases.inc"

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed check on line %d\n", __LINE__); return 1; } } while (0)

namespace {

constexpr u32 pc = 0x1100, page = 0x2000, sealed = 0x3000;
constexpr u32 signaling_nan = 0x7fa00001, negative_zero = 0x80000000, junk = 0xdeadbeef;
constexpr Site setup{pc, 4, Site::whole_instruction};
constexpr Word budget = 20;

constexpr XmmRegister filled(u32 a, u32 b, u32 c, u32 d) { return {{{a, b, c, d}}, xmm_all_lanes}; }

bool same(const XmmRegister& a, const XmmRegister& b) { return a.lanes == b.lanes && a.known == b.known; }

struct Fixture {
    Vm m{{}, 0x1000, 0x2000, 0x8000, 0x9000, budget};
    bool ready;

    Fixture() {
        constexpr std::array<u8, 4> tail{0xa0, 0x7f, 0x33, 0x44};
        ready = m.ram.map_page(setup, page, GuestMemory::Rights::read_write) == Status::ok &&
                m.ram.map_page(setup, sealed, GuestMemory::Rights::read, tail) == Status::ok;
        for (auto& reg : m.xmm) reg = filled(junk, junk + 1, junk + 2, junk + 3);
    }
    void reg(unsigned off, u32 value) {
        for (unsigned i = 0; i < 4; ++i) m.regs.gpr[off + i] = u8(value >> (8 * i));
    }
    u32 word(u32 address) {
        u32 value = 0;
        ready = ready && m.ram.load(setup, address, value) == Status::ok;
        return value;
    }
    void poke(u32 address, u32 value) { ready = ready && m.ram.store(setup, address, value) == Status::ok; }
};

// A refused instruction must leave GPRs, XMM state and the budget untouched.
template <class F>
bool refuses(Fixture& f, F op, Stop reason, Status memory = Status::ok) {
    const auto gpr = f.m.regs.gpr;
    const auto xmm = f.m.xmm;
    const auto left = f.m.remaining;
    try {
        op(f.m, pc);
        return false;
    } catch (const Fault& fault) {
        bool ok = fault.reason == reason && fault.memory == memory && fault.pc == pc &&
                  f.m.regs.gpr == gpr && f.m.remaining == left;
        for (unsigned i = 0; i < xmm_count; ++i) ok = ok && same(f.m.xmm[i], xmm[i]);
        return ok;
    }
}

int loads() {
    struct Row { void (*op)(Vm&, u32); u32 eax, ecx, address; unsigned to; };
    constexpr Row rows[] = {
        {load_register, 0x2101, 0, 0x2101, 1},
        {load_base_disp, 0x2100, 0, 0x2110, 1},
        {load_disp_base, 0x2100, 0, 0x20f8, 1},
        {load_full, 0x2100, 5, 0x211c, 7},
        {load_full, 0x2100, 0xffffffff, 0x2104, 7},
        {load_base_index, 0x2100, 3, 0x210c, 1},
        {load_disp_index, 0, 7, 0x201c, 1},
        {load_absolute, 0, 0, 0x2010, 0},
    };
    for (const auto& row : rows) {
        Fixture f;
        f.reg(0, row.eax);
        f.reg(4, row.ecx);
        f.poke(row.address, signaling_nan);
        CHECK(f.ready);
        const auto gpr = f.m.regs.gpr;
        row.op(f.m, pc);
        CHECK(same(f.m.xmm[row.to], filled(signaling_nan, 0, 0, 0)));
        CHECK(same(f.m.xmm[row.to ^ 1], filled(junk, junk + 1, junk + 2, junk + 3)));
        CHECK(f.m.regs.gpr == gpr && f.m.remaining == budget - 1);
    }
    Fixture f;
    f.poke(sealed - 4, 0x00010000);
    f.reg(0, sealed - 2);
    load_register(f.m, pc);
    CHECK(f.ready && same(f.m.xmm[1], filled(0x7fa00001, 0, 0, 0)));
    f.reg(0, 0);
    CHECK(refuses(f, load_disp_base, Stop::memory, GuestMemory::unmapped));
    f.m.remaining = 0;
    CHECK(refuses(f, load_absolute, Stop::exhausted));
    return 0;
}

int stores() {
    Fixture f;
    f.reg(0, 0x2100);
    f.reg(4, 2);
    f.m.xmm[2] = filled(signaling_nan, 1, 2, 3);
    store_register(f.m, pc);
    store_full(f.m, pc);
    f.m.xmm[2].lanes[0] = negative_zero;
    store_absolute(f.m, pc);
    CHECK(f.word(0x2100) == signaling_nan && f.word(0x2104) == 0);
    CHECK(f.word(0x2110) == signaling_nan && f.word(0x2020) == negative_zero);
    CHECK(f.m.remaining == budget - 3);

    f.poke(sealed - 4, junk);
    f.reg(0, sealed - 2);  // second page is read-only
    CHECK(refuses(f, store_register, Stop::memory, GuestMemory::denied));
    CHECK(f.word(sealed - 4) == junk);
    f.reg(0, 0x2100);
    f.m.xmm[2].known = xmm_all_lanes & ~xmm_low_lane;
    CHECK(refuses(f, store_register, Stop::unsupported));
    CHECK(f.word(0x2100) == signaling_nan && f.ready);
    return 0;
}

int registers() {
    Fixture f;
    f.m.xmm[3] = filled(1, 2, 3, 4);
    f.m.xmm[4] = filled(signaling_nan, 6, 7, 8);
    merge_self(f.m, pc);
    CHECK(same(f.m.xmm[3], filled(1, 2, 3, 4)));
    merge(f.m, pc);
    CHECK(same(f.m.xmm[3], filled(signaling_nan, 2, 3, 4)));
    CHECK(same(f.m.xmm[4], filled(signaling_nan, 6, 7, 8)));
    xor_pair(f.m, pc);
    CHECK(same(f.m.xmm[3], filled(0, 4, 4, 12)));

    // Unknown lanes travel with a copy instead of turning into zero.
    f.m.xmm[4].known = 0;
    merge(f.m, pc);
    CHECK(f.m.xmm[3].known == (xmm_all_lanes & ~xmm_low_lane));
    f.m.xmm[4].known = xmm_low_lane;
    merge(f.m, pc);
    CHECK(same(f.m.xmm[3], filled(signaling_nan, 4, 4, 12)));
    xor_pair(f.m, pc);
    CHECK(f.m.xmm[3].known == xmm_low_lane);
    f.m.xmm[3].known = 0;
    xor_self(f.m, pc);
    CHECK(same(f.m.xmm[3], xmm_zero));

    for (const auto op : {copy, copy_double}) {
        f.m.xmm[5] = {};
        f.m.xmm[6] = filled(signaling_nan, negative_zero, 11, 12);
        op(f.m, pc);
        CHECK(same(f.m.xmm[5], filled(signaling_nan, negative_zero, 11, 12)));
        f.m.xmm[6].known = 0b0101;
        op(f.m, pc);
        CHECK(f.m.xmm[5].known == 0b0101);
    }
    f.m.remaining = 0;
    CHECK(refuses(f, copy, Stop::exhausted));
    CHECK(refuses(f, xor_self, Stop::exhausted));
    return 0;
}

}  // namespace

int main() {
    const Vm fresh({}, 0x1000, 0x2000, 0x8000, 0x9000, budget);
    for (const auto& reg : fresh.xmm) CHECK(reg.known == 0);
    if (loads() || stores() || registers()) return 1;
    std::puts("SSE moves: ok");
}
