#include "program.hpp"
#include <cstdio>

using namespace whole;

static Transfer step_fixture(Client& machine, u32 pc) {
    if (pc != 0x1100) return stop(pc, "dispatch", "unaligned");
    Step s(machine, pc, 2);
    s.put(0, 4, 11);
    s.retire();
    return branch(0x1100, 0x1102, 0x1104, true);
}

static Transfer denied_fixture(Client&, u32 pc) {
    return stop(pc, "CALLIND", "offline boundary");
}

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); return 1; } } while (false)

int main() {
    constexpr Block blocks[] = {{0x1100, 0x1102, 0x1100, step_fixture},
                                {0x1102, 0x1104, 0x1100, denied_fixture},
                                {0x1108, 0x110a, 0, step_fixture}};
    const Program image{0x1100, blocks, {}};
    Client state(image.calls, 0x1000, 0x2000, 0x3000, 0x5000, 10);
    initialize_thread(state, 0x3000, 0x5000, image.entry);
    constexpr CallEdge frames[] = {
        {0x1100, 0x1200, 0x1105, FrameAction::open, 16, 0x1220, 0x1120},
        {0x1120, 0x1300, 0x1125, FrameAction::close, 16, 0x1310, 0x1100},
    };
    CallPolicy<2> pairs(0x1000, 0x2000, 0x3000, 0x5000, 10, frames);
    CHECK(pairs.call(CallKind::direct, 0x1120, 0x1300, 0x1125, 0x4fcc).status == CallStatus::return_mismatch);
    CHECK(pairs.call(CallKind::direct, 0x1100, 0x1200, 0x1105, 0x4ff8).esp == 0x4ff4);
    CHECK(pairs.ret(0x1105, 0x4ff4, 0, 0x1220).status == CallStatus::return_mismatch);
    CHECK(pairs.ret(0x1105, 0x4fc8, 0, 0x1221).status == CallStatus::return_mismatch);
    CHECK(pairs.ret(0x1104, 0x4fc8, 0, 0x1220).status == CallStatus::return_mismatch);
    CHECK(pairs.ret(0x1105, 0x4fc8, 0, 0x1220).esp == 0x4fcc);
    CHECK(pairs.call(CallKind::direct, 0x1120, 0x1300, 0x1125, 0x4fc8).status == CallStatus::stack_bounds);
    CHECK(pairs.call(CallKind::direct, 0x1120, 0x1300, 0x1125, 0x4fcc).status == CallStatus::ok);
    CHECK(pairs.ret(0x1125, 0x4ffc, 0, 0x1310).esp == 0x5000);
    CHECK(pairs.depth() == 0 && pairs.remaining() == 6);
    Step initial(state, image.entry, 1);
    CHECK(initial.reg(esp, 4) == 0x5000 && initial.load(exception_list_address, 4) == 0xffffffff);
    CHECK(initial.load(exception_list_address + tib_self, 4) == exception_list_address);
    CHECK(initial.load(exception_list_address + tib_stack_base, 4) == 0x5000);
    CHECK(initial.load(exception_list_address + tib_stack_limit, 4) == 0x3000);
    CHECK(state.x87.initialized() && state.x87.snapshot().occupied == 0);
    CHECK(state.mxcsr == 0x1f80u);
    CHECK(initial.flag(0x20a) == 0);
    CHECK(state.flag_profile && state.flag_profile->id_writable && !state.flag_profile->iopl);
    CHECK(initial.flag(0x209) == 1 && initial.flag(0x214) == 0 && !state.regs.known.defined(0x204));
    try {
        load_command_cell(state, image.entry);
        return 1;
    } catch (const Blocked& missing) {
        CHECK(missing.site == image.entry && state.remaining == 10);
    }
    initial.store(exception_list_address, 4, 0x4ff0);
    initial.retire();
    CHECK(Step(state, image.entry, 1).load(exception_list_address, 4) == 0x4ff0);
    state.remaining = 10;
    Transfer pc = dispatch(image, state, {image.entry, image.entry});
    CHECK(pc.owner == image.entry && pc.pc == 0x1102 && state.remaining == 9);
    for (Transfer invalid : {pc, Transfer{0x1100, 0x1101}, Transfer{0, 0x1108}, Transfer{0x1100, 0x1105},
                             Transfer{0x1101, 0x1100}, Transfer{0x1100, 0x10ff}}) {
        try {
            dispatch(image, state, invalid);
            return 1;
        } catch (const Blocked& b) {
            CHECK(b.site == invalid.pc && state.regs.gpr[0] == 11 && state.remaining == 9);
        }
    }
    CHECK(branch(9, 11, 13, false).pc == 13);
    constexpr CallEdge ordered[] = {{0x1100, 0x1200, 0x1105}, {0x1100, 0x1300, 0x1105}, {0x1800, 0x1900, 0x1805}};
    constexpr CallEdge unsorted[] = {ordered[2], ordered[0], ordered[1]};
    for (const auto* list : {ordered, unsorted}) {
        CallPolicy<2> policy(0x1000, 0x2000, 0x3000, 0x5000, 10, {list, 3});
        CHECK(policy.call(CallKind::direct, 0x1100, 0x1900, 0x1105, 0x4000).status == CallStatus::unknown);
        CHECK(policy.call(CallKind::direct, 0x1100, 0x1300, 0x1105, 0x4000).status == CallStatus::ok);
        CHECK(policy.call(CallKind::direct, 0x1800, 0x1900, 0x1805, 0x3ffc).status == CallStatus::ok);
    }
    try {
        call(state, 0x1100, 0x1100, 0x1800, 0x1105);
        return 1;
    } catch (const Fault& f) {
        CHECK(f.reason == Stop::bad_call && state.remaining == 9 && state.policy.depth() == 0);
    }
    return 0;
}
