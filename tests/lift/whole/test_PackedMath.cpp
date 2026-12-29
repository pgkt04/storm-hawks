// Invented instruction sites, RAM and binary32 bit patterns only. No host FP.
#include "packed_math.hpp"
#include "guest_heap.hpp"

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <optional>

namespace {
using namespace pcode;
using namespace pcode::integer;
namespace packed = whole::packed_math;
namespace sse = whole::sse32;
using packed::Op;
using Lanes = decltype(XmmRegister::lanes);
using Rights = GuestMemory::Rights;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "PackedMath:%d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

constexpr u32 pc = 0x1330, page = 0x6000, ea = page + 0x30;
constexpr Site setup{0, 0, Site::whole_instruction};
constexpr u32 one = 0x3f800000, two = 0x40000000, negative = 0x80000000;
constexpr Lanes ones{one, one, one, one};
constexpr ImportDefinition tag{0x1230, 0x1240, 0x4400, 12};

Machine fresh(Word budget = 8) { return Machine({}, 0x1000, 0x2000, page, page + 0x2000, budget); }

void seed(Machine& m) {
    Step s(m, pc, 1);
    s.put(28, 4, 0x337799ff);
    s.invalidate_volatile();
    s.set_flag(0x200, 1);
    s.retire();
    Step(m, tag.load_pc, 6).retire_import(tag);
    m.callers[0] = 0x1780;
    m.mxcsr = 0x1f81u;
    m.xmm[1] = {ones, xmm_all_lanes};
    m.xmm[5] = {ones, xmm_all_lanes};
    m.xmm[6] = {{1, 2, 0x80000001, 4}, 0x5};
}

struct Snapshot {
    Registers regs;
    XmmFile xmm;
    std::optional<u32> csr;
    Word budget;
    decltype(Machine::callers) callers;
    std::size_t depth;
    u32 owner;

    explicit Snapshot(const Machine& m) : regs(m.regs), xmm(m.xmm), csr(m.mxcsr), budget(m.remaining),
        callers(m.callers), depth(m.policy.depth()), owner(m.opaque_owner()) {}

    // A successful packed instruction may change only its destination, MXCSR
    // and the instruction budget. On refusal even that destination is frozen.
    void outside(const Machine& m, unsigned except = xmm_count) const {
        CHECK(m.regs.gpr == regs.gpr && m.regs.gpr_known == regs.gpr_known && m.regs.flags == regs.flags);
        for (unsigned f = flags_base; f < flags_end; ++f) CHECK(m.regs.known.defined(f) == regs.known.defined(f));
        CHECK(m.callers == callers && m.policy.depth() == depth && m.opaque_owner() == owner);
        for (unsigned i = 0; i < xmm_count; ++i) if (i != except) {
            CHECK(m.xmm[i].known == xmm[i].known && m.xmm[i].lanes == xmm[i].lanes);
        }
    }
};

void rr(Machine& m, Op op, unsigned dst = 1, unsigned src = 5) {
    Step s(m, pc, 3);
    packed::reg(m, s, pc, op, dst, src);
}
void rm(Machine& m, Op op, Word address, unsigned dst = 1) {
    Step s(m, pc, 5);
    packed::mem(m, s, pc, op, dst, address);
}

template<class F> void refused(Machine& m, Stop reason, F action, Status status = Status::ok) {
    const Snapshot before(m);
    try { action(); }
    catch (const Fault& f) {
        CHECK(f.pc == pc && f.reason == reason && f.memory == status);
        before.outside(m);
        CHECK(m.remaining == before.budget && m.mxcsr == before.csr);
        return;
    }
    CHECK(false);
}

struct Case { Op op; Lanes left, right, result; u32 csr, next; };
constexpr Case cases[]{
    // Only lane 0 is inexact: nearest-even rounds the odd significand up.
    {Op::add, {one+1, negative|one, negative, two}, {0x33800000, one, negative, 0xc0400000},
              {one+2, 0, negative, negative|one}, 0x1f81, 0x1fa1},
    // Sticky PE alone is not an exception, even when PE is unmasked.
    {Op::sub, {one, negative|one, negative, two}, {two, one, 0, negative|two},
              {negative|one, negative|two, negative, 0x40800000}, 0x20, 0x20},
    // Only the last lane raises PE; the unrelated, unmasked ZE sticky survives.
    {Op::mul, {0x3fc00000, 0, negative, one+1}, {0x3fc00000, negative|one, negative, one+1},
              {0x40100000, negative, 0, one+2}, 0x1004, 0x1024},
    // Opposite zero signs are equal, so return the right bits in either order.
    {Op::min, {0, negative, negative|two, 0xc0400000}, {negative, 0, 0xc0400000, negative|two},
              {negative, 0, 0xc0400000, 0xc0400000}, 0x25, 0x25},
    {Op::max, {0, negative, negative|two, 0xc0400000}, {negative, 0, 0xc0400000, negative|two},
              {negative, 0, negative|two, negative|two}, 0x25, 0x25},
    // Exact same nonzero bits, mixed signs, and comparison across zero.
    {Op::min, {one, negative|one, two, negative}, {one, negative|one, negative|two, one},
              {one, negative|one, negative|two, negative}, 0, 0},
    {Op::max, {one, negative|one, two, negative}, {one, negative|one, negative|two, one},
              {one, negative|one, two, one}, 0, 0},
};

void results() {
    for (const auto& c : cases) for (bool memory : {false, true}) {
        auto m = fresh(3);
        seed(m);
        m.mxcsr = c.csr;
        m.xmm[1] = {c.left, xmm_all_lanes};
        if (memory) {
            CHECK(m.ram.map_page(setup, page, Rights::read_write) == Status::ok);
            for (unsigned i = 0; i < xmm_lanes; ++i) CHECK(m.ram.store(setup, ea + i * 4, c.right[i]) == Status::ok);
        } else m.xmm[5] = {c.right, xmm_all_lanes};
        const Snapshot before(m);
        if (memory) rm(m, c.op, ea); else rr(m, c.op);
        before.outside(m, 1);
        CHECK(m.remaining == 0 && m.mxcsr == c.next);
        CHECK(m.xmm[1].known == xmm_all_lanes && m.xmm[1].lanes == c.result);
        if (memory) for (unsigned i = 0; i < xmm_lanes; ++i) {
            u32 x{};
            CHECK(m.ram.load(setup, ea + i * 4, x) == Status::ok && x == c.right[i]);
        }
    }
    auto m = fresh(3);
    seed(m);
    m.xmm[1] = {{one, negative|two, negative, 0x7f7fffff}, xmm_all_lanes};
    rr(m, Op::sub, 1, 1);
    CHECK(m.xmm[1].lanes == Lanes{} && m.xmm[1].known == xmm_all_lanes && m.remaining == 0);
}

void bad_inputs() {
    auto m = fresh(); seed(m);
    constexpr Op ops[]{Op::add, Op::sub, Op::mul, Op::min, Op::max};
    for (auto op : ops) for (unsigned reg : {1u, 5u}) {
        for (unsigned i = 0; i < xmm_lanes; ++i) {
            m.xmm[reg].known = u8(xmm_all_lanes ^ (1u << i));
            refused(m, Stop::unsupported, [&] { rr(m, op); });
        }
        m.xmm[reg].known = xmm_all_lanes;
        for (u32 bits : {0x7fc00001u, 0x7f800001u, 0xff800000u, 0x807fffffu, 1u}) {
            m.xmm[reg].lanes[3] = bits;
            const auto status = ((bits & 0x7fffffffu) >= 0x7f800000u) ? sse::refused_nonfinite : sse::refused_subnormal;
            refused(m, Stop::unsupported, [&] { rr(m, op); }, status);
        }
        m.xmm[reg].lanes[3] = one;
    }
    refused(m, Stop::unsupported, [&] { rr(m, Op::mul, xmm_count, 5); });
    refused(m, Stop::unsupported, [&] { rr(m, Op::add, 1, xmm_count); });
    refused(m, Stop::unsupported, [&] { rr(m, static_cast<Op>(99)); }, sse::refused_operation);

    // Lane 0 would publish a different rounded result and raise PE. A late
    // overflow or tiny value must publish neither the result nor the sticky.
    m.xmm[1].lanes[0] = one+1; m.xmm[5].lanes[0] = one+1;
    m.xmm[1].lanes[3] = 0x7f7fffff; m.xmm[5].lanes[3] = two;
    refused(m, Stop::unsupported, [&] { rr(m, Op::mul); }, sse::refused_overflow);
    m.xmm[1].lanes[3] = 0x00800000; m.xmm[5].lanes[3] = 0x3f000000;
    refused(m, Stop::unsupported, [&] { rr(m, Op::mul); }, sse::refused_tiny);
}

void controls() {
    auto m = fresh(); seed(m);
    m.mxcsr.reset();
    refused(m, Stop::unsupported, [&] { rr(m, Op::min); });
    for (u32 unsupported : {0x40u, 0x2000u, 0x4000u, 0x8000u, 0x10000u, 0x80000000u}) {
        m.mxcsr = 0x1f80u | unsupported;
        refused(m, Stop::unsupported, [&] { rr(m, Op::add); });
    }
    // Only a middle lane is inexact. Unmasking PE refuses even if already sticky.
    for (u32 sticky : {0u, 0x20u}) {
        m.mxcsr = 0x0f80u | sticky;
        m.xmm[1].lanes[2] = one+1; m.xmm[5].lanes[2] = 0x33800000;
        refused(m, Stop::unsupported, [&] { rr(m, Op::add); });
    }
    m.mxcsr = 0x1f80u;
    refused(m, Stop::memory, [&] {
        Step s(m, pc, 3);
        s.store(page, 4, 3);  // unmapped; retirement is the last fallible action
        packed::reg(m, s, pc, Op::add, 1, 5);
    }, GuestMemory::unmapped);
}

void checked_memory() {
    auto m = fresh(); seed(m);
    CHECK(m.ram.map_page(setup, page, Rights::read_write) == Status::ok);
    for (unsigned low = 1; low < 16; ++low)
        refused(m, Stop::memory, [&] { rm(m, Op::mul, ea + low); }, GuestMemory::bad_alignment);
    CHECK(!m.ram.last_fault());
    refused(m, Stop::memory, [&] { rm(m, Op::mul, Word{1} << 32); }, GuestMemory::wrap);
    refused(m, Stop::memory, [&] { rm(m, Op::mul, page + GuestMemory::page_size); }, GuestMemory::unmapped);
    CHECK(m.ram.map_page(setup, page + GuestMemory::page_size, Rights::write) == Status::ok);
    refused(m, Stop::memory, [&] { rm(m, Op::mul, page + GuestMemory::page_size); }, GuestMemory::denied);
    // Uninitialized byte in lane 3: one full-width, attributed read, not four scalar reads.
    u32 heap{};
    CHECK(GuestHeap::allocate(m.ram, setup, 16, heap) == Status::ok);
    for (unsigned i = 0; i < 15; ++i) CHECK(m.ram.store(setup, heap + i, u8{0}) == Status::ok);
    refused(m, Stop::memory, [&] { rm(m, Op::mul, heap); }, GuestMemory::uninitialized);
    const auto fault = m.ram.last_fault();
    CHECK(fault && fault->size == 16 && fault->access == GuestMemory::Access::load && fault->address == heap);
    CHECK(fault->failed_at == heap + 15 && fault->site.va == pc && fault->site.length == 5 && fault->site.op == Site::whole_instruction);
    m.xmm[1].known ^= 0x8;
    refused(m, Stop::unsupported, [&] { rm(m, Op::mul, ea); });

    auto exhausted = fresh(0);
    refused(exhausted, Stop::exhausted, [&] { rm(exhausted, Op::mul, ea + 1); });
    refused(exhausted, Stop::exhausted, [&] { rr(exhausted, Op::min); });
    CHECK(!exhausted.ram.last_fault());
}
}  // namespace

int main() {
    results();
    bad_inputs();
    controls();
    checked_memory();
}
