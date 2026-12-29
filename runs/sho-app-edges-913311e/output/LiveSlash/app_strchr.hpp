#pragma once

#include "bounded_strchr.hpp"
#include "path_profile.hpp"

namespace whole {
namespace app_strchr_detail {

inline constexpr u32 load = 0x623e3e, use = 0x623e4f;
inline constexpr u8 app_name[]{'D','e','v','i','c','e','/','A','p','p',0};
inline constexpr u8 device_name[]{'D','e','v','i','c','e',0};
struct Parent {
    u32 owner, call, resume, caller_bytes, arg1, literal;
    std::span<const u8> name;
};
inline constexpr Parent app{0x88f100, 0x88f112, 0x88f117, 16, 0xa0d160, 0x8a86a8, app_name};
inline constexpr Parent device{0x42f170, 0x42f1a3, 0x42f1a8, 24, 0, 0x8ab010, device_name};

// The two saved words above the four arguments are part of this caller's
// reservation, not arguments. S is WinMain's baseline; B is its saved frame
// base. No standalone app seed, guessed window handle or reconstructed helper.
inline void winmain(Client& m, const Frame& f, const Step& regs, u32 r, u32 result) {
    const u32 outer = r + 4 + device.caller_bytes, s = outer + 4 + 8, b = s + 0x5b8;
    // The CRT's SEH ceiling encloses just four arguments. The next level
    // includes all of WinMain's frame down through its two app arguments.
    const auto root = [&](u32 n) { return m.policy.ancestor_frame(1, 0x694e24, 0x4014b0, 0x694e29, b + 4, n); };
    const auto caller = [&](u32 n) { return m.policy.ancestor_frame(2, 0x401611, 0x42f170, 0x401616, outer, n); };
    constexpr u32 room = 4 + 0x5b8 + 8;
    if (m.policy.depth() != 3 || m.callers[0] != 0x694ce9 || m.callers[1] != 0x4014b0 ||
        m.init || m.init_frame.depth() || b + 0x94 != m.stack.end ||
        !root(16) || root(17) || !caller(room) || caller(room + 1) ||
        f.get32(b + 4) != 0x694e29 || f.get32(b + 8) != 0x400000 ||
        f.get32(b - 16) != s || f.get32(r - 12) != b - 12 || f.get32(outer) != 0x401616 ||
        f.get32(r + 0x18) != 0x400000 || f.get32(r + 0x20) != 0x400000 ||
        f.get32(r + 0x14) != f.get32(r + 0x24) || f.get32(r - 0x58) != b ||
        f.get32(r - 0x5c) != b - 0x5a8 || regs.reg(24, 4) != b - 0x5a8 || result != 0xa67c08)
        f.reject("strchr requires the live WinMain app frame and helper result");
    static_cast<void>(win_paths::ModulePrefix{f});
}

// Checked shadow plus current guest values, not a substitute for reaching the
// caller or returning from its preceding helper. No permission to enter either.
inline StringExtent origin(Client& m, const Frame& f, bool binding) {
    if (f.site.va != (binding ? load : use) || f.site.length != (binding ? 6 : 2) ||
        f.site.op != Site::whole_instruction || &f.ram != &m.ram ||
        &f.environment != &m.environment || f.has_result())
        f.reject("strchr outside its reviewed register binding");

    // Three SEH words, 0x44 locals, four saved GPRs and one cookie; the
    // invocation has two additional dword pushes. R is the owner's entry ESP.
    constexpr u32 locals = 3 * 4 + 0x44 + 4 * 4 + 4;
    const u32 p = f.stack_pointer(), extent = locals + (binding ? 0 : 8);
    const auto depth = m.policy.depth();
    if (!depth || p % 4 || std::uint64_t{m.stack.begin} + 4 > p || m.stack.end > command_page ||
        !m.policy.fits_service(p, extent))
        f.reject("strchr outside the originating caller frame");
    const auto owner = m.callers[depth - 1];
    const Parent& parent = owner == device.owner ? device : app;
    if (owner != parent.owner || std::uint64_t{p} + extent + 4 + parent.caller_bytes > m.stack.end)
        f.reject("strchr outside the originating caller frame");
    const u32 r = p + extent, literal = parent.literal;
    const auto caller = [&](u32 bytes) { return m.policy.direct_frame(parent.call, 0x623e00, parent.resume, r, bytes); };
    if (!caller(parent.caller_bytes) || caller(parent.caller_bytes + 1) || f.get32(r) != parent.resume ||
        f.get32(r + 8) != parent.arg1 || f.get32(r + 12) != literal || f.get32(r + 16) != 0 ||
        f.get32(exception_list_address) != r - 12)
        f.reject("strchr requires the exact parent, return slot and argument cells");
    const Step regs(m, f.site.va, f.site.length);
    const u32 result = f.get32(r + 4);
    if (regs.reg(esp, 4) != p || regs.reg(20, 4) != literal || regs.reg(0, 4) != parent.arg1 ||
        regs.reg(28, 4) != result)
        f.reject("strchr register arguments differ from their parent stack sources");
    if (owner == device.owner) winmain(m, f, regs, r, result);
    if (!binding && (f.arg(0) != literal || f.arg(1) != '/' ||
                     f.get32(p + 0x2c) != result || f.get32(p + 0x20) != parent.arg1))
        f.reject("strchr argument pushes or disjoint spills differ");
    static_assert(app.literal % GuestMemory::page_size + app.name.size() <= GuestMemory::page_size);
    static_assert(device.literal % GuestMemory::page_size + device.name.size() <= GuestMemory::page_size);
    if (!f.ram.is_read_only(literal)) f.reject("strchr requires a read-only image literal");
    for (u32 i = 0; i < parent.name.size(); ++i)
        if (f.get8(literal + i) != parent.name[i]) f.reject("strchr image literal differs");
    return {literal, static_cast<u32>(parent.name.size())};
}

} // namespace app_strchr_detail

inline void check_app_strchr_bind(Client& m, u32 pc) {
    const Frame f(m, m.environment, {pc, 6, Site::whole_instruction});
    app_strchr_detail::origin(m, f, true);
}

inline void app_strchr(Client& m, Frame& f) {
    bounded_strchr(f, app_strchr_detail::origin(m, f, false));
}

} // namespace whole
