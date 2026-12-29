#pragma once

#include "class_window.hpp"
#include "service.hpp"

namespace whole::class_window {

// This definition lives outside the ledger header so Client can own the
// nonmoving table by value; only the dormant fused service needs Frame/Step.
inline Registry::Preparation Registry::prepare(Client& m, const Frame& f,
                                                const pcode::integer::Step& step, u32 owner,
                                                const Cursors::Handle& load_origin) {
    constexpr u32 pc = 0x401531, base_delta = 0x5bc;
    const auto site = f.site;
    if (owner != 0x4014b0 || site.va != pc || site.length != 6 || site.op != Site::whole_instruction)
        return Refusal::wrong_site;
    if (&f.ram != &m.ram || &f.environment != &m.environment || !cursors_.bound_to(m.ram))
        return Refusal::foreign_universe;
    const auto p = f.stack_pointer();
    if (f.has_result() || step.reg(esp, 4) != p) return Refusal::wrong_frame;
    if (!m.policy.fits_service(p, 4))
        throw Fault{Stop::bad_call, pc, Status::ok, CallStatus::stack_bounds};
    if (const auto s = m.ram.check_word_store(site, p - 4); s != Status::ok)
        throw Fault{Stop::memory, pc, s};
    const auto depth = m.policy.depth();
    if (p % 4 || std::uint64_t(m.stack.begin) + 8 > p || m.stack.end > command_page ||
        std::uint64_t(p) + base_delta + 24 > m.stack.end || !depth ||
        m.callers[depth - 1] != 0x694ce9 || m.opaque_owner()) return Refusal::wrong_frame;
    const u32 b = p + base_delta, outer_return = b + 4, record = b - 0x38;
    if (!m.policy.direct_frame(0x694e24, 0x4014b0, 0x694e29, outer_return, 16) ||
        m.policy.direct_frame(0x694e24, 0x4014b0, 0x694e29, outer_return, 17) ||
        step.reg(20, 4) != b || f.get32(outer_return) != 0x694e29 ||
        f.get32(b + 8) != module || f.get32(b + 12) || f.get32(b - 16) != p + 4 ||
        f.get32(exception_list_address) != b - 12 || f.get32(b - 8) != 0x82ae4b ||
        f.get32(b - 4) != UINT32_MAX || f.get32(p - 8) != 0x401501)
        return Refusal::wrong_frame;
    if (f.arg(0) != record || step.reg(4, 4) != record || step.reg(12, 4) != module)
        return Refusal::wrong_record;
    if (step.reg(0, 4) != load_origin.word()) return Refusal::unproven_cursor;
    // [record,record+40) ends at b-16, excludes every saved/return word and
    // the pending service return. name_va is in the fixed image, not stack.
    // The common wrapper stages p-4 := pc+6, invalidates external volatiles,
    // cleans up one stdcall DWORD and publishes only AX. On successful retire
    // it commits the same reservation. No mid-block entry or grant by name.
    return prepare_record(m.ram, site, record, load_origin);
}

} // namespace whole::class_window
