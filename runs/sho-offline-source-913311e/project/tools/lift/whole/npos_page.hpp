#pragma once

#include "integer/machine.hpp"
#include "npos_sites.hpp"

#include <array>
#include <cstdint>

namespace whole::npos_guest {
using pcode::GuestMemory;
using pcode::Site;
using pcode::u32;

// The two read-only size_type objects have distinct guest addresses. Neither
// their placement nor their contents are measurements of a loaded DLL.
inline constexpr u32 narrow_slot = 0x8a434c, wide_slot = 0x8a4258;
inline constexpr u32 narrow_cell = 0x301000, wide_cell = narrow_cell + 4;
static_assert(narrow_cell % GuestMemory::page_size == 0);

// A1 (EAX) and 8B 0D/15 (ECX/EDX) only. The producer seals the actual
// bytes, owner and following uses; a table cannot widen the runtime forms.
static_assert([] {
    u32 next = 0;
    for (const auto& r : rules) {
        const u32 length = r.reg == 0 ? 5 : 6;
        if (!r.pc || r.pc < next || r.pc > UINT32_MAX - length ||
            (r.slot != narrow_slot && r.slot != wide_slot) ||
            (r.reg != 0 && r.reg != 4 && r.reg != 8)) return false;
        next = r.pc + length;
    }
    return next != 0;
}());

// Trusted setup only. The mapping belongs to RAM, not to the receipt; it
// cannot be removed or rebound. RAM outlives this nonmoving borrow.
class Page {
    const GuestMemory* const owner_;
    const std::uint64_t epoch_;

    static constexpr bool selected(u32 slot) noexcept {
        for (const auto& r : rules) if (r.slot == slot) return true;
        return false;
    }

public:
    Page(GuestMemory& ram, Site site) : owner_(&ram), epoch_(ram.snapshot_epoch()) {
        // basic_string::npos = size_type(-1) in the 32-bit guest profile.
        // Never expose the other specialization just because one is used.
        constexpr u32 first = selected(narrow_slot) ? 0 : 4;
        constexpr u32 limit = selected(wide_slot) ? 8 : 4;
        constexpr auto initial = [] {
            std::array<pcode::u8, limit> bytes{};
            for (u32 i = first; i < limit; ++i) bytes[i] = 0xff;
            return bytes;
        }();
        const auto status = ram.map_page(site, narrow_cell, GuestMemory::Rights::read, initial, first, limit);
        if (status != pcode::Status::ok)
            throw pcode::integer::Fault{pcode::integer::Stop::memory, site.va, status};
    }
    Page(const Page&) = delete;
    Page& operator=(const Page&) = delete;

    [[nodiscard]] bool bound_to(const GuestMemory& ram) const noexcept {
        return owner_ == &ram && epoch_ == ram.snapshot_epoch();
    }
};
} // namespace whole::npos_guest
