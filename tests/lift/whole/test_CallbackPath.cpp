#include "call_policy.hpp"

#include <array>

// Synthetic shadow-frame bookkeeping only. No guest program, instruction,
// function pointer, dispatch, memory map, or platform operation.
namespace {
using namespace pcode::integer;

constexpr bool window_pointer_is_not_an_edge() {
    constexpr std::array<CallEdge, 2> known{{
        {0x1100, 0x1200, 0x1105}, {0x1240, 0x1400, 0x1245}}};
    CallPolicy<3> policy{0x1000, 0x2000, 0x7000, 0x8000, 8, known};
    const auto outer = policy.call(CallKind::direct, 0x1100, 0x1200, 0x1105, 0x7ff0);
    if (outer.status != CallStatus::ok || !policy.direct_frame(0x1100, 0x1200, 0x1105, outer.esp, 16))
        return false;

    // Both a plausible window entry and a genuine but unrelated direct edge
    // remain unusable for a platform/indirect call. A forged direct call from
    // the same site to the window entry is not the sealed edge, either.
    const auto depth = policy.depth();
    const auto budget = policy.remaining();
    for (const auto target : {Word{0x1300}, Word{0x1400}}) {
        if (policy.call(CallKind::indirect, 0x1240, target, 0x1245, 0x7fa0).status != CallStatus::unknown ||
            policy.call(CallKind::external, 0x1240, target, 0x1245, 0x7fa0).status != CallStatus::external)
            return false;
    }
    if (policy.call(CallKind::direct, 0x1240, 0x1300, 0x1245, 0x7fa0).status != CallStatus::unknown ||
        policy.direct_frame(0x1240, 0x1300, 0x1245, 0x7f9c, 16))
        return false;
    // A guessed callback RET 16 cannot discharge the caller's real frame.
    if (policy.ret(0x1245, outer.esp, 16).status != CallStatus::return_mismatch ||
        policy.ret(0x1105, 0x7f9c, 16).status != CallStatus::return_mismatch ||
        policy.depth() != depth || policy.remaining() != budget)
        return false;
    const auto result = policy.ret(0x1105, outer.esp, 16);
    return result.status == CallStatus::ok && result.pc == 0x1105 && result.esp == 0x8000 && !policy.depth();
}
static_assert(window_pointer_is_not_an_edge());
}  // namespace

int main() {}
