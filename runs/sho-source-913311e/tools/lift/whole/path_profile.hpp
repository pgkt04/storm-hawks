#pragma once

#include "service.hpp"
#include <array>
#include <span>

namespace whole::win_paths {

// A checked snapshot, not a persistent capability. The loader pins a profile;
// the guest CRT can subsequently modify the command page, including argv[0].
class ModulePrefix {
    static constexpr auto layout = command_guard::expected;
    static constexpr u32 first = layout.module_name - layout.acmdln_cell;
    static constexpr u32 cwd = layout.cwd - layout.acmdln_cell;
    static constexpr std::size_t cave = cwd + sizeof(R"(C:\runs\offline\cave_track)");
    static constexpr std::size_t saharr = cwd + sizeof(R"(C:\runs\offline\saharr_test_2)");
    static_assert(cave < saharr);
    std::array<u8, saharr> prefix;

public:
    static constexpr u32 name_bytes = cwd - first; // includes NUL

    explicit ModulePrefix(const Frame& frame) {
        const auto profile = frame.environment.path_profile;
        if (!profile || frame.environment.command_line_address != layout.command_line_address)
            frame.reject("path service requires a pinned loader profile");
        std::size_t n;
        switch (*profile) {
        case command_guard::Profile::cave_track: n = cave; break;
        case command_guard::Profile::saharr_test_2: n = saharr; break;
        default: frame.reject("path service unknown loader profile");
        }
        for (u32 i = 0; i < n; ++i) prefix[i] = frame.get8(layout.acmdln_cell + i);
        if (!command_guard::accepts(*profile, layout, std::span(prefix).first(n)))
            frame.reject("path service command prefix changed");
    }

    [[nodiscard]] std::span<const u8, name_bytes> module() const & noexcept {
        return std::span(prefix).subspan<first, name_bytes>();
    }
    std::span<const u8, name_bytes> module() const && = delete;
};

} // namespace whole::win_paths
