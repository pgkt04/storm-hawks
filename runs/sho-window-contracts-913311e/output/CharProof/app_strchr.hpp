#pragma once

#include "bounded_strchr.hpp"

namespace whole {
namespace app_strchr_detail {

inline constexpr u32 load = 0x623e3e, use = 0x623e4f, literal = 0x8a86a8;
inline constexpr u8 name[]{'D','e','v','i','c','e','/','A','p','p',0};

// Checked shadow plus current guest values, not a substitute for reaching the
// caller or returning from its preceding helper. No permission to enter either.
inline void origin(Client& m, const Frame& f, bool binding) {
    if (f.site.va != (binding ? load : use) || f.site.length != (binding ? 6 : 2) ||
        f.site.op != Site::whole_instruction || &f.ram != &m.ram ||
        &f.environment != &m.environment || f.has_result())
        f.reject("strchr outside its reviewed register binding");

    // Three SEH words, 0x44 locals, four saved GPRs and one cookie; the
    // invocation has two additional dword pushes. R is the owner's entry ESP.
    constexpr u32 locals = 3 * 4 + 0x44 + 4 * 4 + 4, caller_bytes = 4 * 4;
    const u32 p = f.stack_pointer(), extent = locals + (binding ? 0 : 8);
    const auto depth = m.policy.depth();
    if (!depth || p % 4 || std::uint64_t{m.stack.begin} + 4 > p || m.stack.end > command_page ||
        std::uint64_t{p} + extent + 4 + caller_bytes > m.stack.end || !m.policy.fits_service(p, extent) ||
        m.callers[depth - 1] != 0x88f100)
        f.reject("strchr outside the originating caller frame");
    const u32 r = p + extent;
    const auto caller = [&](u32 bytes) { return m.policy.direct_frame(0x88f112, 0x623e00, 0x88f117, r, bytes); };
    if (!caller(caller_bytes) || caller(caller_bytes + 1) || f.get32(r) != 0x88f117 ||
        f.get32(r + 8) != 0xa0d160 || f.get32(r + 12) != literal || f.get32(r + 16) != 0 ||
        f.get32(exception_list_address) != r - 12)
        f.reject("strchr requires the exact parent, return slot and argument cells");
    const Step regs(m, f.site.va, f.site.length);
    if (regs.reg(esp, 4) != p || regs.reg(20, 4) != literal || regs.reg(0, 4) != f.get32(r + 8) ||
        regs.reg(28, 4) != f.get32(r + 4))
        f.reject("strchr register arguments differ from their parent stack sources");
    if (!binding && (f.arg(0) != literal || f.arg(1) != '/' ||
                     f.get32(p + 0x2c) != f.get32(r + 4) || f.get32(p + 0x20) != f.get32(r + 8)))
        f.reject("strchr argument pushes or disjoint spills differ");
    static_assert(literal / GuestMemory::page_size == (literal + sizeof(name) - 1) / GuestMemory::page_size);
    if (!f.ram.is_read_only(literal)) f.reject("strchr requires a read-only image literal");
    for (u32 i = 0; i < sizeof(name); ++i)
        if (f.get8(literal + i) != name[i]) f.reject("strchr image literal differs");
}

} // namespace app_strchr_detail

inline void check_app_strchr_bind(Client& m, u32 pc) {
    const Frame f(m, m.environment, {pc, 6, Site::whole_instruction});
    app_strchr_detail::origin(m, f, true);
}

inline void app_strchr(Client& m, Frame& f) {
    app_strchr_detail::origin(m, f, false);
    bounded_strchr(f, StringExtent{app_strchr_detail::literal, sizeof(app_strchr_detail::name)});
}

} // namespace whole
