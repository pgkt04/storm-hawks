#pragma once

#include "period_model.hpp"
#include "window_caller.hpp"

namespace whole::period_services {
namespace detail {

inline constexpr u32 outer_begin = 0x4015e8, outer_end = 0x4016c4;
inline constexpr u32 config_begin = 0x42b3c5, config_tick = 0x42b3cb;
inline constexpr u32 config_locals = 3 * 4 + 0x44 + 5 * 4;
static_assert(config_locals == 0x64);

// A generated binding is still required. These checks only observe the live
// ordinary call chain and the guest words; they cannot enter either owner.
inline void require_frame(Client& m, const Frame& f, bool config, bool tick) {
    if (f.site.length != 6 || f.site.op != Site::whole_instruction || f.has_result() || f.has_high_result() ||
        &f.ram != &m.ram || &f.environment != &m.environment || m.init || m.init_frame.depth() || m.opaque_owner())
        f.reject("invalid multimedia timer boundary");

    using window_caller::detail::baseline_depth, window_caller::detail::return_depth;
    const u32 h = m.stack.end;
    // Leave room for the pending return word, and at the tick boundary the
    // previous retired return below it. Use widened arithmetic before offsets.
    const u32 needed = baseline_depth + (config ? 8 + config_locals : 0) + 8;
    if (h > command_page || h % GuestMemory::page_size || m.stack.begin % GuestMemory::page_size ||
        std::uint64_t{m.stack.begin} + needed > h)
        f.reject("multimedia timer stack extent");
    const u32 r = h - return_depth, b = r - 4, s = h - baseline_depth;
    const u32 c = s - 8; // config return below the WinMain argument
    const u32 p = (config ? c - config_locals : s) - (tick ? 0 : 4);
    const auto root = [&](u32 n) { return m.policy.ancestor_frame(1, 0x694e24, 0x4014b0, 0x694e29, r, n); };
    if (m.policy.depth() != (config ? 2u : 1u) || m.callers[0] != 0x694ce9 || !root(16) || root(17) ||
        f.stack_pointer() != p || !m.policy.fits_service(p, (config ? c : r) - p))
        f.reject("multimedia timer requires the exact live WinMain frame");
    if (const auto status = m.ram.check_word_store(f.site, p - 4); status != Status::ok)
        throw Fault{Stop::memory, f.site.va, status};
    const Step regs(m, f.site.va, f.site.length);
    if (regs.reg(esp, 4) != p || regs.reg(20, 4) != b || f.get32(r) != 0x694e29 || f.get32(b) != h - 4 ||
        f.get32(b - 12) != h - 20 || f.get32(exception_list_address) != (config ? c - 12 : b - 12))
        f.reject("multimedia timer caller records changed");
    if (!config) return;

    const auto child = [&](u32 n) { return m.policy.direct_frame(0x401600, 0x42b310, 0x401605, c, n); };
    const u32 room = r - (c + 4);
    if (m.callers[1] != 0x4014b0 || !child(room) || child(room + 1) || f.get32(c) != 0x401605 ||
        f.get32(c + 4) != 0xa53ed4 || f.get32(c - 12) != b - 12 || f.get32(c - 0x58) != b ||
        regs.reg(24, 4) != b - 0x5a8 || (tick && f.get32(p - 8) != config_tick))
        f.reject("multimedia timer requires the original config caller");
}

} // namespace detail

// Shared with timeGetTime. The tick also needs the private adjacency receipt;
// the numeric return word alone proves no execution history.
inline void require_config(Client& m, const Frame& f) {
    if (f.site.va != detail::config_begin && f.site.va != detail::config_tick)
        f.reject("unconfirmed config timer site");
    detail::require_frame(m, f, true, f.site.va == detail::config_tick);
}

// Preflight before sampling; publish the returned State only after finish().
// TIMERR_NOERROR is an MMRESULT, not an assumed BOOL or a fallback on failure.
struct Boundary {
private:
    using State = period_model::State;
    static constexpr u32 no_error = 0;
    Frame& frame_;
    const State& current_;
    State::Receipt receipt_;
    u32 ms_;

    Boundary(Frame& frame, const State& state, State::Receipt receipt, u32 ms) noexcept
        : frame_(frame), current_(state), receipt_(receipt), ms_(ms) {}

public:
    [[nodiscard]] static Boundary require_begin(Client& m, Frame& f, const State& current) {
        if (&current != &m.period) f.reject("foreign timer domain");
        State::Receipt receipt{};
        if (f.site.va == detail::outer_begin) {
            detail::require_frame(m, f, false, false);
            if (current.active()) f.reject("repeated WinMain timer activation");
            receipt.budget = m.policy.remaining();
        } else if (f.site.va == detail::config_begin) {
            require_config(m, f);
            // The config call, its one internal helper call and that helper's
            // return consume three policy transitions. Fused imports do not.
            if (current.count() != 1 || current.receipt_.budget < 3 ||
                current.receipt_.budget - 3 != m.policy.remaining())
                f.reject("config timer requires the preceding WinMain request");
            receipt = {m.remaining - 1, f.stack_pointer() + 4};
        } else {
            f.reject("unconfirmed timeBeginPeriod site");
        }
        const auto ms = f.arg(0);
        if (ms != 1) f.reject("unsupported multimedia timer period");
        return Boundary(f, current, receipt, ms);
    }

    [[nodiscard]] State prepare(const LocalInput& input) const {
        auto next = current_;
        if (!next.begin(ms_, input)) frame_.reject("unavailable multimedia timer resolution");
        next.receipt_ = receipt_;
        frame_.set_result(no_error);
        return next;
    }

    [[nodiscard]] static State end(Client& m, Frame& f, const State& current) {
        if (&current != &m.period || f.site.va != detail::outer_end) f.reject("unconfirmed timeEndPeriod site");
        detail::require_frame(m, f, false, false);
        // Both begins precede this site. The single observed End releases
        // only one request, never the entire guest period.
        if (current.count() != 2 || !current.receipt_.tick_sp) f.reject("unpaired WinMain timer release");
        auto next = current;
        if (!next.end(f.arg(0))) f.reject("unmatched multimedia timer period");
        f.set_result(no_error);
        return next;
    }
};

} // namespace whole::period_services
