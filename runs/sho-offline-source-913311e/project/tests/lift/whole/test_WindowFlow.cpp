#include "window_caller.hpp"

#include <array>

// Synthetic metadata only: no guest, memory, Step, dispatch or instruction.
namespace {
using namespace whole;
using window_caller::detail::exact_outer;
constexpr u32 caller = 0x694ce9, hi = 0x3000, slot = hi - 0x90;
constexpr std::array<CallEdge, 2> edges{{
    {0x401010, 0x401020, 0x401015, FrameAction::open, 0x58, 0x401030, 0x401050},
    {0x694e24, 0x4014b0, 0x694e29}
}};
constexpr bool call_at(CallPolicy<4>& policy, u32 pointer) {
    const auto& e = edges[1];
    return policy.call(CallKind::direct, e.site, e.target, e.resume, pointer).status == CallStatus::ok;
}
constexpr bool paired(u32 bytes, bool expected) {
    CallPolicy<4> policy(0x400000, 0x700000, 0x1000, hi, 8, edges);
    const auto& e = edges[0];
    if (policy.call(CallKind::direct, e.site, e.target, e.resume, hi - 8).status != CallStatus::ok)
        return false;
    const auto opened = policy.ret(e.resume, hi - 0x80, 0, e.return_site);
    if (opened.status != CallStatus::ok || !call_at(policy, opened.esp - bytes)) return false;
    const auto top = static_cast<u32>(opened.esp - bytes - 4);
    if (exact_outer(policy, caller, top) != expected || exact_outer(policy, caller + 1, top) ||
        exact_outer(policy, caller, top + 4)) return false;
    const auto hold = policy.hold_return();
    return policy.holds(hold) && !exact_outer(policy, caller, top);
}
constexpr bool wrong_ceiling() {
    CallPolicy<4> policy(0x400000, 0x700000, 0x1000, hi, 8, edges);
    // The right edge and slot, but no open parent. An ordinary >=16 check
    // would silently accept the saved-register region as argument space.
    return call_at(policy, slot + 4) && policy.direct_frame(0x694e24, 0x4014b0, 0x694e29, slot, 16) &&
           !exact_outer(policy, caller, slot);
}
static_assert(paired(16, true));
static_assert(paired(12, false));
static_assert(paired(20, false));
static_assert(wrong_ceiling());
} // namespace

int main() {}
