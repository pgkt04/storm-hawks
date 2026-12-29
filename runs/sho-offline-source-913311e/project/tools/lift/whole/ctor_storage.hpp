#pragma once

#include "ctor_receipt.hpp"
#include "ctor_sources.hpp"
#include "guest_heap.hpp"
#include "service.hpp"
#include <algorithm>
#include <span>

namespace whole::ctor_pair {
inline constexpr u32 first = 0x68b59c, second = 0x68b5d2;
namespace detail {
// No wrapping operand or partial overlap, including an unaligned one. Both
// intervals must already have been confined to their respective domains.
constexpr bool separate(Word a, Word size, Word b, Word other) noexcept {
    constexpr Word end = Word{1} << 32;
    return size && other && a < end && b < end && size <= end - a && other <= end - b &&
           (a + size <= b || b + other <= a);
}

// Check the inseparable pair, not independent memberships in two sets.
constexpr const Source* binding(std::span<const Source> rows, u32 wrapper, u32 root) noexcept {
    const auto row = std::lower_bound(rows.begin(), rows.end(), wrapper,
        [](const Source& r, u32 key) { return r.wrapper < key; });
    return row != rows.end() && row->wrapper == wrapper && row->root == root ? &*row : nullptr;
}

// S is ESP just before either fused service, NOT an address supplied by the
// guest as a return destination. The two protected slots are S+36 and S+68.
inline const Source* source(const Client& m, u32 s) noexcept {
    const auto depth = m.policy.depth();
    if (depth < 2 || s % 4 || Word{m.stack.begin} + 4 > s || Word{s} + 72 > m.stack.end ||
        m.stack.end > command_page || !m.policy.fits_service(s, 36)) return nullptr;
    const u32 wrapper = m.callers[depth - 1];
    const auto* row = binding(sources, wrapper, m.callers[depth - 2]);
    if (!row ||
        !m.policy.direct_frame(wrapper + 70, 0x68b550, wrapper + 75, s + 36, 28) ||
        !m.policy.ancestor_frame(depth - 1, row->root + 5, wrapper, row->root + 10, s + 68)) return nullptr;
    return row;
}
} // namespace detail

// Only called after the first ordinary scalar service and finish() succeeded.
// No new failure path or postretirement guest read at the independent first site.
[[nodiscard]] inline Receipt retired_first(const Client& m, const Frame& f) noexcept {
    if (f.site.va != first || f.site.op != Site::whole_instruction || f.site.length != 5 ||
        &m.ram != &f.ram || &m.environment != &f.environment || !f.has_result() || f.has_high_result() ||
        GuestHeap::live_scalar_size(m.ram, f.result()) != 40 || !detail::source(m, f.stack_pointer())) return {};
    return Receipt(detail::observe(m, f.stack_pointer(), f.result()));
}

// Check BEFORE reserving any second block. This only observes the retired
// publication; it never constructs an object or executes either branch.
inline void require_second(Client& m, const Frame& f, Service service, u32 bytes) {
    if (f.site.va != second || f.site.op != Site::whole_instruction || f.site.length != 5 ||
        &m.ram != &f.ram || &m.environment != &f.environment || service != Service::allocate_new ||
        bytes != 40 || f.has_result() || m.opaque_owner()) f.reject("unconfirmed paired allocation");
    const u32 s = f.stack_pointer();
    const auto* row = detail::source(m, s);
    if (!row || f.get32(s + 36) != row->wrapper + 75 || f.get32(s + 68) != row->root + 10 ||
        f.get32(s + 12) != row->base || f.get32(s + 52) != row->base || f.get32(s + 32) != 1)
        f.reject("paired allocation lacks matching constructor frames");
    const Step reg(m, f.site.va, f.site.length);
    const auto esi = reg.reg(24, 4);
    const u32 p = u32(reg.reg(0, 4));
    // The preceding wrapper helper is NOT trusted to preserve ESI. Bind both
    // saved copies to the root's literal and compare the live address as well.
    static_assert(0xa74b24 < GuestHeap::base && command_page < 0xa0d000);
    if (reg.reg(esp, 4) != s || reg.reg(12, 4) || esi != Word{row->base} + 40 ||
        reg.reg(28, 4) != esi + 16 || esi < 0xa0d000 || esi + 44 > 0xa74b24 ||
        !detail::separate(esi + 32, 4, s, 4) || f.get32(s + 20) != esi ||
        !m.ctor_receipt.matches(m, s, p) || GuestHeap::live_scalar_size(m.ram, p) != bytes)
        f.reject("unconfirmed first scalar or publication domain");
    // Only one byte at +8 is defined. Do not read +9..+11, grant a vtable
    // interpretation to the literal, or infer any result of the second call.
    if (f.get32(u32(esi) + 32) != p || f.get32(p) != 0x8ac4b8 || f.get32(p + 4) ||
        f.get8(p + 8) || f.get32(p + 12) != esi)
        f.reject("missing first scalar publication");
    for (u32 i = 16; i < 40; i += 4)
        if (f.get32(p + i)) f.reject("first scalar field mismatch");
}
} // namespace whole::ctor_pair
