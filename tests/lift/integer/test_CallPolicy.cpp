#include "call_policy.hpp"

#include <initializer_list>

namespace {
using namespace pcode::integer;
using enum CallStatus;
constexpr auto direct = CallKind::direct;
constexpr Word end32 = Word{1} << 32;
constexpr CallEdge edges[] = {
    {10, 40, 15}, {40, 80, 45}, {80, 80, 85},
    // Malformed entries test independent range and fallthrough checks.
    {0, 40, 5}, {10, 100, 15}, {95, 40, 100}, {10, 40, 10}, {10, 40, 26}
};

constexpr bool matches(CallResult result, CallStatus status, Word pc = 0, Word esp = 0) {
    return result.status == status && result.pc == pc && result.esp == esp;
}

constexpr bool identity() {
    CallPolicy<1> p(1, 100, 100, 200, 2, edges);
    for (auto kind : {CallKind::unknown, CallKind::indirect, static_cast<CallKind>(99)}) {
        if (!matches(p.call(kind, 10, 40, 15, 200), unknown)) return false;
    }
    return matches(p.call(CallKind::external, 10, 40, 15, 200), external) &&
           matches(p.call(direct, 10, 100, 15, 200), external) &&
           matches(p.call(direct, 10, end32 + 40, 15, 200), external) &&
           matches(p.call(direct, 0, 40, 5, 200), unknown) &&
           matches(p.call(direct, 95, 40, 100, 200), unknown) &&
           matches(p.call(direct, 10, 40, 10, 200), unknown) &&
           matches(p.call(direct, 10, 40, 26, 200), unknown) &&
           matches(p.call(direct, 11, 40, 15, 200), unknown) &&
           matches(p.call(direct, 10, 80, 15, 200), unknown) &&
           matches(p.call(direct, 10, 40, 14, 200), unknown) &&
           p.remaining() == 2 && p.depth() == 0 &&
           matches(p.call(direct, 10, 40, 15, 200), ok, 40, 196);
}

constexpr bool nested() {
    CallPolicy<2> p(1, 100, 100, 200, 4, edges);
    return matches(p.ret(15, 196), empty_shadow) &&
           matches(p.call(direct, 10, 40, 15, 200), ok, 40, 196) &&
           matches(p.call(direct, 40, 80, 45, 197), stack_bounds) &&
           matches(p.call(direct, 40, 80, 45, 188), ok, 80, 184) &&
           matches(p.call(direct, 80, 80, 85, 184), depth_limit) &&
           matches(p.ret(15, 196), return_mismatch) &&
           matches(p.ret(45, 196), return_mismatch) &&
           matches(p.ret(15, 184), return_mismatch) &&
           matches(p.ret(end32 + 45, 184), return_mismatch) &&
           matches(p.ret(45, 184, 9), stack_bounds) &&
           p.depth() == 2 && p.remaining() == 2 &&
           matches(p.ret(45, 184, 8), ok, 45, 196) &&
           matches(p.ret(15, 196, 1), stack_bounds) &&
           matches(p.ret(15, 196), ok, 15, 200) &&
           p.depth() == 0 && p.remaining() == 0 &&
           matches(p.call(direct, 10, 40, 15, 200), budget_exhausted);
}

constexpr bool ancestor_identity() {
    CallPolicy<3> p(1, 100, 100, 200, 10, edges);
    if (!matches(p.call(direct, 10, 40, 15, 184), ok, 40, 180) ||
        !matches(p.call(direct, 40, 80, 45, 168), ok, 80, 164)) return false;
    if (!p.ancestor_frame(1, 10, 40, 15, 180, 16) || p.ancestor_frame(1, 10, 40, 15, 180, 17) ||
        p.ancestor_frame(0, 10, 40, 15, 180) || p.ancestor_frame(3, 40, 80, 45, 164) ||
        p.ancestor_frame(1, 40, 80, 45, 164) || p.direct_frame(10, 40, 15, 180) ||
        !p.ancestor_frame(2, 40, 80, 45, 164, 12) || p.ancestor_frame(2, 40, 80, 45, 164, 13)) return false;
    const auto held = p.hold_return();
    if (!held.depth() || p.ancestor_frame(2, 40, 80, 45, 164)) return false;
    if (!matches(p.ret(45, 164, 0, 0, held), ok, 45, 168)) return false;
    return !p.ancestor_frame(2, 40, 80, 45, 164) && p.direct_frame(10, 40, 15, 180, 16);
}
static_assert(ancestor_identity());

constexpr bool boundaries() {
    CallPolicy<1> p(1, 100, 0, 1, 2, edges);
    CallPolicy<1> top(1, 100, 100, end32, 2, edges);
    CallPolicy<1> bottom(10, 100, 0, 4, 1, edges);
    CallPolicy<0> closed(1, 100, 100, 200, 1, edges);
    CallPolicy<1> empty(1, 100, 100, 200, 1, {});
    return matches(p.call(direct, 10, 40, 15, 1), stack_bounds) &&
           matches(top.call(direct, 10, 40, 15, end32), stack_bounds) &&
           matches(top.call(direct, 10, 40, 15, end32 - 1), ok, 40, end32 - 5) &&
           matches(top.ret(15, end32 - 3), stack_bounds) &&
           matches(top.ret(15, end32 - 5, 1), stack_bounds) &&
           matches(top.ret(15, end32 - 5), ok, 15, end32 - 1) &&
           matches(bottom.call(direct, 10, 40, 15, 3), stack_bounds) &&
           matches(bottom.call(direct, 10, 40, 15, 5), stack_bounds) &&
           matches(bottom.call(direct, 10, 40, 15, 4), ok, 40, 0) &&
           matches(bottom.ret(15, 0), budget_exhausted) && bottom.depth() == 1 &&
           matches(closed.call(direct, 10, 40, 15, 200), depth_limit) &&
           matches(empty.call(direct, 10, 40, 15, 200), unknown);
}

constexpr bool cleanup_width() {
    CallPolicy<1> p(1, 100, 100, 100000, 2, edges);
    return matches(p.call(direct, 10, 40, 15, 104), ok, 40, 100) &&
           matches(p.ret(15, 100, ~Word{0}), stack_bounds) &&
           matches(p.ret(15, 100, 65536), stack_bounds) &&
           matches(p.ret(15, 100, 65535), ok, 15, 65639);
}

constexpr bool invalid_regions() {
    for (auto p : {CallPolicy<1>(1, 100, 99, 200, 1, edges),
                   CallPolicy<1>(1, 1, 100, 200, 1, edges),
                   CallPolicy<1>(1, 100, 200, 100, 1, edges),
                   CallPolicy<1>(1, 100, 100, end32 + 1, 1, edges),
                   CallPolicy<1>(10, end32 + 1, 0, 4, 1, edges)}) {
        if (!matches(p.call(direct, 10, 40, 15, 200), invalid_bounds) ||
            !matches(p.ret(15, 196), invalid_bounds)) return false;
    }
    return true;
}

static_assert(identity());
static_assert(nested());
static_assert(boundaries());
static_assert(cleanup_width());
static_assert(invalid_regions());
} // namespace

int main() {
    return identity() && nested() && boundaries() && cleanup_width() && invalid_regions() ? 0 : 1;
}
