#pragma once

#include "scaled_move_receipt.hpp"
#include "guest_heap.hpp"
#include "move_secure.hpp"

namespace whole::vector_frame {
namespace detail {
// Observe the same two protected ancestors at producer and consumer. Caller
// metadata alone never proves a frame, argument span or genuine return slot.
inline bool append_chain(const Client& m, std::uint64_t r) noexcept {
    const auto depth = m.policy.depth();
    if (depth < 3 || m.callers[depth - 2] != 0x6234c0 || m.callers[depth - 3] != 0x6236e0) return false;
    const auto append = [&](u32 bytes) { return m.policy.ancestor_frame(depth - 1, 0x623572, 0x622070, 0x623577, r, bytes); };
    return append(36) && !append(37) && m.policy.ancestor_frame(depth - 2, 0x6237e6, 0x6234c0, 0x6237eb, r + 40);
}
} // namespace detail

// The producer calls this ONLY after scale_storage::reserve succeeded and
// finish() retired its return store, scalar result and clobbers. This observes
// the actual ledger origin without any further faulting guest access.
[[nodiscard]] inline ScaledReceipt retired_allocation(const Client& m, const Frame& f) noexcept {
    const u32 q = f.stack_pointer();
    if (f.site.va != 0x7b2495 || f.site.length != 5 || f.site.op != Site::whole_instruction ||
        &f.ram != &m.ram || &f.environment != &m.environment || !f.has_result() || f.has_high_result() ||
        !m.policy.direct_frame(0x622119, 0x7b2480, 0x62211e, std::uint64_t{q} + 16, 8) ||
        m.callers[m.policy.depth() - 1] != 0x622070 || !detail::append_chain(m, std::uint64_t{q} + 44)) return {};
    const u32 origin = f.result(), bytes = GuestHeap::live_scalar_size(m.ram, origin);
    if (!bytes) return {};
    return {m, q, origin, bytes};
}

namespace detail {
inline bool disjoint(u32 a, u32 b, u32 x, u32 y) noexcept { return b <= x || y <= a; }

inline void check(Client& m, const Frame& f) {
    const auto site = f.site;
    // Both listed incoming 622070 edges append at the old end. The fresh
    // constructor clears its prior capacity. No positive backward call or
    // positive short/last tail can be inferred from those entries.
    if (site.va != 0x7b2822 || site.length != 6 || site.op != Site::whole_instruction ||
        &f.ram != &m.ram || &f.environment != &m.environment || f.has_result() || m.opaque_owner())
        f.reject("move not at the reviewed forward prefix import");
    const u32 p = f.stack_pointer();
    const auto depth = m.policy.depth();
    // P+20=T wrapper return; P+52=R 622070 return; R+40=G 6234c0 return.
    if (p % 4 || std::uint64_t{m.stack.begin} + 4 > p || m.stack.end > command_page ||
        std::uint64_t{p} + 96 > m.stack.end || !m.policy.fits_service(p, 20) || depth < 3)
        f.reject("move needs the nested append stack");
    const u32 t = p + 20, r = p + 52, g = r + 40;
    const auto prefix = [&](u32 bytes) { return m.policy.direct_frame(0x62212f, 0x7b2800, 0x622134, t, bytes); };
    // 3 args + 4 saved GPRs below R. 3 args + 8 local + 4 saved
    // GPRs below G. No protected return is reinterpreted as an argument.
    if (m.callers[depth - 1] != 0x622070 || !prefix(28) || prefix(29) ||
        !append_chain(m, r) ||
        f.get32(t) != 0x622134 || f.get32(r) != 0x623577 || f.get32(g) != 0x6237eb)
        f.reject("move lacks the exact prefix and append shadow/return slots");
    const Step reg(m, site.va, site.length);
    if (reg.reg(esp, 4) != p) f.reject("move ESP changed");
    if (const auto s = m.ram.check_word_store(site, p - 4); s != Status::ok)
        throw Fault{Stop::memory, site.va, s};

    const u32 obj = f.get32(p + 16); // wrapper's saved ESI, not its live ESI
    if (!obj || obj % 4 || obj > UINT32_MAX - 16 || !disjoint(obj, obj + 16, m.stack.begin, m.stack.end) ||
        f.get32(r - 8) != obj || f.get32(r + 8) != 1)
        f.reject("saved record identity or append count differs");
    // 623536 saved the caller's EBP value in S+20 (R+36); 622070
    // copies that value over its third incoming word. No pointer value is
    // dereferenced, treated as vector backing or granted an allocator call.
    const u32 value = f.get32(r + 36);
    if (f.get32(r - 16) != value || f.get32(r + 12) != value)
        f.reject("append payload does not match its observed source");
    const u32 base = f.get32(obj + 4), end = f.get32(obj + 8), cap = f.get32(obj + 12);
    const u32 dst = f.arg(0), n = f.arg(3);
    if (!n || n > INT32_MAX || (base | end | dst | n) % 4 || std::uint64_t{base} + n != end ||
        end != cap || f.get32(r + 4) != end || f.get32(t + 4) != base || f.get32(t + 8) != end ||
        f.get32(t + 12) != dst || f.arg(1) != n || f.arg(2) != base || std::uint64_t{dst} + n > UINT32_MAX)
        f.reject("move requires the old full span and four exact nonwrapping pushed words");
    if (reg.reg(0, 4) != n || reg.reg(4, 4) != base || reg.reg(8, 4) != dst || reg.reg(12, 4) != 1 ||
        reg.reg(20, 4) != dst || reg.reg(24, 4) != dst + n)
        f.reject("move registers disagree with the two argument frames");
    const auto units = reg.reg(28, 4);
    const u32 old = GuestHeap::live_scalar_size(m.ram, base), fresh = GuestHeap::live_scalar_size(m.ram, dst);
    // The monotone ledger does not reuse an origin. Require the exact new
    // allocation issued by the scaled service, NOT another live scalar of
    // the same size. This never chooses a capacity or mutates the descriptor.
    if (old != n || !fresh || units * 4 != fresh || std::uint64_t{n} + 4 > fresh ||
        std::uint64_t{dst} + fresh > UINT32_MAX || cap > dst ||
        !disjoint(base, cap, obj, obj + 16) || !disjoint(dst, dst + fresh, obj, obj + 16) ||
        !m.scaled_move.matches(m, p, dst, fresh))
        f.reject("move lacks distinct live old scalar storage and the retired scaled allocation");
    static_assert(command_page < GuestHeap::base); // no stack byte can be copied
}
} // namespace detail

// Only the generator-selected four-word cdecl boundary may invoke this.
// The secure body stages the complete old source before one checked write.
inline void move(Client& m, Frame& f) {
    detail::check(m, f);
    whole::move_secure(m, f);
}
} // namespace whole::vector_frame
