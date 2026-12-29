#pragma once

#include "program.hpp"
#include "tls_layout.hpp"

namespace whole {
namespace npos_guest {
// initialize_thread bounds the stack by command_page. GuestMemory still
// checks actual occupancy, including reservations with no readable bytes.
static_assert(narrow_cell == command_page + GuestMemory::page_size &&
              narrow_cell + GuestMemory::page_size <= tls32::image.begin);

[[nodiscard]] inline const Rule* find(u32 pc) noexcept {
    for (const auto& rule : rules) if (rule.pc == pc) return &rule;
    return nullptr;
}
} // namespace npos_guest

// Retire only the pointer MOV. The original dereference remains a separate
// checked instruction; the erased IAT stays inaccessible even at these PCs.
inline void load_npos_cell(Client& m, u32 pc) {
    const auto* rule = npos_guest::find(pc);
    if (!rule) throw Blocked{pc, "MOV", "unapproved npos data site"};
    Step step(m, pc, rule->reg == 0 ? 5 : 6);
    if (!m.npos || !m.npos->bound_to(m.ram))
        throw Blocked{pc, "MOV", "npos storage unavailable"};
    step.put(rule->reg, 4, rule->slot == npos_guest::narrow_slot ? npos_guest::narrow_cell : npos_guest::wide_cell);
    step.retire();
}
} // namespace whole
