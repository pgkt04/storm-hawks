#include "scalar_service.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
namespace sse = whole::sse32;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "ModeFlags line %d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

constexpr u32 pc = 0x1100, page = 0x3000, reset = 0x1f80, pe = 0x20, pm = 0x1000;
constexpr unsigned dst = 7, src = 1;
// 1.5 * (1 + 2^-23) is halfway between adjacent floats; it rounds up, raising PE.
constexpr XmmRegister left{{{0x3fc00000, 0x7f800001, 0xabcdef01, 0x80000000}}, 0b1011};
constexpr XmmRegister right{{{0x3f800001, 0, 0, 0}}, xmm_low_lane};

struct Thread : Machine {
    Thread() : Machine({}, 0x1000, 0x2000, 0x8000, 0x9000, 512) {
        xmm[dst] = left;
        xmm[src] = right;
    }
    void multiply(Step& s) { sse::reg(*this, s, pc, sse::Op::mul, dst, src); }
};

void refused(Machine& m, auto execute, Stop why = Stop::unsupported, Status status = Status::ok) {
    const auto before = m.xmm;
    const auto csr = m.mxcsr;
    const Word budget = m.remaining;
    try {
        Step s(m, pc, 4);
        execute(s);
    } catch (const Fault& f) {
        CHECK(f.reason == why && f.pc == pc && f.memory == status);
        CHECK(m.mxcsr == csr && m.remaining == budget);
        for (unsigned i = 0; i < xmm_count; ++i)
            CHECK(m.xmm[i].known == before[i].known && m.xmm[i].lanes == before[i].lanes);
        return;
    }
    CHECK(false);
}

void masks_and_stickies() {
    Thread m;
    // Every mask pattern, both with and without preexisting PE. A fresh PE
    // must be tested against PM, not against any mask or the sticky delta.
    for (u32 mask = 0; mask < 64; ++mask) {
        for (u32 old : {0x1fu, 0x3fu}) {
            const u32 csr = (mask << 7) | old;
            m.mxcsr = csr;
            m.xmm[dst] = left;
            if (csr & pm) {
                const Word before = m.remaining;
                Step s(m, pc, 4);
                m.multiply(s);
                CHECK(m.remaining == before - 1 && m.mxcsr == (csr | pe));
                CHECK(m.xmm[dst].lanes[0] == 0x3fc00002);
            } else {
                refused(m, [&](Step& s) { m.multiply(s); });
            }
            // No pending-exception test of *old* sticky bits. Self-subtraction
            // must consume the same known low lane twice, leaving the rest alone.
            const auto sticky = m.mxcsr;
            const Word before = m.remaining;
            Step s(m, pc, 4);
            sse::reg(m, s, pc, sse::Op::sub, dst, dst);
            CHECK(m.mxcsr == sticky && m.remaining == before - 1);
            CHECK(m.xmm[dst].known == left.known && m.xmm[dst].lanes[0] == 0);
            for (unsigned i = 1; i < xmm_lanes; ++i) CHECK(m.xmm[dst].lanes[i] == left.lanes[i]);
        }
    }
}

void explicit_thread_state() {
    Thread first, second;
    first.mxcsr = reset;
    Step step(first, pc, 4);
    first.multiply(step);
    const auto run = [&](Step& s) { second.multiply(s); };
    refused(second, run);  // no MXCSR was supplied for this thread
    for (unsigned bit = 6; bit < 32; ++bit) {
        if (bit >= 7 && bit <= 12) continue;
        second.mxcsr = reset | (1u << bit);  // DAZ, RC, FTZ or reserved
        refused(second, run);
    }
    second.mxcsr = reset;
    for (unsigned i : {dst, src}) {
        const auto known = second.xmm[i].known;
        second.xmm[i].known &= ~xmm_low_lane;
        refused(second, run);
        second.xmm[i].known = known;
    }
    refused(second, [&](Step& s) { sse::reg(second, s, pc, sse::Op::mul, xmm_count, src); });
    refused(second, [&](Step& s) { sse::reg(second, s, pc, sse::Op::mul, dst, xmm_count); });
    CHECK(first.mxcsr == (reset | pe) && second.mxcsr == reset);
}

void memory_and_retirement() {
    Thread m;
    m.mxcsr = reset;
    constexpr Site site{pc, 4, Site::whole_instruction};
    // Exactly one readable unaligned dword, no room for a vector fetch.
    constexpr std::array<u8, 5> input{0, 1, 0, 0x80, 0x3f};
    CHECK(m.ram.map_page(site, page, GuestMemory::Rights::read, input, 1, 5) == Status::ok);
    const auto load = [&](Step& s, Word addr) { sse::mem(m, s, pc, sse::Op::mul, dst, addr); };
    refused(m, [&](Step& s) { load(s, page + 2); }, Stop::memory, GuestMemory::denied);
    const auto fault = m.ram.last_fault();
    CHECK(fault && fault->access == GuestMemory::Access::load && fault->size == 4);
    CHECK(fault->site.va == pc && fault->site.length == 4 && fault->site.op == Site::whole_instruction);
    refused(m, [&](Step& s) { load(s, (Word{1} << 32) + page + 1); }, Stop::memory, GuestMemory::wrap);

    // Force a fault at Step::retire, *after* an accepted inexact calculation.
    // No real scalar form stages a store. Neither PE nor the result may leak.
    refused(m, [&](Step& s) {
        s.store(page + 1, 4, 0);
        m.multiply(s);
    }, Stop::memory, GuestMemory::denied);
    CHECK(m.ram.last_fault()->access == GuestMemory::Access::store);
    m.xmm[src].known = 0;
    m.remaining = 1;
    Step last(m, pc, 4);
    load(last, page + 1);
    CHECK(m.remaining == 0 && m.mxcsr == (reset | pe));
    CHECK(m.xmm[dst].lanes[0] == 0x3fc00002 && m.xmm[dst].known == left.known);
    refused(m, [&](Step& s) { load(s, page); }, Stop::exhausted);
}
}  // namespace

int main() {
    masks_and_stickies();
    explicit_thread_state();
    memory_and_retirement();
}
