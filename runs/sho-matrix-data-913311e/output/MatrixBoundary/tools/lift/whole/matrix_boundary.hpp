#pragma once

#include "guest_heap.hpp"
#include "service.hpp"
#include "matrix_wire.hpp"
#include "matrix_sites.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <span>

namespace whole::matrix_detail {

inline constexpr u32 word = sizeof(u32), bytes = sizeof(matrix_wire::Matrix);
static_assert(bytes == 64 && command_page <= GuestHeap::base);

constexpr u32 argument_bytes(Service service) noexcept {
    switch (service) {
    case Service::matrix_translation:
    case Service::matrix_scaling: return 4 * word;
    case Service::matrix_transpose: return 2 * word;
    default: return 0;
    }
}

constexpr bool partial_overlap(u32 a, u32 b) noexcept {
    return a != b && Word{a} < Word{b} + bytes && Word{b} < Word{a} + bytes;
}

constexpr bool canonical(std::span<const Rule> rows) noexcept {
    u32 previous = 0;
    for (const auto& row : rows) {
        const u32 args = argument_bytes(row.service);
        if (row.pc <= previous || row.pc > UINT32_MAX - 5 || !args ||
            (row.in_delta && row.service != Service::matrix_transpose) ||
            (row.in_delta && row.out_delta && partial_overlap(row.in_delta, row.out_delta))) return false;
        for (const auto delta : {row.out_delta, row.in_delta})
            if (delta && (delta % word || delta < args || Word{delta} + bytes > command_page)) return false;
        previous = row.pc;
    }
    return true;
}
static_assert(canonical(rules));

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

// Immutable canonical tables only: the frozen projection in production, or
// independent, invented metadata in direct tests. No slot or pointer grants.
inline void apply(Client& m, Frame& f, Service service, std::span<const Rule> permits) {
    const auto site = f.site;
    if (site.length != 5 || site.op != Site::whole_instruction || !site.va || site.va > UINT32_MAX - 5 ||
        &f.ram != &m.ram || &f.environment != &m.environment || f.has_result() || f.has_high_result() ||
        m.opaque_owner() || m.init || m.init_frame.depth() || m.policy.has_return_hold())
        f.reject("invalid matrix call frame");
    const auto row = std::ranges::lower_bound(permits, site.va, {}, &Rule::pc);
    const u32 args = argument_bytes(service);
    if (!args || row == permits.end() || row->pc != site.va || row->service != service)
        f.reject("unapproved matrix site or service");

    // A positive delta is an independently proved local relative to the
    // original E8 ESP. Check the complete interval, not just the arguments.
    const Step live(m, site.va, site.length);
    const u32 sp = f.stack_pointer(), last = std::max(row->out_delta, row->in_delta);
    const Word extent = last ? Word{last} + bytes : args;
    if (live.reg(esp, word) != sp || sp % word || !m.stack.begin ||
        m.stack.begin % GuestMemory::page_size || m.stack.end % GuestMemory::page_size ||
        m.stack.end > command_page || Word{m.stack.begin} + word > sp || Word{sp} + extent > m.stack.end ||
        !m.policy.fits_service(sp, extent))
        throw Fault{Stop::bad_call, site.va, Status::ok, CallStatus::stack_bounds};
    if (const auto s = f.ram.check_word_store(site, sp - word); s != Status::ok)
        throw Fault{Stop::memory, site.va, s};
    require_chain(f, Word{sp} + extent, m.stack.end);

    // Win32 clear direction flag; only the loader and CRT precision profiles,
    // with empty x87 tags and all exceptions masked. No FP operation, rounding,
    // guessed state, or sticky change is needed for the accepted bit copies.
    const auto fp = m.x87.snapshot();
    if (live.flag(0x20a) || !m.x87.initialized() || fp.occupied || (fp.cw != 0x037f && fp.cw != 0x027f) ||
        !m.mxcsr || (*m.mxcsr & ~0x3fu) != 0x1f80u)
        f.reject("unsupported matrix call state");

    // Zero delta means heap ONLY. The ledger must cover the entire aligned
    // subspan in one live allocation. Neither domain can alias [sp-4,sp+args).
    const auto operand = [&](u32 address, u32 delta) {
        if (address % word || (delta ? delta < args || Word{sp} + delta != address
                                    : GuestHeap::storage_remaining(f.ram, address) < bytes))
            f.reject("matrix outside its proved local or live storage");
    };
    const u32 destination = f.arg(0);
    operand(destination, row->out_delta);
    matrix_wire::Matrix staged;
    if (service == Service::matrix_transpose) {
        const u32 source = f.arg(1);
        operand(source, row->in_delta);
        if (partial_overlap(destination, source)) f.reject("partial matrix alias");
        for (u32 i = 0; i < staged.size(); ++i) staged[i] = f.get32(source + i * word);
        if (!matrix_wire::transpose(staged, staged)) f.reject("unsupported matrix input");
    } else {
        const u32 x = f.arg(1), y = f.arg(2), z = f.arg(3);
        if (!(service == Service::matrix_translation ? matrix_wire::translation(staged, x, y, z)
                                                    : matrix_wire::scaling(staged, x, y, z)))
            f.reject("unsupported matrix scalar");
    }

    // Last fallible action: store_bytes validates all pages before publishing.
    // No mapping or register changes. The enclosing stdcall finish has its
    // exact EAX-only result and an unchanged, preflighted pending return slot.
    f.write(destination, std::bit_cast<std::array<u8, bytes>>(staged));
    f.set_result(destination);
}
} // namespace whole::matrix_detail

namespace whole {
inline void matrix_boundary(Client& m, Frame& f, Service service) {
    matrix_detail::apply(m, f, service, matrix_detail::rules);
}
} // namespace whole
