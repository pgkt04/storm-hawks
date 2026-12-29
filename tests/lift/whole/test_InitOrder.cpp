#include "init_order.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
using Order = whole::InitOrder;
using Kind = Order::Kind;
using Policy = Order::Policy;
using Phase = Order::Phase;
using Error = Order::Error;
using Slot = Order::Slot;
using Word = Order::Word;
using std::nullopt;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

// Two different slots name the same unaligned (valid x86) code address.
constexpr std::array<Slot, 5> rows{{{0x1000, 0}, {0x1004, 0x8103}, {0x1008, 0},
                                     {0x100c, 0x8103}, {0x1010, 0}}};
constexpr Word inner = 0x9031, outer = 0xa015, nonzero = 0x80000001u;
constexpr Order::Profile c{{Kind::initterm_e, 0xa010, 0x1000, 0x1014, outer}, inner, Policy::trace_only};
constexpr Order::Profile cpp{{Kind::initterm, 0xb010, 0x1000, 0x1014, 0xb015}, 0x9041, Policy::trace_only};

Order start(Order::Profile p, Order::Limits limits = {}) {
    return Order(p, {rows.begin(), rows.end()}, p.call, rows, limits);
}

void complete_walk(Order::Profile p) {
    auto trace = start(p, {5, 2});
    CHECK(trace.phase() == Phase::slot);
    CHECK(trace.visit(rows[0]));
    CHECK(trace.visit(rows[1]));
    CHECK(trace.phase() == Phase::callback_return);
    CHECK(trace.resume(rows[1], p.callback_resume, p.call.kind == Kind::initterm_e ? 0u : nonzero));
    CHECK(trace.visit(rows[2]));
    CHECK(trace.visit(rows[3]));
    std::optional<Word> eax;
    if (p.call.kind == Kind::initterm_e) eax = 0;
    CHECK(trace.resume(rows[3], p.callback_resume, eax));
    CHECK(trace.visit(rows[4]));
    CHECK(trace.phase() == Phase::helper_return);
    CHECK(trace.finish(p.call.caller_resume, p.call.kind == Kind::initterm_e ? 0u : 0xdeadbeefu));
    CHECK(trace.phase() == Phase::complete);
    CHECK(!trace.finish(p.call.caller_resume, eax)); // trailing replay is not an accepted trace
    CHECK(trace.error() == Error::wrong_phase);
}

void first_failure() {
    auto fail_first = [](Order& trace) {
        CHECK(trace.visit(rows[0]));
        CHECK(trace.visit(rows[1]));
        CHECK(trace.resume(rows[1], inner, nonzero));
        CHECK(trace.phase() == Phase::helper_return);
    };
    auto ok = start(c, {2, 1}); // a short budget can cover a genuinely short walk
    fail_first(ok);
    CHECK(ok.finish(outer, nonzero));
    auto rounded = start(c);
    fail_first(rounded);
    CHECK(!rounded.finish(outer, 1));
    CHECK(rounded.error() == Error::wrong_eax);
    auto overrun = start(c);
    fail_first(overrun);
    CHECK(!overrun.visit(rows[2])); // not even a trailing null after a failing callback
    CHECK(overrun.error() == Error::wrong_phase);
}

void bad_transitions() {
    auto skipped_null = start(c);
    CHECK(!skipped_null.visit(rows[1]));
    CHECK(!skipped_null.visit(rows[0])); // sticky first error; no retry past it
    CHECK(skipped_null.phase() == Phase::rejected && skipped_null.error() == Error::wrong_slot);
    auto pending = start(c);
    CHECK(pending.visit(rows[0]) && pending.visit(rows[1]));
    CHECK(!pending.visit(rows[2]) && pending.error() == Error::wrong_phase);
    auto outer_as_inner = start(c);
    CHECK(outer_as_inner.visit(rows[0]) && outer_as_inner.visit(rows[1]));
    CHECK(!outer_as_inner.resume(rows[1], outer, 0) && outer_as_inner.error() == Error::wrong_resume);
    auto missing_c_result = start(c);
    CHECK(missing_c_result.visit(rows[0]) && missing_c_result.visit(rows[1]));
    CHECK(!missing_c_result.resume(rows[1], inner, nullopt) && missing_c_result.error() == Error::wrong_eax);
    auto stale = start(cpp);
    CHECK(stale.visit(rows[0]) && stale.visit(rows[1]));
    CHECK(stale.resume(rows[1], cpp.callback_resume, nullopt));
    CHECK(stale.visit(rows[2]) && stale.visit(rows[3]));
    CHECK(!stale.resume(rows[1], cpp.callback_resume, nullopt) && stale.error() == Error::wrong_slot);
    auto unfinished = start(cpp);
    CHECK(unfinished.visit(rows[0]) && unfinished.visit(rows[1]));
    CHECK(!unfinished.finish(cpp.call.caller_resume, nullopt) && unfinished.error() == Error::wrong_phase);
}

void table_and_call_binding() {
    // The corrupt suffix cannot be hidden behind a hypothetical early C failure.
    auto damaged = rows;
    damaged.back().entry = 0x7777;
    Order wrong_tail(c, {rows.begin(), rows.end()}, c.call, damaged);
    CHECK(wrong_tail.phase() == Phase::rejected && wrong_tail.error() == Error::wrong_table);
    Order prefix(c, {rows.begin(), rows.end()}, c.call, std::span(rows).first(4));
    CHECK(prefix.error() == Error::wrong_table);
    auto reordered = rows;
    std::swap(reordered[0], reordered[2]); // both null: equality of targets alone would pass
    Order swap(c, {rows.begin(), rows.end()}, c.call, reordered);
    CHECK(swap.error() == Error::wrong_table);
    Order bad_manifest(c, {reordered.begin(), reordered.end()}, c.call, reordered);
    CHECK(bad_manifest.error() == Error::bad_profile);
    auto wrong_kind = c.call;
    wrong_kind.kind = Kind::initterm;
    Order cross(c, {rows.begin(), rows.end()}, wrong_kind, rows);
    CHECK(cross.error() == Error::wrong_call);
    auto wrong_end = c.call;
    wrong_end.end -= 4;
    Order truncated(c, {rows.begin(), rows.end()}, wrong_end, rows);
    CHECK(truncated.error() == Error::wrong_call);
    auto missing_resume = c;
    missing_resume.callback_resume = 0;
    CHECK(start(missing_resume).error() == Error::bad_profile);
}

void limits_and_policy() {
    auto no_slots = start(c, {0, nullopt});
    CHECK(!no_slots.visit(rows[0]) && no_slots.error() == Error::slot_budget);
    auto one_slot = start(c, {1, nullopt});
    CHECK(one_slot.visit(rows[0]));
    CHECK(!one_slot.visit(rows[1]) && one_slot.error() == Error::slot_budget);
    auto no_callbacks = start(cpp, {nullopt, 0});
    CHECK(no_callbacks.visit(rows[0]));
    CHECK(!no_callbacks.visit(rows[1]) && no_callbacks.error() == Error::callback_budget);
    auto one_callback = start(c, {nullopt, 1});
    CHECK(one_callback.visit(rows[0]) && one_callback.visit(rows[1]));
    CHECK(one_callback.resume(rows[1], inner, 0) && one_callback.visit(rows[2]));
    CHECK(!one_callback.visit(rows[3]) && one_callback.error() == Error::callback_budget);
    for (auto policy : {Policy::offline, Policy::unsupported, Policy::unknown}) {
        auto p = cpp;
        p.policy = policy;
        auto denied = start(p);
        CHECK(!denied.visit(rows[0]) && denied.error() == Error::denied);
    }
    auto checkpoint = cpp;
    checkpoint.call.site = 0x00694da1; // policy ID only; no client input, code or memory
    CHECK(start(checkpoint).error() == Error::denied);
    Order mislabeled(cpp, {rows.begin(), rows.end()}, checkpoint.call, rows);
    CHECK(mislabeled.error() == Error::denied);
}

void boundaries() {
    auto empty = c;
    empty.call.begin = empty.call.end;
    empty.callback_resume = 0;
    Order zero(empty, {}, empty.call, {}, {0, 0});
    CHECK(zero.phase() == Phase::helper_return && zero.finish(outer, 0));
    Order missing(empty, {}, empty.call, {});
    CHECK(!missing.finish(outer, nullopt) && missing.error() == Error::wrong_eax);
    Order inner_as_outer(empty, {}, empty.call, {});
    CHECK(!inner_as_outer.finish(inner, 0) && inner_as_outer.error() == Error::wrong_resume);
    auto high = c;
    high.call.begin = 0xfffffff8u;
    high.call.end = 0xfffffffcu;
    high.callback_resume = 0;
    constexpr std::array last{Slot{0xfffffff8u, 0}};
    Order last_null(high, {last.front()}, high.call, last, {1, 0});
    CHECK(last_null.visit(last.front()) && last_null.finish(outer, 0));
    high.call.end = 0;
    Order wrapped(high, {last.front()}, high.call, last);
    CHECK(wrapped.error() == Error::bad_profile);
    auto misaligned = empty;
    misaligned.call.begin = misaligned.call.end = 0x1001;
    Order unaligned(misaligned, {}, misaligned.call, {});
    CHECK(unaligned.error() == Error::bad_profile);
}
} // namespace

int main() {
    complete_walk(c);
    complete_walk(cpp);
    first_failure();
    bad_transitions();
    table_and_call_binding();
    limits_and_policy();
    boundaries();
}
