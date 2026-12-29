#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace whole::command_guard {

// Trusted setup only, before mapping the CommandLine fixture. Profile is
// selected out of band. No guest or host path resolution is performed here.
enum class Profile { cave_track, saharr_test_2 };

struct Layout {
    std::uint32_t acmdln_cell, argv, envp, command_line_address;
    std::uint32_t argv0, module_name, cwd, winmain_tail;
    constexpr bool operator==(const Layout&) const = default;
};

inline constexpr Layout expected{
    0x300000, 0x300004, 0x30000c, 0x300010, 0x30003b, 0x300064, 0x30008d, 0x30003a
};

// Validate the exact supplied prefix, not a C string or an arbitrary full page.
// GuestMemory::map_page must provide the zero tail and reject collisions.
[[nodiscard]] constexpr bool accepts(Profile profile, Layout layout,
                                     std::span<const std::uint8_t> prefix) noexcept {
    if (layout != expected) return false;
    std::string_view cwd;
    switch (profile) {
    case Profile::cave_track: cwd = R"(C:\runs\offline\cave_track)"; break;
    case Profile::saharr_test_2: cwd = R"(C:\runs\offline\saharr_test_2)"; break;
    default: return false;
    }
    if (prefix.size() != expected.cwd - expected.acmdln_cell + cwd.size() + 1) return false;
    std::size_t pos = 0;
    for (auto word : std::array<std::uint32_t, 4>{expected.command_line_address, expected.argv0, 0, 0}) {
        for (unsigned shift = 0; shift < 32; shift += 8)
            if (prefix[pos++] != static_cast<std::uint8_t>(word >> shift)) return false;
    }
    const auto literal = [&](std::string_view value) {
        for (char c : value)
            if (prefix[pos++] != static_cast<std::uint8_t>(c)) return false;
        return true;
    };
    constexpr std::string_view module = R"(C:\Storm Hawks Sky Race\dev\game\sho.exe)";
    static_assert(expected.command_line_address == expected.acmdln_cell + 16);
    static_assert(expected.command_line_address + module.size() + 2 == expected.winmain_tail);
    static_assert(expected.winmain_tail + 1 == expected.argv0);
    static_assert(expected.argv0 + module.size() + 1 == expected.module_name);
    static_assert(expected.module_name + module.size() + 1 == expected.cwd);
    return prefix[pos++] == '"' && literal(module) && prefix[pos++] == '"' && prefix[pos++] == 0 &&
           literal(module) && prefix[pos++] == 0 && literal(module) && prefix[pos++] == 0 &&
           literal(cwd) && prefix[pos] == 0;
}

}  // namespace whole::command_guard
