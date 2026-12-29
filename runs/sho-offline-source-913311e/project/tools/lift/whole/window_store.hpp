#pragma once

#include "program.hpp"

namespace whole::window_store {

// At this one reviewed store the guest still has the exact EAX returned by
// the cursor service. The generated MOV, not this guard, performs the write.
inline void validate(const Client& m, const Step& step, u32 pc) {
    constexpr u32 module = 0x400000;
    const auto& w = m.window;
    if (pc != 0x401527 || !w || !w->command || !w->cursor || w->field_stored || w->registered ||
        w->command->stamp != m.policy.remaining() || !w->cursors.bound_to(m.ram) ||
        !w->cursors.owns(*w->cursor, module, u32(step.reg(0, 4))) ||
        step.reg(esp, 4) != Word{w->command->slot} + 4 || step.reg(20, 4) != Word{w->command->slot} + 0x5c0 ||
        step.reg(4, 4) + 0x38 != step.reg(20, 4) || step.reg(12, 4) != module)
        throw Blocked{pc, "MOV", "cursor did not originate in the live WinMain frame"};
}

} // namespace whole::window_store
