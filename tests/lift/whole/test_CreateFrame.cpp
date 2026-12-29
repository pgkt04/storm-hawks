// Direct value-boundary tests. Only the permit's metadata labels are real;
// no generated owner, original instruction, sampler or module is linked.
#include "mutex_create.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
using namespace whole;
constexpr auto permit = mutex_guest::rules[0];
constexpr Site label{permit.pc, 6, Site::whole_instruction};
constexpr Site setup{0x1570, 1, Site::whole_instruction};
constexpr u32 page = GuestMemory::page_size, low = 0x18000, high = low + page, sp = low + 0x258;
constexpr std::array edges{CallEdge{0x1100, 0x1300, 0x1105}};

void check(bool ok, const char* why) {
    if (!ok) { std::fprintf(stderr, "CreateFrame: %s\n", why); std::abort(); }
}

void point(Client& m, u32 value) {
    std::memcpy(m.regs.gpr.data() + esp, &value, sizeof(value));
    m.regs.gpr_known |= u32{15} << esp;
}

struct World {
    Client m{edges, 0x1000, 0x2000, low, high, 64};
    explicit World(u32 first = 0) {
        using R = GuestMemory::Rights;
        check(m.ram.map_page(setup, low, R::read_write, {}, first, page) == Status::ok, "map stack");
        check(m.ram.map_page(setup, permit.cell / page * page, R::read_write) == Status::ok, "map data");
        m.stack = {low, high};
        point(m, sp);
        m.environment.input.thread_id = 47;
        m.mutexes.emplace(m.ram);
        check(m.mutexes->ready(m.ram), "construct private issuer");
    }
};

void blocked(Client& m, Frame& f, const char* why) {
    try { mutex_create(m, f); }
    catch (const Blocked& b) { check(b.site == f.site.va, why); return; }
    check(false, why);
}

void faults(Client& m, Frame& f, Stop reason, const char* why, Status memory = Status::ok) {
    try { mutex_create(m, f); }
    catch (const Fault& e) {
        check(e.pc == f.site.va && e.reason == reason && e.memory == memory, why);
        check(reason != Stop::bad_call || e.call == CallStatus::stack_bounds, why);
        check(!f.has_result() && !f.has_high_result(), "fault produced a result");
        return;
    }
    check(false, why);
}

// A fresh attempt after reverting the bad input must still be the *first*
// issue. No save is performed: a returned value is not a witnessed cell.
void first_and_only(Client& m) {
    // Deliberately undefined EAX/ECX/EDX. Only the parent defines EAX and
    // adjusts ESP on retirement; the value boundary must not read any of them.
    m.regs.gpr_known &= ~u32{0xfff};
    const auto bytes = m.regs.gpr;
    const auto known = m.regs.gpr_known;
    const auto remaining = m.remaining;
    Frame f(m, m.environment, label);
    mutex_create(m, f);
    check(f.has_result() && !f.has_high_result(), "one dword result");
    const auto word = f.result();
    check(word >= anon_mutex::WordSpace::band_begin && word < anon_mutex::WordSpace::band_end && word % 4 == 0,
          "issued word outside guest namespace");
    check(bytes == m.regs.gpr && known == m.regs.gpr_known && remaining == m.remaining, "body retired the frame");
    check(f.get32(permit.cell) == 0, "body synthesized the later save");
    check(!m.mutexes->witnessed(m.ram, m.environment.input.thread_id, permit.pc, permit.save, permit.cell),
          "issuing a result witnessed it prematurely");
    Frame replay(m, m.environment, label);
    blocked(m, replay, "replayed an unwitnessed issue");
    check(!replay.has_result(), "replay leaked a result");
}

void frame_identity() {
    World a, b;
    auto& m = a.m;
    Frame foreign_ram(b.m, m.environment, label);
    blocked(m, foreign_ram, "foreign RAM with local environment");
    Frame foreign_env(m, b.m.environment, label);
    blocked(m, foreign_env, "equal-valued foreign environment");
    for (const auto site : {Site{permit.pc, 5, Site::whole_instruction}, Site{permit.pc, 6, 0}}) {
        Frame malformed(m, m.environment, site);
        blocked(m, malformed, "accepted instruction fragment or wrong call width");
    }
    Frame dirty(m, m.environment, label);
    dirty.set_result_pair(71, 89);
    blocked(m, dirty, "overwrote a staged result");
    check(dirty.result() == 71 && dirty.high_result() == 89, "mutated a refused result");
    first_and_only(m);
}

void live_stack_pointer() {
    World w;
    auto& m = w.m;
    Frame f(m, m.environment, label);
    point(m, sp + 16); // Both frames are mapped, aligned and contain three zero words.
    blocked(m, f, "reused stale ESP");
    point(m, sp);
    m.regs.gpr_known &= ~(u32{1} << (esp + 3));
    faults(m, f, Stop::undefined_gpr, "accepted partially undefined live ESP");
    point(m, sp);
    m.remaining = 0;
    faults(m, f, Stop::exhausted, "accepted exhausted machine behind a captured frame");
    m.remaining = 1;
    m.stack.end = command_page + page; // policy still fits: loader bounds do not.
    faults(m, f, Stop::bad_call, "ignored loader stack ceiling");
    m.stack.end = high;
    first_and_only(m);
}

void shadow_and_detached_hold() {
    World w;
    auto& m = w.m;
    Frame f(m, m.environment, label);
    const auto& e = edges.front();
    const auto enter = [&](u32 caller_sp) {
        const auto r = m.policy.call(CallKind::direct, e.site, e.target, e.resume, caller_sp);
        check(r.status == CallStatus::ok, "install invented policy record");
        return r.esp;
    };
    const auto short_slot = enter(sp + 12); // slot at sp+8 protects third word.
    faults(m, f, Stop::bad_call, "argument crossed shadow ceiling");
    check(m.policy.ret(e.resume, short_slot).status == CallStatus::ok, "remove short shadow record");
    const auto slot = enter(sp + 40);
    const auto held = m.policy.hold_return();
    check(held.depth() && !m.init_frame.depth() && !m.init && m.policy.fits_service(sp, 12), "isolated live hold");
    blocked(m, f, "lost client receipt hid an active policy hold");
    check(m.policy.ret(e.resume, slot, 0, 0, held).status == CallStatus::ok, "release matching hold");
    first_and_only(m);
}

void preflight_before_issue() {
    World w(sp - low); // first 3 argument words readable; pending return slot denied.
    auto& m = w.m;
    Frame f(m, m.environment, label);
    faults(m, f, Stop::memory, "unchecked pending return slot", GuestMemory::denied);
    const auto fault = m.ram.last_fault();
    check(fault && fault->access == GuestMemory::Access::store && fault->address == sp - 4 && fault->size == 4,
          "did not diagnose the pending store");
    point(m, sp + 4);
    Frame shifted(m, m.environment, label);
    check(m.ram.store_partial(setup, sp + 12, {}, 4) == Status::ok, "undefine last argument");
    faults(m, shifted, Stop::memory, "undefined trailing argument accepted", GuestMemory::uninitialized);
    check(m.ram.store(setup, sp + 12, u32{}) == Status::ok, "restore last argument");
    first_and_only(m);
}
} // namespace

int main() {
    frame_identity();
    live_stack_pointer();
    shadow_and_detached_hold();
    preflight_before_issue();
    std::puts("CreateFrame: ok");
}
