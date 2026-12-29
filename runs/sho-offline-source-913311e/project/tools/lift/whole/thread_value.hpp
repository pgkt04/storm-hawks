#pragma once

#include "service.hpp"
#include "thread_issuer.hpp"

namespace whole {

// Observe the one zero-argument FF15. The mask and saved registers belong
// to its caller; they are neither arguments nor cleanup. No handle consumer.
inline void current_thread(Client& m, Frame& f) {
    const auto site = f.site;
    if (site.va != 0x626a39 || site.length != 6 || site.op != Site::whole_instruction ||
        &f.ram != &m.ram || &f.environment != &m.environment || f.has_result() || f.has_high_result() ||
        m.init || m.init_frame.depth() || m.policy.has_return_hold() || m.opaque_owner())
        f.reject("invalid current-thread observation frame");

    const auto depth = m.policy.depth();
    if (!depth) f.reject("current-thread observation lacks an ordinary caller");
    const u32 caller = m.callers[depth - 1];
    if (caller != 0x626b20 && caller != 0x626b50) f.reject("unapproved current-thread caller");
    const u32 edge = caller == 0x626b20 ? 0x626b33 : 0x626b74;
    const u32 room = caller == 0x626b20 ? 0 : 8; // caller's local bytes above the return slot

    constexpr u32 word = sizeof(u32), extent = 0x28 + 5 * word; // locals, four saves, pending mask
    const u32 sp = f.stack_pointer();
    const Step live(m, site.va, site.length);
    if (live.reg(esp, word) != sp || sp % word || !m.stack.begin ||
        m.stack.begin % GuestMemory::page_size || m.stack.end % GuestMemory::page_size ||
        m.stack.end > command_page || Word{m.stack.begin} + word > sp ||
        Word{sp} + extent + word + room > m.stack.end || !m.policy.fits_service(sp, extent))
        throw Fault{Stop::bad_call, site.va, Status::ok, CallStatus::stack_bounds};

    const u32 slot = sp + extent, resume = edge + 5;
    const auto parent = [&](u32 bytes) { return m.policy.direct_frame(edge, 0x626a30, resume, slot, bytes); };
    if (!parent(room) || parent(room + 1) || f.get32(slot) != resume)
        f.reject("current-thread observation lacks its exact shadow and guest return");
    if (const auto s = f.ram.check_word_store(site, sp - word); s != Status::ok)
        throw Fault{Stop::memory, site.va, s};
    if (live.flag(0x20a) || f.get32(sp) != 1 ||
        f.get32(sp + word) != live.reg(28, word) || f.get32(sp + 2 * word) != live.reg(24, word) ||
        f.get32(sp + 3 * word) != live.reg(20, word) || f.get32(sp + 4 * word) != live.reg(12, word))
        f.reject("current-thread observation requires the saved GPRs, full mask and clear direction flag");

    // Both listed parents leave EAX=1 and set bit zero of the first dword;
    // the eight-local-byte parent also sets the second. These are necessary
    // live witnesses, not an emulation of either parent's branch or stores.
    if (live.reg(0, word) != 1 || !(f.get32(0xa67cb8) & 1u) ||
        (caller == 0x626b50 && !(f.get32(0xa67cc8) & 1u)))
        f.reject("current-thread observation lacks its caller's live entry witnesses");

    // Separately exclude explicit exception records from the entire checked
    // footprint. Upward, nonoverlapping records in this TIB's declared stack
    // only; neither this inspection nor the shadow check dispatches a handler.
    if (f.get32(exception_list_address + tib_stack_base) != m.stack.end ||
        f.get32(exception_list_address + tib_stack_limit) != m.stack.begin ||
        f.get32(exception_list_address + tib_self) != exception_list_address)
        f.reject("current-thread observation requires the loader stack and TIB");
    Word floor = Word{slot} + word + room;
    for (u32 link = f.get32(exception_list_address); link != UINT32_MAX; link = f.get32(link)) {
        if (link % word || link < floor || Word{link} + 2 * word > m.stack.end)
            f.reject("exception registration overlaps or escapes the current-thread frame");
        floor = Word{link} + 2 * word;
    }

    if (!m.thread_ref || !m.mutexes) f.reject("missing current-thread domain");
    const auto value = m.thread_ref->current(m.ram, *m.mutexes, m.environment.input.thread_id);
    if (!value) f.reject("no current-thread value for this RAM, epoch and thread");
    // Only here does the NT profile label become a guest dword. The enclosing
    // zero-argument stdcall retires EAX and its own preflighted return store.
    f.set_result(static_cast<u32>(*value));
}
} // namespace whole
