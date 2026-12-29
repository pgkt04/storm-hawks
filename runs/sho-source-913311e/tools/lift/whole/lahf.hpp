#pragma once

#include "flag_pair.hpp"

namespace whole {

// LAHF (9f): AH = EFLAGS[7:0]. Only AH changes; no flag is written.
// All five source flags must be known. In particular an undefined AF stops here:
// neither its stale register byte nor a substitute value may reach AH.
inline void lahf(pcode::integer::Step& s) {
    constexpr unsigned ah = 1;
    pcode::u32 image = eflags::always_one;  // bits 3 and 5 are reserved zeros
    for (const auto [mask, reg] : eflags::bits)
        if (mask <= 0xffu && s.flag(reg)) image |= mask;
    s.put(ah, 1, image);
    s.retire();
}

}  // namespace whole
