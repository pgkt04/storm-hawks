#include "integer/call_policy.hpp"
#include "whole/init_order.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <span>

namespace {
using namespace pcode::integer;
using enum CallStatus;
using Order = whole::InitOrder;
using Phase = Order::Phase;
using Error = Order::Error;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "%d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

// Synthetic, immutable edges. Both pairs use the SAME helpers and local size.
// Thus the helper address, size and RET site alone cannot identify the owner.
constexpr CallEdge enter{0x1010, 0x1100, 0x1015};
constexpr CallEdge open_a {0x1108, 0x1800, 0x110d, FrameAction::open,  24, 0x1840, 0x1120};
constexpr CallEdge close_a{0x1120, 0x1900, 0x1125, FrameAction::close, 24, 0x1910, 0x1108};
constexpr CallEdge open_b {0x1208, 0x1800, 0x120d, FrameAction::open,  24, 0x1840, 0x1220};
constexpr CallEdge close_b{0x1220, 0x1900, 0x1225, FrameAction::close, 24, 0x1910, 0x1208};
constexpr std::array edges{enter, open_a, close_a, open_b, close_b};
using Policy = CallPolicy<3>;

CallResult push(Policy& policy, const CallEdge& edge, Word esp) {
    return policy.call(CallKind::direct, edge.site, edge.target, edge.resume, esp);
}

void expect(CallResult r, CallStatus status, Word pc = 0, Word esp = 0) {
    CHECK(r.status == status && r.pc == pc && r.esp == esp);
}

void nested_pairs() {
    Policy p(0x1000, 0x2000, 0x7000, 0x8000, 12, edges);
    expect(push(p, enter, 0x7f04), ok, enter.target, 0x7f00);
    expect(push(p, open_a, 0x7ef8), ok, open_a.target, 0x7ef4);
    expect(p.ret(open_a.resume, 0x7ec0, 0, open_a.return_site), ok, open_a.resume, 0x7ec4);
    // An ordinary RET with a perfect return word and ESP cannot implicitly close A.
    expect(p.ret(enter.resume, 0x7f00), return_mismatch);
    expect(push(p, enter, 0x7ec4), ok, enter.target, 0x7ec0);
    // At the child's depth even the parent's partner and balanced geometry don't count.
    expect(push(p, close_a, 0x7e84), return_mismatch);
    expect(push(p, open_b, 0x7eb8), ok, open_b.target, 0x7eb4);
    expect(push(p, enter, 0x7e80), depth_limit);
    expect(p.ret(open_b.resume, 0x7ec0, 0, open_b.return_site), return_mismatch);
    expect(p.ret(open_b.resume, 0x7e80, 0, open_b.return_site), ok, open_b.resume, 0x7e84);
    expect(push(p, close_a, 0x7e84), return_mismatch);
    expect(p.ret(enter.resume, 0x7ec0), return_mismatch);
    expect(push(p, close_b, 0x7e84), ok, close_b.target, 0x7e80);
    expect(p.ret(close_b.resume, 0x7efc, 0, close_b.return_site), return_mismatch);
    expect(p.ret(close_b.resume, 0x7ebc, 0, close_b.return_site), ok, close_b.resume, 0x7ec0);
    // Identical ordinary continuation; only the slot distinguishes these two frames.
    expect(p.ret(enter.resume, 0x7f00), return_mismatch);
    expect(p.ret(enter.resume, 0x7ec0), ok, enter.resume, 0x7ec4);
    expect(p.ret(enter.resume, 0x7f00), return_mismatch);
    expect(push(p, close_b, 0x7ec4), return_mismatch);
    expect(push(p, close_a, 0x7ec4), ok, close_a.target, 0x7ec0);
    // Starting the proper close cannot force an early ordinary return. The
    // close RET must commit before the original caller becomes the top frame.
    expect(p.ret(enter.resume, 0x7f00), return_mismatch);
    expect(p.ret(enter.resume, 0x7efc, 0, close_a.return_site), return_mismatch);
    CHECK(p.depth() == 2 && p.remaining() == 2);
    expect(p.ret(close_a.resume, 0x7efc, 0, close_a.return_site), ok, close_a.resume, 0x7f00);
    expect(p.ret(enter.resume, 0x7f00), ok, enter.resume, 0x7f04);
    CHECK(p.depth() == 0 && p.remaining() == 0);
}

void root_pair() {
    Policy p(0x1000, 0x2000, 0x7000, 0x8000, 5, edges);
    expect(push(p, close_a, 0x7fc4), return_mismatch);
    expect(push(p, open_a, 0x7ff8), ok, open_a.target, 0x7ff4);
    CHECK(p.fits_service(0x7fbc, 4) && !p.fits_service(0x7fbc, 8));
    // CALL alone must not arm a partner. Only the exact RET can commit the open.
    expect(push(p, close_a, 0x7f84), return_mismatch);
    expect(p.ret(open_a.resume, 0x7ff4, 0, open_a.return_site), return_mismatch);
    expect(p.ret(open_b.resume, 0x7fc0, 0, open_a.return_site), return_mismatch);
    expect(p.ret(open_a.resume, 0x7fc0, 0, close_a.return_site), return_mismatch);
    expect(p.ret(open_a.resume, 0x7fc0, 4, open_a.return_site), return_mismatch);
    CHECK(p.depth() == 1 && p.remaining() == 4);
    expect(p.ret(open_a.resume, 0x7fc0, 0, open_a.return_site), ok, open_a.resume, 0x7fc4);
    CHECK(p.depth() == 0); // No shadow CALL outstanding, but A is still live.
    expect(p.ret(open_a.resume, 0x7fc0), empty_shadow);
    expect(push(p, open_b, 0x7ff8), stack_bounds);
    expect(push(p, open_b, 0x7fc4), return_mismatch);
    expect(push(p, close_a, 0x7fc0), stack_bounds);
    expect(push(p, close_a, 0x7fc8), stack_bounds);
    expect(push(p, close_a, 0x7fc4), ok, close_a.target, 0x7fc0);
    // The close reuses the old open RET slot for its push, not its RET.
    expect(p.ret(close_a.resume, 0x7fc0, 0, close_a.return_site), return_mismatch);
    expect(p.ret(open_a.resume, 0x7ffc, 0, close_a.return_site), return_mismatch);
    expect(p.ret(close_a.resume, 0x7ffc, 0, close_a.return_site + 1), return_mismatch);
    expect(p.ret(close_a.resume, 0x7ffc, 4, close_a.return_site), return_mismatch);
    CHECK(p.depth() == 1 && p.remaining() == 2);
    expect(p.ret(close_a.resume, 0x7ffc, 0, close_a.return_site), ok, close_a.resume, 0x8000);
    expect(push(p, close_a, 0x7fc4), return_mismatch);
    expect(p.ret(close_a.resume, 0x7ffc), empty_shadow);
    CHECK(p.depth() == 0 && p.remaining() == 1);
}

void broken_pair(CallEdge opening, CallEdge closing, Word balanced_esp) {
    // Deliberately inconsistent table metadata, fixed for the policy's entire lifetime.
    const std::array rules{opening, closing};
    Policy p(0x1000, 0x2000, 0x7000, 0x8000, 4, rules);
    expect(push(p, opening, 0x7ff8), ok, opening.target, 0x7ff4);
    expect(p.ret(opening.resume, 0x7fc0, 0, opening.return_site), ok, opening.resume, 0x7fc4);
    expect(push(p, closing, balanced_esp), return_mismatch);
    CHECK(p.depth() == 0 && p.remaining() == 2);
}

void pair_binding_and_cutoff() {
    auto opening = open_a;
    opening.partner = close_b.site;
    broken_pair(opening, close_a, 0x7fc4);
    auto closing = close_a;
    closing.partner = open_b.site;
    broken_pair(open_a, closing, 0x7fc4);
    closing = close_a;
    closing.locals += 4;
    broken_pair(open_a, closing, 0x7fc0); // balanced for the wrong size

    Policy p(0x1000, 0x2000, 0x7000, 0x8000, 3, edges);
    expect(push(p, open_a, 0x7ff8), ok, open_a.target, 0x7ff4);
    expect(p.ret(open_a.resume, 0x7fc0, 0, open_a.return_site), ok, open_a.resume, 0x7fc4);
    expect(push(p, close_a, 0x7fc4), ok, close_a.target, 0x7fc0);
    expect(p.ret(close_a.resume, 0x7ffc, 0, close_a.return_site), budget_exhausted);
    CHECK(p.depth() == 1 && p.remaining() == 0);
}

// Independent observation-only gate. A structurally balanced return is not proof
// of callback completion. No guest operation or function pointer is used here.
constexpr std::array slots{Order::Slot{0x3000, 0}, Order::Slot{0x3004, 0x1300},
                           Order::Slot{0x3008, 0x1300}};
constexpr Order::Profile profile{{Order::Kind::initterm_e, 0x1400, 0x3000, 0x300c, 0x1405},
                                 0x1512, Order::Policy::trace_only};

Order begin_walk(std::span<const Order::Slot> snapshot) {
    return Order(profile, {slots.begin(), slots.end()}, profile.call, snapshot);
}

void live_slot_changes() {
    auto live = slots;
    auto first = begin_walk(live);
    live[0].entry = slots[1].entry;
    CHECK(!first.visit(live[0]) && first.error() == Error::wrong_slot);
    live = slots;
    auto pending = begin_walk(live);
    CHECK(pending.visit(live[0]) && pending.visit(live[1]));
    live[1].entry = 0;
    CHECK(!pending.resume(live[1], profile.callback_resume, 0) && pending.error() == Error::wrong_slot);
    live = slots;
    CHECK(!pending.resume(live[1], profile.callback_resume, 0)); // no repair after rejection
    CHECK(pending.phase() == Phase::rejected && pending.error() == Error::wrong_slot);
    auto repeated = begin_walk(live);
    CHECK(repeated.visit(live[0]) && repeated.visit(live[1]));
    CHECK(repeated.resume(live[1], profile.callback_resume, 0) && repeated.visit(live[2]));
    CHECK(!repeated.resume(live[1], profile.callback_resume, 0) && repeated.error() == Error::wrong_slot);
}

void no_forced_finish() {
    for (bool returned_zero : {false, true}) {
        auto order = begin_walk(slots);
        CHECK(order.visit(slots[0]) && order.visit(slots[1]));
        if (returned_zero) CHECK(order.resume(slots[1], profile.callback_resume, 0));
        CHECK(!order.finish(profile.call.caller_resume, 0) && order.error() == Error::wrong_phase);
        CHECK(!order.visit(slots[2]) && order.phase() == Phase::rejected);
    }
    auto failed = begin_walk(slots);
    CHECK(failed.visit(slots[0]) && failed.visit(slots[1]));
    CHECK(failed.resume(slots[1], profile.callback_resume, 0x80000000u));
    CHECK(failed.phase() == Phase::helper_return);
    CHECK(failed.finish(profile.call.caller_resume, 0x80000000u) && failed.phase() == Phase::complete);

    // Checkpoint ID only. Empty input, C labeling, and a trace-only label must
    // not let a disabled constructor action report success via a vacuous walk.
    constexpr Order::Word disabled = 0x00694da1;
    for (bool trusted_site : {false, true}) {
        auto empty = profile;
        empty.call.end = empty.call.begin;
        auto seen = empty.call;
        (trusted_site ? empty.call : seen).site = disabled;
        Order denied(empty, {}, seen, {});
        CHECK(!denied.finish(empty.call.caller_resume, 0));
        CHECK(denied.phase() == Phase::rejected && denied.error() == Error::denied);
    }
}
} // namespace

int main() {
    nested_pairs();
    root_pair();
    pair_binding_and_cutoff();
    live_slot_changes();
    no_forced_finish();
}
