#pragma once

#include "service.hpp"
#include <array>
#include <span>

namespace whole::win_paths {

// The only approved consumer is a NUL-terminated string constructor. No
// handle lookup, truncation (including XP semantics), or last-error model.
inline void module_file_name(Frame& frame, const Client& client) {
    if (frame.site.va != 0x40349a || frame.site.length != 6 || frame.site.op != Site::whole_instruction)
        frame.reject("GetModuleFileNameA outside the reviewed path constructor");
    if (&frame.ram != &client.ram || &frame.environment != &client.environment)
        frame.reject("GetModuleFileNameA requires the same guest frame and policy");

    // Prologue: three pushes, 15ch locals, four saved words. The preceding
    // thiscall consumes its own argument. Three stdcall arguments remain.
    constexpr u32 extent = 3 * 4 + 0x15c + 4 * 4 + 3 * 4;
    constexpr u32 offset = 0x70, capacity = 260;
    static_assert(offset + capacity == extent - 0x10); // first byte of the saved cookie
    const auto sp = frame.stack_pointer();
    const auto& policy = client.policy;
    if (!policy.depth() || !policy.fits_service(sp, extent) || policy.fits_service(sp, extent + 1) ||
        std::uint64_t(sp) + extent + sizeof(u32) > command_page)
        frame.reject("GetModuleFileNameA requires the exact enclosing stack frame");
    if (frame.arg(0) != 0) frame.reject("GetModuleFileNameA accepts only the NULL main-module handle");
    const u32 dest = frame.arg(1), size = frame.arg(2);
    if (!dest) frame.reject("GetModuleFileNameA requires a non-null output buffer");
    if (dest != sp + offset)
        frame.reject("GetModuleFileNameA output must be the disjoint stack local");

    namespace cg = command_guard;
    constexpr auto layout = cg::expected;
    constexpr auto name_offset = layout.module_name - layout.acmdln_cell;
    constexpr auto cwd_offset = layout.cwd - layout.acmdln_cell;
    constexpr auto bytes = cwd_offset - name_offset; // includes the terminator
    static_assert(bytes <= capacity);
    if (size < bytes) frame.reject("GetModuleFileNameA truncation or failure requires last-error semantics");
    if (size != capacity) frame.reject("GetModuleFileNameA expected MAX_PATH at this call");

    // The loader validated the no-switch prefix but the CRT page is writable.
    // Never treat a guest-selected string or a different profile as the image.
    const auto profile = frame.environment.path_profile;
    if (!profile || frame.environment.command_line_address != layout.command_line_address)
        frame.reject("GetModuleFileNameA requires a pinned loader profile");
    constexpr auto cave = cwd_offset + sizeof(R"(C:\runs\offline\cave_track)");
    constexpr auto saharr = cwd_offset + sizeof(R"(C:\runs\offline\saharr_test_2)");
    static_assert(cave < saharr);
    std::array<u8, saharr> prefix;
    std::size_t n;
    switch (*profile) {
    case cg::Profile::cave_track: n = cave; break;
    case cg::Profile::saharr_test_2: n = saharr; break;
    default: frame.reject("GetModuleFileNameA unknown loader profile");
    }
    for (u32 i = 0; i < n; ++i) prefix[i] = frame.get8(layout.acmdln_cell + i);
    if (!cg::accepts(*profile, layout, std::span(prefix).first(n)))
        frame.reject("GetModuleFileNameA command prefix changed");

    // Frame::write checks the complete store before changing guest bytes.
    frame.write(dest, std::span(prefix).subspan<name_offset, bytes>());
    frame.set_result(bytes - 1);
}

}  // namespace whole::win_paths
