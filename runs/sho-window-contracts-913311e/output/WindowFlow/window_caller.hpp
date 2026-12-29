#pragma once

#include "path_profile.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>

// Dormant, read-only envelope checks. No service selection, result, mutation,
// address resolution, jump or receipt. An empty mismatch is NOT permission:
// only the original execution path can supply the history of this activation.
namespace whole::window_caller {

enum class Boundary { load_cursor, register_class };
enum class Mismatch {
    site, universe, startup_in_progress, extent, shadow, saved_frame,
    startup_values, command, registers, arguments
};

namespace detail {
// The top receipt must fit all four words and not one extra byte. Without
// the negative check, an unpaired or differently sized parent can look valid.
template<std::size_t N>
[[nodiscard]] constexpr bool exact_outer(const CallPolicy<N>& policy, u32 caller, u32 slot) noexcept {
    if (policy.depth() != 1 || caller != 0x694ce9) return false;
    const auto room = [&](u32 n) {
        return policy.direct_frame(0x694e24, 0x4014b0, 0x694e29, slot, n);
    };
    return room(16) && !room(17);
}

inline constexpr u32 parent_extent = 0x58 + 36; // __SEH_prolog4 locals and saved area
inline constexpr u32 return_depth = parent_extent + 16 + 4;
inline constexpr u32 baseline_depth = return_depth + 4 + 3*4 + 0x59c + 4*4;
static_assert(return_depth == 0x90 && baseline_depth == 0x64c);
} // namespace detail

// For use only at the pristine pre-CALL step, with known owner and trusted
// loader bounds. Checked RAM/undefined-register faults propagate normally.
// Restrict to the fresh, non-recursive, empty-tail, default-show profile.
// The caller still needs an independent startup + command-success history,
// a sealed site/slot binding and (for the second call) the real cursor origin.
template<Boundary Which>
    requires (Which == Boundary::load_cursor || Which == Boundary::register_class)
[[nodiscard]] inline std::optional<Mismatch> mismatch(Client& m, const Frame& f, u32 owner) {
    constexpr bool cursor = Which == Boundary::load_cursor;
    constexpr u32 pc = cursor ? 0x4014fb : 0x401531;
    constexpr u32 args = cursor ? 8 : 4;
    constexpr u32 instance = 0x400000, lock = 0xa74b14;
    constexpr u32 tail = command_guard::expected.winmain_tail;
    if (owner != 0x4014b0 || f.site.va != pc || f.site.length != 6 ||
        f.site.op != Site::whole_instruction || f.has_result() || f.has_high_result())
        return Mismatch::site;
    if (&f.ram != &m.ram || &f.environment != &m.environment || m.opaque_owner())
        return Mismatch::universe;
    if (m.init || m.init_frame.depth()) return Mismatch::startup_in_progress;
    const auto h = m.stack.end;
    // Include both pending return locations, even when observing the later
    // call: its record must have a readable preceding cursor return at P-8.
    if (h > command_page || h % GuestMemory::page_size || m.stack.begin % GuestMemory::page_size ||
        std::uint64_t(m.stack.begin) + detail::baseline_depth + 12 > h)
        return Mismatch::extent;
    const u32 crt = h - 4, r = h - detail::return_depth, b = r - 4;
    const u32 s = h - detail::baseline_depth, p = s - args;
    if (f.stack_pointer() != p || !m.policy.fits_service(p, args)) return Mismatch::extent;
    if (!detail::exact_outer(m.policy, m.callers[0], r)) return Mismatch::shadow;
    if (const auto status = m.ram.check_word_store(f.site, p - 4); status != Status::ok)
        throw Fault{Stop::memory, pc, status};

    const Step regs(m, pc, 6);
    if (regs.reg(esp, 4) != p || regs.reg(20, 4) != b || regs.reg(12, 4) != instance ||
        regs.reg(24, 4) != tail || regs.reg(28, 4) != lock)
        return Mismatch::registers;
    if (f.get32(r) != 0x694e29 || f.get32(b) != crt || f.get32(b - 4) != UINT32_MAX ||
        f.get32(b - 8) != 0x82ae4b || f.get32(b - 12) != crt - 16 || f.get32(b - 16) != s ||
        f.get32(exception_list_address) != b - 12 || f.get32(crt - 16) != UINT32_MAX ||
        f.get32(crt - 12) != 0x6955d5 || f.get32(crt - 24) != h - detail::parent_extent ||
        f.get32(s + 4) != lock || f.get32(s + 8) != tail || f.get32(s + 12) != 0)
        return Mismatch::saved_frame;
    // Live consistency checks only: state 2 in RAM cannot prove _initterm
    // dispatched, nor can a zero lock prove the real release was performed.
    if (f.get32(0xa74b10) != 2 || f.get32(lock) || f.get32(0xa74b18) || f.get32(0xa6b0f0) ||
        f.get32(crt - 4) != 1 || f.get32(crt - 0x68) != 0x44 || f.get32(crt - 0x3c) ||
        f.get32(b + 8) != instance || f.get32(b + 12) || f.get32(b + 20) != 10)
        return Mismatch::startup_values;
    if (f.get32(crt - 0x20) != tail || f.get32(b + 16) != tail || f.get8(tail))
        return Mismatch::command;
    static_cast<void>(win_paths::ModulePrefix{f}); // includes the writable command cell and profile
    if constexpr (cursor) {
        if (!regs.reg(0, 4) || f.arg(0) != instance || f.arg(1) != 0x3ea)
            return Mismatch::arguments;
    } else {
        if (f.get32(p - 8) != 0x401501 || regs.reg(4, 4) != b - 0x38 || f.arg(0) != b - 0x38)
            return Mismatch::arguments;
    }
    return std::nullopt;
}

} // namespace whole::window_caller
