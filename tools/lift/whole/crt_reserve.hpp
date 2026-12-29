#pragma once

#include "guest_heap.hpp"
#include "service.hpp"
#include "crt_reserve_sites.hpp"
#include <algorithm>
#include <span>

namespace whole::crt_reserve_detail {

// Validate a table once, before looking up a site. An empty selection grants nothing.
constexpr bool canonical(std::span<const Rule> rows) noexcept {
    u32 previous = 0;
    for (const auto& row : rows) {
        if (row.pc <= previous || row.pc > UINT32_MAX - 6 || !row.bytes ||
            (row.alignment != 0 && row.alignment != 16)) return false;
        previous = row.pc;
    }
    return true;
}
static_assert(canonical(rules));

// Input is an immutable, canonical permit span: the frozen table in production,
// or an independent table of invented sites in boundary tests. No slot lookup.
inline void reserve(Client& m, Frame& f, Service service, std::span<const Rule> permits) {
    const auto site = f.site;
    const bool aligned = service == Service::aligned_allocate;
    if ((!aligned && service != Service::c_allocate) || site.length != 6 ||
        site.op != Site::whole_instruction || !site.va || site.va > UINT32_MAX - 6 ||
        &f.ram != &m.ram || &f.environment != &m.environment || f.has_result() ||
        m.init || m.init_frame.depth() || m.opaque_owner())
        f.reject("unconfirmed CRT allocation frame");

    const auto row = std::lower_bound(permits.begin(), permits.end(), site.va,
        [](const Rule& rule, u32 key) { return rule.pc < key; });
    if (row == permits.end() || row->pc != site.va || !row->bytes ||
        row->alignment != (aligned ? 16u : 0u))
        f.reject("unconfirmed CRT allocation site or family");

    // A fresh read of ESP checks its definition and the instruction budget.
    // Fit both the declared stack and its live shadow/SEH ceiling. Only then
    // form the return slot; it and the argument words are below the arena.
    static_assert(command_page <= GuestHeap::base);
    constexpr u32 word = sizeof(u32);
    const u32 sp = f.stack_pointer(), arg_bytes = aligned ? 2 * word : word;
    if (Step(m, site.va, site.length).reg(esp, word) != sp || sp % word ||
        m.stack.end > command_page || Word{m.stack.begin} + word > sp ||
        Word{sp} + arg_bytes > m.stack.end || !m.policy.fits_service(sp, arg_bytes))
        throw Fault{Stop::bad_call, site.va, Status::ok, CallStatus::stack_bounds};
    if (const auto status = f.ram.check_word_store(site, sp - word); status != Status::ok)
        throw Fault{Stop::memory, site.va, status};
    if (f.arg(0) != row->bytes || (aligned && f.arg(1) != row->alignment))
        f.reject("CRT allocation arguments do not match the site");

    // No guest effect before this point. The heap commits a nonzero guest
    // origin on success only; failures never become a null or guessed result.
    u32 origin;
    const auto status = aligned
        ? GuestHeap::allocate_aligned(f.ram, site, row->bytes, row->alignment, origin)
        : GuestHeap::allocate(f.ram, site, row->bytes, origin);
    if (status != Status::ok) throw Fault{Stop::memory, site.va, status};
    f.set_result(origin); // cdecl: no cleanup, return-slot store or register retirement here
}
} // namespace whole::crt_reserve_detail

namespace whole {
inline void crt_reserve(Client& m, Frame& f, Service service) {
    crt_reserve_detail::reserve(m, f, service, crt_reserve_detail::rules);
}
} // namespace whole
