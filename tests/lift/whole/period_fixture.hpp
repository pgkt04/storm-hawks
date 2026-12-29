#pragma once

// Synthetic platform snapshots only. Edge identifiers are labels for the
// shadow policy; no guest block, clock, dispatcher or user code is invoked.
#include "period_services.hpp"

#include <array>
#include <cstdlib>

namespace period_fixture {
using namespace whole;
inline constexpr u32 lo = 0x10000, hi = 0x11000;
inline constexpr u32 root_slot = hi - 0x90, base = root_slot - 4;
inline constexpr u32 outer_sp = hi - 0x650, config_slot = hi - 0x654;
inline constexpr u32 config_sp = hi - 0x6bc, tick_sp = config_sp + 4;
inline constexpr Site outer_site{0x4015e8, 6, Site::whole_instruction};
inline constexpr Site end_site{0x4016c4, 6, Site::whole_instruction};
inline constexpr Site config_site{0x42b3c5, 6, Site::whole_instruction};
inline constexpr Site tick_site{0x42b3cb, 6, Site::whole_instruction};
inline constexpr Site probe{0x1200, 1, Site::whole_instruction};

inline constexpr std::array<CallEdge, 5> edges{{
    {0x401010, 0x401020, 0x401015, FrameAction::open, 0x58, 0x401030, 0x401050},
    {0x401600, 0x42b310, 0x401605}, {0x694e24, 0x4014b0, 0x694e29},
    {0x42b393, 0x811b80, 0x42b398}, {0x694e20, 0x4014b0, 0x694e25}
}};

inline void require(bool ok) { if (!ok) std::abort(); }

struct Fixture : Client {
    Fixture() : Client(edges, 0x400000, 0x820000, lo, hi, 100) {
        stack = {lo, hi};
        for (auto p : {lo, exception_list_address})
            require(ram.map_page(probe, p, GuestMemory::Rights::read_write) == Status::ok);
    }

    void word(u32 addr, u32 value) { require(ram.store(probe, addr, value) == Status::ok); }
    u32 word(u32 addr) {
        u32 value{};
        require(ram.load(probe, addr, value) == Status::ok);
        return value;
    }
    void reg(unsigned off, u32 value) {
        for (unsigned i = 0; i < 4; ++i) regs.gpr[off + i] = u8(value >> (8 * i));
    }
    void push(const CallEdge& e, u32 slot) {
        require(policy.call(CallKind::direct, e.site, e.target, e.resume, slot + 4).status == CallStatus::ok);
    }
    void enter_outer(bool wrong_edge = false, bool reserve = true) {
        if (reserve) {
            push(edges[0], hi - 12);
            require(policy.ret(edges[0].resume, hi - 0x80, 0, edges[0].return_site).status == CallStatus::ok);
        }
        push(edges[wrong_edge ? 4 : 2], root_slot);
        callers[0] = 0x694ce9;
        word(root_slot, 0x694e29);
        word(base, hi - 4);
        word(base - 12, hi - 20);
        word(exception_list_address, base - 12);
        reg(20, base);
        reg(esp, outer_sp);
        word(outer_sp, 1);
    }
    void enter_config(bool helper = true) {
        push(edges[1], config_slot);
        callers[1] = 0x4014b0;
        if (helper) {
            push(edges[3], config_sp);
            require(policy.ret(edges[3].resume, config_sp).status == CallStatus::ok);
        }
        word(config_slot, 0x401605);
        word(config_slot + 4, 0xa53ed4);
        word(config_slot - 12, base - 12);
        word(config_slot - 0x58, base);
        word(exception_list_address, config_slot - 12);
        reg(24, base - 0x5a8);
        reg(esp, config_sp);
        word(config_sp, 1);
    }
    void leave_config() {
        require(policy.ret(0x401605, config_slot, 4).status == CallStatus::ok);
        word(exception_list_address, base - 12);
        reg(esp, outer_sp);
        word(outer_sp, 1);
    }
    void begin(const LocalInput& input) {
        const auto site = policy.depth() == 1 ? outer_site : config_site;
        Frame f(*this, environment, site);
        const auto before = period.count();
        const auto request = period_services::Boundary::require_begin(*this, f, period);
        const auto next = request.prepare(input);
        require(f.has_result() && !f.has_high_result() && f.result() == 0);
        require(period.count() == before && next.count() == before + 1);
        // Supply the adjacent boundary with the synthetic post-retirement
        // records only after the real platform model accepted this request.
        word(f.stack_pointer() - 4, site.va + site.length);
        reg(esp, f.stack_pointer() + 4);
        --remaining;
        period = next;
        environment.input = input;
    }
};

} // namespace period_fixture
