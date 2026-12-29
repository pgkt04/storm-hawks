#pragma once

#include "guest_heap.hpp"
#include "service.hpp"

namespace whole::matrix_frame {

inline constexpr u32 word = sizeof(u32);
static_assert(command_page <= GuestHeap::base);

inline void require_issuer(const Client& m, const Frame& f) {
    const auto site = f.site;
    if (site.length != 5 || site.op != Site::whole_instruction || !site.va || site.va > UINT32_MAX - 5 ||
        &f.ram != &m.ram || &f.environment != &m.environment || f.has_result() || f.has_high_result() ||
        m.opaque_owner() || m.init || m.init_frame.depth() || m.policy.has_return_hold())
        f.reject("invalid matrix call frame");
}

// The shadow policy also protects open SEH helper frames. Check explicit
// FS:[0] registrations separately: every link must point strictly up the
// declared stack, beyond the entire service footprint and the prior record.
inline void require_chain(const Frame& f, Word floor, u32 end) {
    for (u32 link = f.get32(exception_list_address); link != UINT32_MAX; link = f.get32(link)) {
        if (link % word || link < floor || Word{link} + 2 * word > end)
            f.reject("unconfirmed exception registration above matrix frame");
        floor = Word{link} + 2 * word;
    }
}

// extent starts at the pre-E8 ESP and ends after ALL arguments and locals.
inline void require_live(Client& m, const Frame& f, Word extent) {
    const auto site = f.site;
    const Step live(m, site.va, site.length);
    const u32 sp = f.stack_pointer();
    if (live.reg(esp, word) != sp || sp % word || !m.stack.begin ||
        m.stack.begin % GuestMemory::page_size || m.stack.end % GuestMemory::page_size ||
        m.stack.end > command_page || Word{m.stack.begin} + word > sp || Word{sp} + extent > m.stack.end ||
        !m.policy.fits_service(sp, extent))
        throw Fault{Stop::bad_call, site.va, Status::ok, CallStatus::stack_bounds};
    if (const auto s = f.ram.check_word_store(site, sp - word); s != Status::ok)
        throw Fault{Stop::memory, site.va, s};
    require_chain(f, Word{sp} + extent, m.stack.end);

    // Require known clear DF, empty x87, a loader/CRT precision profile and
    // masked exceptions. Leave sticky flags and every other register alone.
    const auto fp = m.x87.snapshot();
    if (live.flag(0x20a) || !m.x87.initialized() || fp.occupied || (fp.cw != 0x037f && fp.cw != 0x027f) ||
        !m.mxcsr || (*m.mxcsr & ~0x3fu) != 0x1f80u)
        f.reject("unsupported matrix call state");
}

// Never substitute arbitrary writable memory for a proved local or one
// complete subspan of a live heap allocation. The domains are disjoint.
inline void require_operand(const Frame& f, u32 address, u32 delta, u32 args, u32 bytes) {
    if (address % word || (delta ? delta < args || Word{f.stack_pointer()} + delta != address
                                : GuestHeap::storage_remaining(f.ram, address) < bytes))
        f.reject("matrix outside its proved local or live storage");
}

} // namespace whole::matrix_frame
