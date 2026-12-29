#include "compare_service.hpp"
#include "scalar_service.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <optional>

namespace {
using namespace pcode;
using namespace pcode::integer;
namespace cmp = whole::cmp32;
using cmp::Op;

#define CHECK(e) do { if (!(e)) { std::fprintf(stderr, "SimdCompare:%d: %s\n", __LINE__, #e); std::abort(); } } while (false)

constexpr u32 pc = 0x1100, page = 0x3000, reset = 0x1f80;
constexpr unsigned lhs = 5, rhs = 2;
// Expected architectural EFLAGS words, not internal flag-register offsets.
constexpr u32 gt = 0, lt = 0x01, eq = 0x40, un = 0x45, written = 0x8d5;
constexpr u32 one = 0x3f800000, qnan = 0xffc00001, snan = 0x7fbfffff;
constexpr Site site{pc, 3, Site::whole_instruction};

struct Thread : Machine {
    Thread() : Machine({}, 0x1000, 0x2000, 0x8000, 0x9000, 10000) {
        for (unsigned i = 0; i < regs.gpr.size(); ++i) regs.gpr[i] = u8(0xb7u + i);
        // Preserve both defined and undefined control flags (including their raw bytes).
        for (unsigned off = flags_base; off < flags_end; ++off) {
            if (off & 1) regs.known.define(off);
            regs.flags[off - flags_base] = regs.known.defined(off) ? u8(1) : u8(0x8c);
        }
        for (unsigned i = 0; i < xmm_count; ++i)
            xmm[i] = {{{one + i, 0x7f800001u + i, 0xffc12345u + i, 0xdeadc000u + i}}, u8(1u | (i << 1))};
    }
};

struct Before {
    Registers regs;
    XmmFile xmm;
    std::optional<u32> csr;
    Word budget;
    explicit Before(const Machine& m) : regs(m.regs), xmm(m.xmm), csr(m.mxcsr), budget(m.remaining) {}

    void check(const Machine& m, bool retired, u32 eflags, u32 raised) const {
        CHECK(m.remaining == budget - unsigned(retired));
        if (retired) CHECK(csr && m.mxcsr == (*csr | raised));
        else CHECK(m.mxcsr == csr);
        CHECK(m.regs.gpr == regs.gpr);
        for (unsigned i = 0; i < xmm_count; ++i)
            CHECK(m.xmm[i].known == xmm[i].known && m.xmm[i].lanes == xmm[i].lanes);
        for (unsigned i = 0; i < regs.flags.size(); ++i) {
            const bool changed = retired && (written & (1u << i));
            CHECK(m.regs.known.defined(flags_base + i) == (changed || regs.known.defined(flags_base + i)));
            CHECK(m.regs.flags[i] == (changed ? u8((eflags >> i) & 1) : regs.flags[i]));
        }
    }
};

void success(Machine& m, u32 eflags, u32 raised, auto execute) {
    Before before(m);
    Step s(m, pc, site.length);
    execute(s);
    before.check(m, true, eflags, raised);
}

void refused(Machine& m, auto execute, Stop stop = Stop::unsupported, Status why = Status::ok) {
    Before before(m);
    try {
        Step s(m, pc, site.length);
        execute(s);
    } catch (const Fault& f) {
        CHECK(f.reason == stop && f.memory == why && f.pc == pc);
        before.check(m, false, 0, 0);
        return;
    }
    CHECK(false);
}

void compare(Thread& m, Op op, u32 a, u32 b, u32 eflags, u32 raised) {
    m.xmm[lhs].lanes[0] = a;
    m.xmm[rhs].lanes[0] = b;
    const auto run = [&](Step& s) { cmp::reg(m, s, pc, op, lhs, rhs); };
    if (((*m.mxcsr >> 7) & raised) == raised) success(m, eflags, raised, run);
    else refused(m, run);
}

void ordered_boundaries() {
    // Independently ordered vectors, including adjacent normals, the tiny/normal
    // boundary, infinities and both zero encodings (same rank).
    struct Value { u32 raw; int rank; bool denormal; };
    constexpr Value values[] = {
        {0xff800000, -8, false}, {0xff7fffff, -7, false}, {0xbf800001, -6, false},
        {0xbf800000, -5, false}, {0x80800001, -4, false}, {0x80800000, -3, false},
        {0x807fffff, -2, true}, {0x80000001, -1, true}, {0x80000000, 0, false},
        {0x00000000, 0, false}, {0x00000001, 1, true}, {0x007fffff, 2, true},
        {0x00800000, 3, false}, {0x00800001, 4, false}, {0x3f800000, 5, false},
        {0x3f800001, 6, false}, {0x7f7fffff, 7, false}, {0x7f800000, 8, false}
    };
    Thread m;
    for (Op op : {Op::comiss, Op::ucomiss}) {
        for (auto a : values) for (auto b : values) {
            m.mxcsr = reset | 0x24u;  // old divide-by-zero/precision unrelated to comparison
            compare(m, op, a.raw, b.raw, a.rank < b.rank ? lt : a.rank == b.rank ? eq : gt,
                    a.denormal || b.denormal ? 2u : 0u);
        }
    }
}

void masks_and_nans() {
    Thread m;
    for (u32 mask = 0; mask < 64; ++mask) for (u32 old : {0u, 0x3fu}) {
        const u32 csr = (mask << 7) | old;
        for (Op op : {Op::comiss, Op::ucomiss}) {
            for (bool swap : {false, true}) {
                for (auto nan : {qnan, snan, 0x7fc00000u, 0xff800001u}) {
                    // Negative and positive, minimal and maximal payloads.
                    m.mxcsr = csr;
                    const bool quiet = nan == qnan || nan == 0x7fc00000u;
                    compare(m, op, swap ? nan : one, swap ? one : nan, un,
                            op == Op::comiss || !quiet ? 1u : 0u);
                }
                m.mxcsr = csr;
                compare(m, op, swap ? 0x80000001u : one, swap ? one : 0x80000001u,
                        swap ? lt : gt, 2);
            }
            // Unmasked stale IE/DE alone is not an exception; a normal ordered
            // comparison still overwrites unordered flags and preserves sticky bits.
            m.mxcsr = csr;
            compare(m, op, one, one, eq, 0);
            m.mxcsr = csr;
            compare(m, op, qnan, snan, un, 1);
            m.mxcsr = csr;
            compare(m, op, qnan, 0x7fc12345u, un, op == Op::comiss ? 1u : 0u);
        }
    }

    // Aliased XMM sources. Even self-compare is unordered for NaN, and a
    // signaling NaN remains signaling in both source lanes after the comparison.
    m.mxcsr = reset;
    m.xmm[lhs].lanes[0] = snan;
    success(m, un, 1, [&](Step& s) { cmp::reg(m, s, pc, Op::ucomiss, lhs, lhs); });
    m.xmm[lhs].lanes[0] = 0x80000000u;
    success(m, eq, 0, [&](Step& s) { cmp::reg(m, s, pc, Op::comiss, lhs, lhs); });
}

void checked_inputs() {
    Thread a, b;
    const auto run = [&](Step& s) { cmp::reg(b, s, pc, Op::comiss, lhs, rhs); };
    a.mxcsr = reset;
    compare(a, Op::comiss, qnan, one, un, 1);
    refused(b, run);  // missing MXCSR is not the reset profile, even on finite inputs
    for (unsigned bit = 6; bit < 32; ++bit) {
        if (bit >= 7 && bit < 13) continue;
        b.mxcsr = reset | (1u << bit);
        refused(b, run);
    }
    b.mxcsr = 0;  // genuinely supplied all-zero state
    compare(b, Op::ucomiss, one, qnan, un, 0);
    CHECK(a.mxcsr == (reset | 1u) && b.mxcsr == 0u);
    for (unsigned i : {lhs, rhs}) {
        const u8 valid = b.xmm[i].known;
        b.xmm[i].known &= ~xmm_low_lane;
        refused(b, run);
        b.xmm[i].known = valid;
    }
    b.mxcsr = reset;
    refused(b, [&](Step& s) { cmp::reg(b, s, pc, Op::comiss, xmm_count, rhs); });
    refused(b, [&](Step& s) { cmp::reg(b, s, pc, Op::comiss, lhs, xmm_count); });
    refused(b, [&](Step& s) { cmp::reg(b, s, pc, static_cast<Op>(99), lhs, rhs); });
    // Mixed NaN and subnormal precedence is deliberately outside the service.
    for (Op op : {Op::comiss, Op::ucomiss}) for (auto nan : {qnan, snan}) {
        for (bool swap : {false, true}) {
            b.xmm[lhs].lanes[0] = swap ? 1u : nan;
            b.xmm[rhs].lanes[0] = swap ? nan : 1u;
            refused(b, [&](Step& s) { cmp::reg(b, s, pc, op, lhs, rhs); });
        }
    }
}

void shared_arithmetic_state() {
    Thread m;
    m.mxcsr = reset;
    m.xmm[lhs].lanes[0] = 0x3fc00000;  // 1.5
    m.xmm[rhs].lanes[0] = 0x3f800001;  // 1 + 2^-23
    {
        Step s(m, pc, 4);
        whole::sse32::reg(m, s, pc, whole::sse32::Op::mul, lhs, rhs);
    }
    // The preceding scalar result is the even neighbor in a tie. A compare
    // must use that low lane, not the original operand, and not clear PE.
    CHECK(m.mxcsr == (reset | 0x20u));
    m.xmm[rhs].lanes[0] = 0x3fc00001;
    success(m, gt, 0, [&](Step& s) { cmp::reg(m, s, pc, Op::ucomiss, lhs, rhs); });
    m.xmm[rhs].lanes[0] = qnan;
    success(m, un, 1, [&](Step& s) { cmp::reg(m, s, pc, Op::comiss, lhs, rhs); });
    // The reverse handoff: exact arithmetic must preserve compare's sticky IE
    // and not change its flags. A later conditional consumer still sees PF/ZF/CF.
    {
        Step s(m, pc, 4);
        whole::sse32::reg(m, s, pc, whole::sse32::Op::sub, lhs, lhs);
    }
    CHECK(m.mxcsr == (reset | 0x21u) && m.xmm[lhs].lanes[0] == 0);
    Step consumer(m, pc, 2);
    CHECK(consumer.flag(0x202) && consumer.flag(0x206) && consumer.flag(0x200));
}

void memory_and_retirement() {
    Thread m;
    constexpr std::array<u8, 5> next_one{0xee, 0x01, 0x00, 0x80, 0x3f};
    constexpr std::array<u8, 4> qnan_bytes{0x01, 0x00, 0xc0, 0xff};
    constexpr u32 p2 = page + GuestMemory::page_size;
    CHECK(m.ram.map_page(site, page, GuestMemory::Rights::read, next_one, 1, 5) == Status::ok);
    CHECK(m.ram.map_page(site, p2, GuestMemory::Rights::read, qnan_bytes, 0, 4) == Status::ok);
    CHECK(m.ram.map_page(site, 0xfffff000u, GuestMemory::Rights::read) == Status::ok);
    const auto load = [&](Step& s, Op op, Word ea) { cmp::mem(m, s, pc, op, lhs, ea); };
    m.mxcsr = reset;
    m.xmm[lhs].lanes[0] = one;
    m.xmm[rhs].known = 0;  // a memory operand does not require a second XMM
    success(m, lt, 0, [&](Step& s) { load(s, Op::comiss, page + 1); });
    m.mxcsr = 0;
    success(m, un, 0, [&](Step& s) { load(s, Op::ucomiss, p2); });
    refused(m, [&](Step& s) { load(s, Op::comiss, p2); });
    m.mxcsr = reset;
    success(m, un, 1, [&](Step& s) { load(s, Op::comiss, p2); });
    refused(m, [&](Step& s) { load(s, Op::comiss, page + 2); }, Stop::memory, GuestMemory::denied);
    auto fault = m.ram.last_fault();
    CHECK(fault && fault->site.va == pc && fault->site.length == site.length && fault->site.op == site.op);
    CHECK(fault->access == GuestMemory::Access::load && fault->address == page + 2 && fault->size == 4);
    refused(m, [&](Step& s) { load(s, Op::ucomiss, 0xfffffffeu); }, Stop::memory, GuestMemory::wrap);
    refused(m, [&](Step& s) { load(s, Op::ucomiss, (Word{1} << 32) + p2); }, Stop::memory, GuestMemory::wrap);

    m.xmm[rhs].known = xmm_low_lane;
    m.xmm[rhs].lanes[0] = snan;
    m.mxcsr = reset;
    success(m, lt, 0, [&](Step& s) { load(s, Op::comiss, page + 1); });
    // Synthetic late Step failure after comparison. Neither the unordered
    // flags nor the sticky IE may leak through a failing retire().
    refused(m, [&](Step& s) {
        s.store(page + 1, 4, 0);
        cmp::reg(m, s, pc, Op::comiss, lhs, rhs);
    }, Stop::memory, GuestMemory::denied);
    fault = m.ram.last_fault();
    CHECK(fault && fault->access == GuestMemory::Access::store);
    m.remaining = 1;
    success(m, lt, 0, [&](Step& s) { load(s, Op::comiss, page + 1); });
    refused(m, [&](Step& s) { load(s, Op::comiss, p2); }, Stop::exhausted);
}
}  // namespace

int main() {
    ordered_boundaries();
    masks_and_nans();
    checked_inputs();
    shared_arithmetic_state();
    memory_and_retirement();
}
