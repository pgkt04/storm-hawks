#pragma once

#include "service.hpp"
#include "mutex_sites.hpp"

#include <algorithm>
#include <iterator>

namespace whole {

namespace sync_frame_detail {
// A local value boundary only. A row does not authorize entry to its owner,
// execution of the later save, or any operation on the returned word.
template<auto& Rules, u32 Arity>
inline const auto& preflight(Client& m, Frame& f) {
    static_assert(Arity == 3 || Arity == 4);
    const auto site = f.site;
    if (site.length != 6 || site.op != Site::whole_instruction || f.has_result() || f.has_high_result() ||
        &f.ram != &m.ram || &f.environment != &m.environment || m.opaque_owner() ||
        m.init || m.init_frame.depth() || m.policy.has_return_hold())
        f.reject("invalid synchronization creation frame");
    const auto row = std::ranges::lower_bound(Rules, site.va, {},
                                               [](const auto& r) { return r.pc; });
    if (row == std::end(Rules) || row->pc != site.va)
        f.reject("unapproved synchronization creation site");

    const u32 thread = m.environment.input.thread_id;
    if (!thread || !m.mutexes || !m.mutexes->ready(m.ram))
        f.reject("synchronization issuer or current thread unavailable");

    // Every approved save is outside *all* possible trusted loader stacks,
    // not just this activation's arguments. finish() cannot alias a receipt.
    static_assert(std::ranges::all_of(Rules, [](const auto& r) { return r.cell >= command_page; }));
    constexpr u32 args = Arity * sizeof(u32);
    const auto sp = f.stack_pointer();
    if (sp % sizeof(u32) || m.stack.begin % GuestMemory::page_size || m.stack.end % GuestMemory::page_size ||
        m.stack.end > command_page || Word{m.stack.begin} + sizeof(u32) > sp || Word{sp} + args > m.stack.end ||
        !m.policy.fits_service(sp, args))
        throw Fault{Stop::bad_call, site.va, Status::ok, CallStatus::stack_bounds};
    // ESP is the only register input. In particular, undefined caller-saved
    // bytes must not be mistaken for arguments or required as witnesses.
    if (Step(m, site.va, site.length).reg(esp, 4) != sp)
        f.reject("stale synchronization creation stack pointer");
    if (const auto s = m.ram.check_word_store(site, sp - sizeof(u32)); s != Status::ok)
        throw Fault{Stop::memory, site.va, s};
    return *row;
}
} // namespace sync_frame_detail

inline void mutex_create(Client& m, Frame& f) {
    const auto& row = sync_frame_detail::preflight<mutex_guest::rules, 3>(m, f);
    if (f.arg(0) || f.arg(1) || f.arg(2))
        f.reject("mutex creation requires three null arguments");

    // State checks the unique tuple, current zero and watch capacity before
    // committing. It changes no RAM mappings, permissions, or guest bytes.
    // From a successful issue to ordinary {3,false,true} retirement the only
    // RAM write is the preflighted return slot; the caller owns all clobbers.
    const auto word = m.mutexes->create(m.ram, m.environment.input.thread_id, row.pc, row.save, row.cell);
    if (!word) f.reject("mutex issuance refused");
    f.set_result(*word);
}

} // namespace whole
