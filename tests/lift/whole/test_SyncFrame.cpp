// Direct value boundary only: invented RAM and register data, sealed row labels.
#include "semaphore_create.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
using namespace whole;
constexpr u32 page = GuestMemory::page_size, low = 0x28000, high = low + page, sp = low + 64;
constexpr auto rule = semaphore_guest::rules[0];
constexpr Site label{rule.pc, 6, Site::whole_instruction};
constexpr std::array edges{CallEdge{0x1200, 0x1400, 0x1205}};
constexpr std::array<u32, 4> args{0, 0, 32767, 0};
void check(bool value, const char* why) {
    if (!value) { std::fprintf(stderr, "SyncFrame: %s\n", why); std::abort(); }
}
void point(Client& m, u32 address) {
    std::memcpy(m.regs.gpr.data() + esp, &address, sizeof(address));
    m.regs.gpr_known |= u32{15} << esp;
}
struct World {
    Client m{edges, 0x1000, 0x2000, low, high, 64};
    World() {
        using R = GuestMemory::Rights;
        check(m.ram.map_page(label, low, R::read_write) == Status::ok, "map stack");
        check(m.ram.map_page(label, rule.cell / page * page, R::read_write) == Status::ok, "map cell");
        m.stack = {low, high};
        point(m, sp);
        m.environment.input.thread_id = 73;
        m.mutexes.emplace(m.ram);
        Frame f(m, m.environment, label);
        for (unsigned i = 0; i < args.size(); ++i) f.put32(sp + i * 4, args[i]);
    }
};
template<class Body> void blocked(Client& m, Site site, Body body, const char* why) {
    Frame f(m, m.environment, site);
    try { body(m, f); }
    catch (const Blocked& b) { check(b.site == site.va && !f.has_result(), why); return; }
    check(false, why);
}
void must_issue_once(Client& m) {
    Frame f(m, m.environment, label);
    const auto bytes = m.regs.gpr;
    const auto mask = m.regs.gpr_known;
    semaphore_create(m, f);
    check(f.has_result() && !f.has_high_result(), "missing single word");
    check(f.result() >= anon_mutex::WordSpace::band_begin && f.result() < anon_mutex::WordSpace::band_end &&
          f.result() % 4 == 0, "not an issued word");
    check(m.regs.gpr == bytes && m.regs.gpr_known == mask && f.get32(rule.cell) == 0,
          "creation retired the frame or performed its later save");
    check(!m.mutexes->witnessed_semaphore(m.ram, 73, rule.pc, rule.save, rule.cell), "premature witness");
    blocked(m, label, semaphore_create, "replay before save");
}
void literal_guards() {
    World w;
    Frame f(w.m, w.m.environment, label);
    for (unsigned i = 0; i < args.size(); ++i) {
        f.put32(sp + 4 * i, args[i] | 0x80000000u);
        blocked(w.m, label, semaphore_create, "ignored high bit of argument");
        f.put32(sp + 4 * i, args[i]);
    }
    f.put32(sp + 8, 0);
    blocked(w.m, label, mutex_create, "mutex accepted three zeros at semaphore PC");
    f.put32(sp + 8, args[2]);
    blocked(w.m, {mutex_guest::rules[0].pc, 6, Site::whole_instruction}, semaphore_create,
            "semaphore accepted mutex site");
    w.m.environment.input.thread_id = 0;
    blocked(w.m, label, semaphore_create, "missing current thread");
    w.m.environment.input.thread_id = 73;
    must_issue_once(w.m);
}
void four_words_not_three() {
    World w;
    point(w.m, high - 12);
    Frame f(w.m, w.m.environment, label);
    try { semaphore_create(w.m, f); check(false, "three-word frame issued"); }
    catch (const Fault& e) {
        check(e.pc == rule.pc && e.reason == Stop::bad_call && e.call == CallStatus::stack_bounds && !f.has_result(),
              "fourth argument not bounded before reading");
    }
    point(w.m, sp);
    must_issue_once(w.m);
}
} // namespace

int main() { literal_guards(); four_words_not_three(); }
