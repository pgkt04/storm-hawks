#pragma once

#include "integer/machine.hpp"
#include <array>

namespace whole {

// Only the sealed caller supplies a target list; no guest memory supplies a destination.
template<pcode::u32... Targets>
pcode::integer::Transfer table_branch(pcode::integer::Machine& m, pcode::u32 pc,
                                      pcode::u32 owner, unsigned reg) {
    using pcode::u32;
    using namespace pcode::integer;
    static_assert(sizeof...(Targets) >= 2 && sizeof...(Targets) <= 128);
    static constexpr std::array<u32, sizeof...(Targets)> targets{Targets...};
    Step step(m, pc, 7);
    if (reg > 28 || reg % 4 != 0 || reg == esp) throw Fault{Stop::unsupported, pc};
    const auto index = step.reg(reg, 4);
    if (index >= targets.size()) throw Fault{Stop::unsupported, pc};
    const u32 destination = targets[index];
    step.retire();
    return {owner, destination};
}

} // namespace whole
