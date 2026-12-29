#pragma once

#include "service.hpp"
#include "narrow_sites.hpp"

#include <algorithm>
#include <span>

namespace whole::narrow_detail {

inline constexpr u32 record_extent = 28;

constexpr bool canonical(std::span<const Rule> rows) noexcept {
    u32 previous_end = 0;
    for (const Rule& r : rows) {
        if (!r.pc || r.pc < previous_end || r.pc > UINT32_MAX - 6 ||
            r.delta % sizeof(u32) || r.delta > UINT32_MAX - record_extent) return false;
        previous_end = r.pc + 6;
    }
    return true;
}
static_assert(canonical(rules));

// Value boundary for an *already qualified* site. Neither this byte pattern
// nor its address establishes a live basic_string. Real rows require a
// separate proof of the issuer, lifetime, representation, and logging use.
// The span seam lets controls qualify invented records without a client site.
inline void view(Client& m, Frame& f, std::span<const Rule> permits) {
    const auto site = f.site;
    if (site.length != 6 || site.op != Site::whole_instruction ||
        &f.ram != &m.ram || &f.environment != &m.environment || f.has_result() ||
        m.opaque_owner() || m.init || m.init_frame.depth() || m.policy.has_return_hold())
        f.reject("invalid narrow view frame");
    if (!canonical(permits)) f.reject("invalid narrow view rule table");
    const auto row = std::ranges::lower_bound(permits, site.va, {}, &Rule::pc);
    if (row == permits.end() || row->pc != site.va) f.reject("unapproved narrow view site");

    constexpr u32 word = sizeof(u32);
    const Step live(m, site.va, site.length);
    const u32 sp = f.stack_pointer();
    if (live.reg(esp, word) != sp) f.reject("stale narrow view stack pointer");
    const Word bytes = Word{row->delta} + record_extent;
    if (sp % word || m.stack.begin % GuestMemory::page_size || m.stack.end % GuestMemory::page_size ||
        m.stack.end > command_page || Word{m.stack.begin} + word > sp || Word{sp} + bytes > m.stack.end ||
        !m.policy.fits_service(sp, bytes))
        throw Fault{Stop::bad_call, site.va, Status::ok, CallStatus::stack_bounds};
    const u32 object = sp + row->delta;  // addition bounded above, aligned, disjoint from [sp-4,sp)
    if (live.reg(4, word) != object) f.reject("narrow view this does not match its stack local");
    if (const auto s = f.ram.check_word_store(site, sp - word); s != Status::ok)
        throw Fault{Stop::memory, site.va, s};

    const u32 selector = f.get32(object + 24);
    if (selector >= 16) f.reject("narrow view is not inline");
    const u32 length = f.get32(object + 20);
    // A conservative admitted subset, not an interpretation of allocation
    // capacity: no external pointer is followed and no selector is synthesized.
    if (length > selector) f.reject("unsupported narrow view length");
    (void)f.get32(object);  // require defined bytes, but assign no meaning to the head
    const u32 data = object + 4;
    for (u32 offset = 0; offset < 16; offset += word) {
        const u32 chars = f.get32(data + offset);  // also require the otherwise unused tail
        if (length / word == offset / word && ((chars >> (8 * (length % word))) & 0xffu))
            f.reject("unterminated narrow view");
    }
    f.set_result(data);  // just the existing guest address; caller alone retires the instruction
}

} // namespace whole::narrow_detail

namespace whole {
inline void narrow_view(Client& m, Frame& f) {
    narrow_detail::view(m, f, narrow_detail::rules);
}
} // namespace whole
