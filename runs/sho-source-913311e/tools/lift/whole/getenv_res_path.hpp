#pragma once

#include "path_profile.hpp"
#include <cstdint>

namespace whole {

// MSVCR80 narrow getenv at its one reviewed resource-path query. This is a
// cdecl body only. Never resolves an environment import, follows an arbitrary
// guest pointer, publishes a string, or consults the parent process.
inline void getenv_res_path(Frame& f, Client& m) {
    if (f.site.va != 0x404204 || f.site.length != 6 || f.site.op != Site::whole_instruction ||
        &f.ram != &m.ram || &f.environment != &m.environment)
        f.reject("getenv outside the reviewed resource-path query");

    // Three SEH pushes, locals, five saved words, then PUSH name. Require
    // both the actual guest return and the independent ordinary shadow edge.
    constexpr u32 extent = 3 * 4 + 0xb4 + 5 * 4 + 4;
    // The outer call passes one by-value string: SUB ESP,1c at 40484f,
    // RET 1c at 4046c1. Do not admit a frame that cannot return safely.
    constexpr u32 caller_bytes = 0x1c;
    const u32 p = f.stack_pointer();
    const auto depth = m.policy.depth();
    if (!depth || !m.policy.fits_service(p, extent) || m.stack.end > command_page ||
        std::uint64_t(m.stack.begin) + 4 > p || std::uint64_t(p) + extent + 4 + caller_bytes > m.stack.end ||
        m.callers[depth - 1] != 0x4046d0 ||
        !m.policy.direct_frame(0x404880, 0x404190, 0x404885, p + extent, caller_bytes) ||
        f.get32(p + extent) != 0x404885)
        f.reject("getenv requires the resource-path caller and its exact frame");
    const Step regs(m, f.site.va, f.site.length);
    if (regs.reg(esp, 4) != p || regs.reg(20, 4) != 0) // EBP is the consumer's null comparator
        f.reject("getenv no longer has the reviewed stack and null comparison");

    constexpr u32 literal = 0x8a6cb4;
    constexpr char key[] = "BW_RES_PATH";
    if (f.arg(0) != literal) f.reject("getenv requires the image literal");
    for (u32 i = 0; i < sizeof(key); ++i)
        if (f.get8(literal + i) != static_cast<u8>(key[i]))
            f.reject("getenv requires the complete resource-path key");

    // __getmainargs output is a consistency check, NOT a call receipt. The
    // trusted loader selects the guest environment; there is no supported
    // environment mutator. Check the live vector and the entire writable W5
    // prefix (including the profile, command, argv and sole envp element).
    constexpr u32 out_env = 0xa6b0d8;
    constexpr auto layout = command_guard::expected;
    static_assert(layout.envp + sizeof(u32) == layout.command_line_address);
    const u32 vector = f.get32(out_env);
    if (vector != layout.envp) f.reject("getenv requires the published loader environment vector");
    const u32 entry = f.get32(vector);
    if (entry) f.reject("getenv does not admit a nonempty or changed environment");
    static_cast<void>(win_paths::ModulePrefix{f});
    // In the sole supported vector, its first element terminates the search.
    f.set_result(entry);
}

} // namespace whole
