// Synthetic RAM and shadow frames. No image, generated body, constructor or guest instruction is run.
#include "text_calls.hpp"

#include <array>
#include <cstdlib>

namespace whole {
LocalInput sample_input() { std::abort(); }
}
namespace {
using namespace whole;
namespace tc = whole::text_calls;
using Rights = GuestMemory::Rights;
constexpr u32 lo = 0x3000, hi = 0x4000, r = hi - 20, bind_sp = r - 0x64, p = bind_sp - 8;
constexpr u32 lit = 0x8a86a8, obj = 0xa0d160, parent_result = 0xdeadc0de, prior = 0x8badf00d;
constexpr CallEdge edges[]{{0x88f112, 0x623e00, 0x88f117}, {0x88f192, 0x623e00, 0x88f197}};
constexpr Site test_site{0x1000, 1, Site::whole_instruction};
constexpr tc::Use use{tc::slash, 0x623e4f};
void check(bool ok) { if (!ok) std::abort(); }

enum class Source { normal, writable, truncated, changed, missing };
struct Fixture {
    Client m{edges, 0x400000, 0x900000, lo, hi, 60};
    void word(u32 a, u32 v) { check(m.ram.store(test_site, a, v) == Status::ok); }
    u32 word(u32 a) { u32 v{}; check(m.ram.load(test_site, a, v) == Status::ok); return v; }
    void reg(unsigned off, u32 v) {
        for (unsigned i = 0; i != 4; ++i) m.regs.gpr[off + i] = static_cast<u8>(v >> (8 * i));
    }
    explicit Fixture(Source source = Source::normal, int edge = 0, int slot_shift = 0) {
        m.stack = {lo, hi};
        check(m.ram.map_page(test_site, lo, Rights::read_write) == Status::ok);
        check(m.ram.map_page(test_site, exception_list_address, Rights::read_write) == Status::ok);
        constexpr u32 page = lit & ~(GuestMemory::page_size - 1), off = lit - page;
        constexpr char spelling[] = "Device/App";
        std::array<u8, GuestMemory::page_size> data{};
        for (u32 i = 0; i < sizeof(spelling); ++i) data[off + i] = static_cast<u8>(spelling[i]);
        if (source == Source::changed) data[off + 8] = 'z'; // after the slash; do not short-circuit before NUL
        if (source != Source::missing)
            check(m.ram.map_page(test_site, page, source == Source::writable ? Rights::read_write : Rights::read,
                                 data, off, off + sizeof(spelling) - (source == Source::truncated)) == Status::ok);
        if (edge >= 0) {
            const auto e = edges[edge];
            check(m.policy.call(CallKind::direct, e.site, e.target, e.resume, u32(int(r) + 4 + slot_shift)).status == CallStatus::ok);
            m.callers[0] = 0x88f100;
        }
        word(r, 0x88f117); word(r + 4, parent_result); word(r + 8, obj); word(r + 12, lit); word(r + 16, 0);
        word(exception_list_address, r - 12); word(p - 4, prior);
        reg(0, obj); reg(4, 0xc1); reg(8, 0xd2); reg(20, lit); reg(28, parent_result); reg(esp, bind_sp);
        Step s(m, test_site.va, test_site.length);
        for (unsigned off2 : {512u, 514u, 516u, 518u, 519u, 522u, 523u}) s.set_flag(off2, 1);
        s.retire();
        m.xmm[3] = xmm_load_scalar(0x12345678);
    }
    void bind() { tc::bind(m, tc::slash.owner, tc::slash.load_pc, tc::slash); }
    void args() { reg(esp, p); word(p, lit); word(p + 4, '/'); word(p + 0x2c, parent_result); word(p + 0x20, obj); }
    void invoke(u32 pc = use.call_pc) { tc::invoke(m, tc::slash.owner, pc, {tc::slash, pc}); }
    template<class F> void refused(u32 pc, F op) {
        const auto bytes = m.regs.gpr;
        const auto mask = m.regs.gpr_known;
        const auto n = m.remaining, budget = m.policy.remaining();
        const auto seal = m.opaque_owner();
        const auto fp = m.xmm[3].known;
        try { op(); std::abort(); }
        catch (const Blocked& e) { check(e.site == pc); }
        catch (const Fault& e) { check(e.pc == pc && (e.reason == Stop::undefined_gpr || e.reason == Stop::memory)); }
        check(bytes == m.regs.gpr && mask == m.regs.gpr_known && n == m.remaining && budget == m.policy.remaining());
        check(seal == m.opaque_owner() && fp == m.xmm[3].known && word(p - 4) == prior);
    }
};

void accepts_checked_frame_only() {
    Fixture f;
    f.bind(); f.args();
    const auto n = f.m.remaining, budget = f.m.policy.remaining();
    f.invoke();
    Step out(f.m, test_site.va, 1);
    check(out.reg(0, 4) == lit + 6 && out.reg(esp, 4) == p && out.reg(20, 4) == lit);
    check(f.word(p - 4) == use.call_pc + 2 && f.word(p) == lit && f.word(p + 4) == '/' && f.word(r) == 0x88f117);
    check(f.m.remaining == n - 1 && f.m.policy.remaining() == budget && f.m.policy.depth() == 1);
    check(out.holds_import(tc::slash) && f.m.xmm[3].known == 0 && out.flag(522) == 1);
    check((f.m.regs.gpr_known & 0xff0u) == 0u); // ECX, EDX never receive invented outputs
    for (unsigned a : {512u, 514u, 516u, 518u, 519u, 523u}) check(!f.m.regs.known.defined(a));
}
void bind_failures() {
    for (unsigned alias = 0; alias != 3; ++alias) {
        Fixture f;
        auto forged = tc::slash;
        forged.slot = 0x8a4590; // reviewed W10 slot, never a substitute here
        if (alias == 1) ++forged.owner;
        if (alias == 2) ++forged.load_pc;
        f.refused(forged.load_pc, [&]{
            tc::bind(f.m, forged.owner, forged.load_pc, forged);
        });
    }
    for (const auto source : {Source::writable, Source::truncated, Source::changed, Source::missing}) {
        Fixture f(source); f.refused(tc::slash.load_pc, [&]{ f.bind(); });
    }
    for (const auto edge : {-1, 1}) {
        Fixture f(Source::normal, edge); f.refused(tc::slash.load_pc, [&]{ f.bind(); });
    }
    Fixture shifted(Source::normal, 0, -4); shifted.refused(tc::slash.load_pc, [&]{ shifted.bind(); });
    for (unsigned which = 0; which < 8; ++which) {
        Fixture f;
        if (which == 0) f.word(r, 0x88f197);
        if (which == 1) f.m.callers[0] = 0x88f180;
        if (which == 2) f.word(r + 12, lit + 1);
        if (which == 3) f.word(exception_list_address, r - 8);
        if (which == 4) f.reg(20, lit + 1);
        if (which == 5) f.word(r + 4, parent_result + 1);
        if (which == 6) f.word(r + 16, 1);
        if (which == 7) f.m.regs.gpr_known &= ~u32{1}; // genuine pre-bind EAX required by the unskipped spill
        f.refused(tc::slash.load_pc, [&]{ f.bind(); });
    }
}
void use_failures() {
    for (u32 pc : {0x623e4fu, 0x623f00u}) {
        Fixture f;
        constexpr tc::Definition foreign{0x1000, 0x1006, 0x8a4590, 12};
        tc::bind(f.m, foreign.owner, foreign.load_pc, foreign);
        f.args();
        f.refused(pc, [&]{ tc::invoke(f.m, foreign.owner, pc, {foreign, pc}); });
    }

    for (unsigned which = 0; which < 10; ++which) {
        Fixture f;
        if (which) f.bind(); // direct entry to use cannot mint a seal
        f.args();
        u32 pc = use.call_pc;
        if (which == 1) f.word(p + 4, 0x1002f); // the actual specific PUSH, not just its low byte
        if (which == 2) f.word(p, lit + 1);
        if (which == 3) f.word(p + 0x20, 0);
        if (which == 4) f.word(p + 0x2c, 0);
        if (which == 5) pc = 0x623f00; // same opcode/register, different use PC
        if (which == 6) f.word(r, 0x88f197);
        if (which == 7) f.m.regs.gpr[12] = 1; // canonical seal storage damaged
        if (which == 8) f.m.regs.gpr_known &= ~(u32{1} << 28);
        if (which == 9) f.reg(esp, p + 4);
        f.refused(pc, [&]{ f.invoke(pc); });
    }
    Fixture f;
    f.bind(); f.args();
    f.refused(use.call_pc, [&]{ local_call(f.m, use.call_pc, Service::string_search); }); // FF15 ABI never valid
}
} // namespace
int main() { accepts_checked_frame_only(); bind_failures(); use_failures(); }
