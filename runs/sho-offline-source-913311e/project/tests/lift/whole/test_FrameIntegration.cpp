// Link only whole/program.cpp. No generated block, image, import, DLL or guest code.
#include "program.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <span>
#include <type_traits>

namespace {
using namespace whole;
constexpr Site setup{0, 0, Site::whole_instruction};
constexpr u32 lo = 0x10000, hi = 0x11000, h = 0x10e00; // post-CALL shared slot
constexpr u32 start = 0x694ce9, site = 0x694d78, helper = 0x695734, resume = 0x694d7d;
constexpr u32 cb1 = 0x694ec8, ret1 = 0x694fa9, cb2 = 0x6958aa, ret2 = 0x6958b6;
constexpr u32 begin = 0x8a68d4, end = 0x8a68e0, sentinel = 0xd0decafe;
constexpr u32 root = 0x410000;
constexpr CallEdge parent{0x410010, start, 0x410015};
constexpr CallEdge init{site, helper, resume};
// An ordinary nested call happens to target the other callback. Its RET site
// therefore looks exactly like a callback event but belongs to a different frame.
constexpr CallEdge nested{cb1 + 8, cb2, cb1 + 13};
constexpr CallEdge opening{0x412010, 0x413000, 0x412015, FrameAction::open, 16, 0x413020, 0x412040};
constexpr CallEdge closing{0x412040, 0x414000, 0x412045, FrameAction::close, 16, 0x414020, 0x412010};
constexpr std::array edges{parent, init, nested, opening, closing};

#define REQUIRE(expr) do { if (!(expr)) { std::fprintf(stderr, "%d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

void transfer(Transfer t, u32 owner, u32 pc) {
    REQUIRE(t.owner == owner && t.pc == pc);
}

template<class F> void blocked(u32 pc, F action) {
    try { action(); } catch (const Blocked& b) { REQUIRE(b.site == pc); return; }
    REQUIRE(false);
}
template<class F> void fault(u32 pc, Stop reason, CallStatus code, F action) {
    try { action(); } catch (const Fault& f) { REQUIRE(f.pc == pc && f.reason == reason && f.call == code); return; }
    REQUIRE(false);
}

// A Walk borrows RAM. Relocating an active Client cannot relocate that borrow.
static_assert(!std::is_move_constructible_v<Client> && !std::is_move_assignable_v<Client>);

struct State final : Client {
    explicit State(Word budget = 64, std::span<const CallEdge> allowed = edges)
        : Client(allowed, 0x400000, 0x700000, lo, hi, budget) {
        stack = {lo, hi};
        REQUIRE(ram.map_page(setup, lo, GuestMemory::Rights::read_write) == Status::ok);
        // Intentionally writable only in this synthetic test, to check live re-reads.
        REQUIRE(ram.map_page(setup, begin & ~(GuestMemory::page_size - 1), GuestMemory::Rights::read_write) == Status::ok);
        put(begin, 0); put(begin + 4, cb1); put(begin + 8, cb2);
        for (unsigned off = 0; off < regs.gpr.size(); off += 4) reg(off, 0x11001100u + off);
        put(h - 4, sentinel); put(h, sentinel); args(h + 4);
    }
    void put(u32 address, u32 value) { REQUIRE(ram.store(setup, address, value) == Status::ok); }
    u32 get(u32 address) {
        u32 value = 0;
        REQUIRE(ram.load(setup, address, value) == Status::ok);
        return value;
    }
    void reg(unsigned off, u32 value) {
        regs.gpr_known |= u32{0xf} << off; // synthetic independent dword definition
        for (unsigned i = 0; i < 4; ++i) regs.gpr[off + i] = u8(value >> (8 * i));
    }
    u32 reg(unsigned off) const {
        u32 value = 0;
        for (unsigned i = 0; i < 4; ++i) value |= u32(regs.gpr[off + i]) << (8 * i);
        return value;
    }
    void args(u32 sp) { reg(esp, sp); put(sp, begin); put(sp + 4, end); }
    void enter() { transfer(initialize_c(*this, start, site, helper, resume), cb1, cb1); }
    void push(u32 owner, const CallEdge& e) {
        transfer(call(*this, owner, u32(e.site), u32(e.target), u32(e.resume)), u32(e.target), u32(e.target));
    }
};

void nested_lifo() {
    State m;
    m.reg(esp, h + 16);
    m.push(root, parent); // original caller slot H+12
    m.args(h + 4);        // exact fit up to, not including, the enclosing return slot
    m.enter();
    REQUIRE(m.policy.depth() == 2 && m.reg(esp) == h && m.get(h) == resume);
    REQUIRE(m.get(h + 12) == parent.resume && m.get(h - 4) == sentinel);
    m.push(cb1, nested);
    REQUIRE(m.policy.depth() == 3 && m.reg(esp) == h - 4 && m.get(h - 4) == nested.resume);
    m.reg(0, 0x80000000u);
    transfer(ret(m, ret2, 1, 0), cb1, u32(nested.resume)); // NOT helper return nor second callback completion
    REQUIRE(m.policy.depth() == 2 && m.reg(esp) == h && m.get(h) == resume);
    m.reg(0, 0);
    transfer(ret(m, ret1, 1, 0), cb2, cb2);
    REQUIRE(m.policy.depth() == 2 && m.reg(esp) == h && m.remaining == 59 && m.policy.remaining() == 60);
    REQUIRE(m.get(h - 4) == nested.resume && m.get(h) == resume && m.get(h + 4) == begin && m.get(h + 8) == end);
    m.reg(0, 0x80010000u);
    transfer(ret(m, ret2, 1, 0), start, resume);
    REQUIRE(m.reg(0) == 0x80010000u && m.reg(esp) == h + 4 && m.policy.depth() == 1);
    REQUIRE(m.remaining == 58 && m.policy.remaining() == 59 && m.get(h + 12) == parent.resume);
    m.reg(esp, h + 12); // synthetic caller discards its own two argument words
    transfer(ret(m, 0x411800, 1, 0), root, u32(parent.resume));
    REQUIRE(m.policy.depth() == 0 && m.reg(esp) == h + 16);
}

void foreign_and_spent_receipts() {
    State a, b;
    a.enter(); b.enter(); // identical words, counters, slots, depth and owners, distinct machines
    auto first = a.init_frame;
    for (auto receipt : {decltype(first){}, b.init_frame}) {
        fault(ret1, Stop::bad_return, CallStatus::return_mismatch, [&] { Step(a, ret1, 1).ret(0, receipt); });
        REQUIRE(a.policy.depth() == 1 && a.remaining == 63 && a.reg(esp) == h);
    }
    a.reg(0, 0x80000000u); // full first error, no second callback
    transfer(ret(a, ret1, 1, 0), start, resume);
    REQUIRE(a.reg(0) == 0x80000000u && a.reg(esp) == h + 4 && a.policy.depth() == 0);
    fault(ret1, Stop::bad_return, CallStatus::empty_shadow, [&] { ret(a, ret1, 1, 0); });
    a.enter(); // new CALL, not a replay of the old activation; same numerical slot
    fault(ret1, Stop::bad_return, CallStatus::return_mismatch, [&] { Step(a, ret1, 1).ret(0, first); });
    REQUIRE(a.remaining == 61 && a.reg(esp) == h && a.policy.depth() == 1);
    a.reg(0, 1); transfer(ret(a, ret1, 1, 0), start, resume);
    b.reg(0, 0); transfer(ret(b, ret1, 1, 0), cb2, cb2);
    b.reg(0, 0);
    transfer(ret(b, ret2, 1, 0), start, resume);
}

void entry_gates() {
    State m;
    for (const auto req : {std::array<u32,4>{0, site, helper, resume}, {start, site + 1, helper, resume},
                           {start, site, 0x69572e, resume}, {start, site, helper, 0x694da6},
                           {start, 0x694da1, 0x69572e, 0x694da6}}) {
        blocked(req[1], [&] { initialize_c(m, req[0], req[1], req[2], req[3]); });
        REQUIRE(m.policy.depth() == 0 && m.reg(esp) == h + 4 && m.get(h) == sentinel && m.remaining == 64);
    }
    State no_edge(64, {});
    fault(site, Stop::bad_call, CallStatus::unknown, [&] { no_edge.enter(); });
    REQUIRE(no_edge.policy.depth() == 0 && no_edge.reg(esp) == h + 4 && no_edge.get(h) == sentinel);
    m.enter();
    blocked(site, [&] { m.enter(); }); // an active walk cannot begin a second CALL
    REQUIRE(m.policy.depth() == 1 && m.reg(esp) == h && m.remaining == 63 && m.get(h - 4) == sentinel);
}

// Separate pages isolate the pending return slot's write/read rights from the
// two readable arguments and the valid table. No callback body is entered.
void return_slot_rights() {
    using Rights = GuestMemory::Rights;
    constexpr u32 sp = hi, slot = hi - 4;
    for (auto rights : {Rights::read, Rights::write}) {
        Client m(edges, 0x400000, 0x700000, lo, hi + GuestMemory::page_size, 10);
        m.stack = {lo, hi + GuestMemory::page_size};
        REQUIRE(m.ram.map_page(setup, lo, rights) == Status::ok);
        REQUIRE(m.ram.map_page(setup, hi, Rights::read_write) == Status::ok);
        REQUIRE(m.ram.map_page(setup, begin & ~(GuestMemory::page_size - 1), Rights::read_write) == Status::ok);
        REQUIRE(m.ram.store(setup, sp, begin) == Status::ok);
        REQUIRE(m.ram.store(setup, sp + 4, end) == Status::ok);
        REQUIRE(m.ram.store(setup, begin + 4, cb1) == Status::ok);
        REQUIRE(m.ram.store(setup, begin + 8, cb2) == Status::ok);
        for (unsigned i = 0; i < 4; ++i) m.regs.gpr[esp + i] = u8(sp >> (8 * i));
        auto enter = [&] { initialize_c(m, start, site, helper, resume); };
        if (rights == Rights::read) {
            fault(site, Stop::memory, CallStatus::unknown, enter);
            REQUIRE(m.policy.depth() == 0 && m.remaining == 10); // denied push, no retirement
        } else {
            blocked(site, enter); // real PUSH succeeds, but the observer cannot read it
            REQUIRE(m.policy.depth() == 1 && m.remaining == 9);
        }
        const auto denied = m.ram.last_fault();
        REQUIRE(denied && denied->address == slot && denied->status == GuestMemory::denied);
        REQUIRE(denied->access == (rights == Rights::read ? GuestMemory::Access::store : GuestMemory::Access::load));
    }
}

void begin_refusal_retains_the_retired_call() {
    State m;
    m.put(begin + 8, 0); // bad suffix, even before callback one
    blocked(site, [&] { m.enter(); });
    REQUIRE(m.policy.depth() == 1 && m.reg(esp) == h && m.get(h) == resume && m.remaining == 63);
    m.put(begin + 8, cb2);
    blocked(ret1, [&] { ret(m, ret1, 1, 0); });
    blocked(site, [&] { m.enter(); });
    fault(ret1, Stop::bad_return, CallStatus::return_mismatch, [&] { Step(m, ret1, 1).ret(0); });
    REQUIRE(m.policy.depth() == 1 && m.remaining == 63 && m.policy.remaining() == 63);
}

void callback_rejections() {
    enum Damage { word, slot, argument, suffix, saved_reg, owner, phase, length, cleanup };
    for (auto damage : {word, slot, argument, suffix, saved_reg, owner, phase, length, cleanup}) {
        State m;
        m.enter();
        m.reg(0, 0x80000000u); // cannot hide a corrupted suffix behind early failure
        u32 pc = ret1;
        u8 size = 1;
        unsigned pop = 0;
        switch (damage) {
        case word: m.put(h, resume ^ 1u); break;
        case slot: m.put(h - 16, resume); m.put(h - 12, begin); m.put(h - 8, end); m.reg(esp, h - 16); break;
        case argument: m.put(h + 4, end); break;
        case suffix: m.put(begin + 8, cb1); break;
        case saved_reg: m.reg(28, m.reg(28) ^ 1u); break;
        case owner: m.callers[0] = cb1; break; // hostile host fixture, not guest-writable RAM
        case phase: pc = ret2; break;
        case length: size = 3; break;
        case cleanup: pop = 4; break;
        }
        const auto regs = m.regs.gpr;
        blocked(pc, [&] { ret(m, pc, size, pop); });
        REQUIRE(m.policy.depth() == 1 && m.remaining == 63 && m.policy.remaining() == 63 && m.regs.gpr == regs);
        // Repairing guest words, registers or caller bookkeeping cannot revive the refused walk.
        m.put(h, resume); m.put(h + 4, begin); m.put(begin + 8, cb2);
        m.reg(28, 0x1100111cu); m.reg(esp, h); m.callers[0] = start;
        blocked(ret1, [&] { ret(m, ret1, 1, 0); });
    }
}

void late_mutation() {
    State m; m.enter(); m.reg(0, 0);
    transfer(ret(m, ret1, 1, 0), cb2, cb2);
    m.reg(0, 0);
    m.put(begin + 4, 0); // visited prefix changed between the two callbacks
    blocked(ret2, [&] { ret(m, ret2, 1, 0); });
    REQUIRE(m.reg(esp) == h && m.get(h) == resume && m.policy.depth() == 1 && m.remaining == 62);
    m.put(begin + 4, cb1);
    blocked(ret2, [&] { ret(m, ret2, 1, 0); });
}

void bad_nested_ret_spends_observation() {
    State m; m.enter(); m.push(cb1, nested);
    m.put(h - 8, u32(nested.resume)); m.reg(esp, h - 8); // duplicate guest word, wrong shadow slot
    fault(ret2, Stop::bad_return, CallStatus::return_mismatch, [&] { ret(m, ret2, 1, 0); });
    REQUIRE(m.policy.depth() == 2 && m.reg(esp) == h - 8 && m.remaining == 62);
    m.reg(esp, h - 4);
    blocked(ret2, [&] { ret(m, ret2, 1, 0); });
    REQUIRE(m.policy.depth() == 2 && m.reg(esp) == h - 4 && m.get(h) == resume);
}

// Synthetic frame helpers: produce ONLY the return word/ESP observation at the
// ordinary adapter boundary. No helper body and no exception dispatch.
void open_pair(State& m, u32 enclosing, u32 owner) {
    m.reg(esp, enclosing - 8); m.push(owner, opening);
    REQUIRE(m.reg(esp) == enclosing - 12);
    m.put(enclosing - 56, u32(opening.resume)); m.reg(esp, enclosing - 56);
    transfer(ret(m, u32(opening.return_site), 1, 0), owner, u32(opening.resume));
    REQUIRE(m.reg(esp) == enclosing - 52);
}

void live_pair_and_ceiling() {
    for (bool balanced : {false, true}) {
        State m; m.enter(); open_pair(m, h, cb1);
        REQUIRE(m.policy.depth() == 1 && m.get(h) == resume);
        m.reg(0, 0);
        if (!balanced) {
            m.reg(esp, h); // looks like a valid callback return except for a still-open SEH frame
            blocked(ret1, [&] { ret(m, ret1, 1, 0); });
            REQUIRE(m.policy.depth() == 1 && m.remaining == 61 && m.reg(esp) == h);
            continue;
        }
        m.push(cb1, closing);
        REQUIRE(m.reg(esp) == h - 56);
        m.put(h - 4, u32(closing.resume)); m.reg(esp, h - 4);
        transfer(ret(m, u32(closing.return_site), 1, 0), cb1, u32(closing.resume));
        REQUIRE(m.reg(esp) == h && m.policy.depth() == 1);
        transfer(ret(m, ret1, 1, 0), cb2, cb2);
        m.reg(0, 0);
        transfer(ret(m, ret2, 1, 0), start, resume);
    }
    // Both arguments are globally mapped and correct. The second crosses into
    // the enclosing root SEH frame; a one-word or global-stack check is insufficient.
    State m; open_pair(m, hi, root);
    m.args(hi - 56); // top of usable body is hi-52
    const auto prior = m.get(hi - 60);
    fault(site, Stop::bad_call, CallStatus::stack_bounds, [&] { m.enter(); });
    REQUIRE(m.policy.depth() == 0 && m.remaining == 62 && m.get(hi - 60) == prior && m.reg(esp) == hi - 56);
}

void volatile_observations() {
    State pre;
    Step unknown(pre, site, 1);
    unknown.invalidate_volatile();
    unknown.retire();
    pre.enter(); // A callback result is not an input to the helper entry.
    REQUIRE(pre.remaining == 62 && pre.init && pre.policy.depth() == 1 && pre.get(h) == resume);

    State missing;
    missing.enter();
    fault(ret1, Stop::undefined_gpr, CallStatus::unknown, [&] { ret(missing, ret1, 1, 0); });
    REQUIRE(missing.remaining == 63 && missing.policy.depth() == 1 && missing.get(h) == resume);
    missing.reg(0, 0);
    blocked(ret1, [&] { ret(missing, ret1, 1, 0); }); // cannot revive a spent observation

    State m;
    const auto clobbered = [&](unsigned off) {
        fault(site, Stop::undefined_gpr, CallStatus::unknown, [&] { (void)Step(m, site, 1).reg(off, 4); });
    };
    m.enter();
    for (unsigned off : {0u, 4u, 8u}) clobbered(off);
    m.reg(0, 0); m.reg(4, 1); m.reg(8, 2);
    transfer(ret(m, ret1, 1, 0), cb2, cb2);
    for (unsigned off : {0u, 4u, 8u}) clobbered(off);
    m.reg(0, 0x80010000u); m.reg(4, 1); m.reg(8, 2);
    transfer(ret(m, ret2, 1, 0), start, resume);
    clobbered(4); clobbered(8);
    REQUIRE(Step(m, site, 1).reg(0, 4) == 0x80010000u);
    REQUIRE(m.remaining == 61 && m.policy.depth() == 0 && !m.init);
}

void budgets_and_final_retirement() {
    State last(1); last.enter();
    REQUIRE(last.remaining == 0 && last.policy.depth() == 1 && last.reg(esp) == h && last.get(h) == resume);
    fault(ret1, Stop::exhausted, CallStatus::unknown, [&] { ret(last, ret1, 1, 0); });
    // Independent synthetic instruction / structural limits. A successful ABI
    // observation does not commit a helper return if the shadow RET itself fails.
    State structural(1); structural.remaining = 4; structural.enter(); structural.reg(0, 1);
    fault(ret1, Stop::bad_return, CallStatus::budget_exhausted, [&] { ret(structural, ret1, 1, 0); });
    REQUIRE(structural.remaining == 3 && structural.reg(esp) == h && structural.policy.depth() == 1);
    blocked(ret1, [&] { ret(structural, ret1, 1, 0); });
}
} // namespace

int main() {
    volatile_observations();
    nested_lifo();
    foreign_and_spent_receipts();
    entry_gates();
    return_slot_rights();
    begin_refusal_retains_the_retired_call();
    callback_rejections();
    late_mutation();
    bad_nested_ret_spends_observation();
    live_pair_and_ceiling();
    budgets_and_final_retirement();
}
