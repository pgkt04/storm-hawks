#pragma once

#include "command_guard.hpp"
#include "service.hpp"

#include <array>
#include <optional>
#include <span>

namespace whole::command_crt {
namespace detail {
namespace cg = command_guard;
inline constexpr auto arena = cg::expected;
inline constexpr u32 out_count = 0xa6b0d4, out_env = 0xa6b0d8, out_vec = 0xa6b0dc;
inline constexpr u32 start_info = 0xa6b0e8, wild_source = 0xa6b424, mode_source = 0xa6b428;

// These are separate, already-reserved, process-lifetime W5 guest objects.
// Nothing from this boundary is a C/new allocation or a host address.
static_assert(arena.acmdln_cell == command_page && arena.argv == arena.acmdln_cell + 4 &&
              arena.envp == arena.argv + 8 && arena.command_line_address == arena.envp + 4 &&
              arena.command_line_address < arena.winmain_tail && arena.winmain_tail + 1 == arena.argv0 &&
              arena.argv0 < arena.module_name && arena.module_name < arena.cwd &&
              arena.cwd + sizeof(R"(C:\runs\offline\saharr_test_2)") <= command_page + GuestMemory::page_size);
static_assert(command_page + GuestMemory::page_size <= out_count && out_count + 4 == out_env &&
              out_env + 4 == out_vec && out_vec + 4 <= start_info && start_info + 4 <= wild_source &&
              wild_source + 4 <= mode_source);

struct Split { std::size_t count{}, bytes{}; };

// A strict subset of narrow CRT syntax: nonempty, completely quoted printable
// ASCII fields separated by space/tab. Backslashes inside paths are literal;
// no quote escapes, wildcard expansion, implicit name or locale conversion.
// Capacities come from the caller's reservations. Offsets, not guest pointers,
// are produced here. Refusals may dirty private scratch but never guest RAM.
[[nodiscard]] inline std::optional<Split> parse(std::span<const u8> line, std::span<std::size_t> starts,
                                               std::span<u8> strings) noexcept {
    Split out{};
    std::size_t i = 0;
    while (i < line.size() && line[i] != 0) {
        if (out.count == starts.size() || line[i++] != '"') return std::nullopt;
        const auto first = out.bytes;
        while (i < line.size() && line[i] != '"') {
            const auto ch = line[i++];
            if (ch < 0x20 || ch > 0x7e || ch == '*' || ch == '?' || out.bytes == strings.size())
                return std::nullopt;
            strings[out.bytes++] = ch;
        }
        if (i == line.size() || first == out.bytes || strings[out.bytes-1] == '\\' || out.bytes == strings.size())
            return std::nullopt;
        ++i; // closing quote
        strings[out.bytes++] = 0;
        starts[out.count++] = first;
        if (i == line.size() || line[i] == 0) break;
        if (line[i] != ' ' && line[i] != '\t') return std::nullopt;
        do { ++i; } while (i < line.size() && (line[i] == ' ' || line[i] == '\t'));
        if (i == line.size() || line[i] == 0) return std::nullopt; // no empty tail padding
    }
    if (!out.count || i == line.size() || i + 1 != line.size()) return std::nullopt;
    return out;
}
} // namespace detail

// Restricted cdecl BODY only. Its caller owns the fused CALL/RET, checked
// owner/import edge, five argument words, EAX publication and clobber rules.
// No constructor grant, fallback if _atexit stopped, or CRT-global lookup.
inline void getmainargs(Frame& f, const Client& m) {
    using namespace detail;
    if (&f.ram != &m.ram || &f.environment != &m.environment || f.site.va != 0x694cce ||
        f.site.length != 6 || f.site.op != Site::whole_instruction)
        f.reject("__getmainargs requires the reviewed same-client call site");

    // The previous cdecl _atexit argument is reused at [P+16]. Four new
    // pushes follow. The enclosing return is at P+20, never an output.
    const auto sp = f.stack_pointer();
    if (!m.policy.depth() || !m.policy.fits_service(sp, 20) || m.policy.fits_service(sp, 21) ||
        std::uint64_t(m.stack.begin) + 4 > sp || std::uint64_t(sp) + 24 > m.stack.end ||
        m.stack.end > command_page)
        f.reject("__getmainargs requires the exact low guest caller frame");
    const u32 argc = f.arg(0), argv = f.arg(1), envp = f.arg(2), wildcard = f.arg(3), info = f.arg(4);
    if (argc != out_count || argv != out_vec || envp != out_env || info != start_info)
        f.reject("__getmainargs requires the disjoint caller-owned image objects");
    const u32 setting = f.get32(wild_source), copied_mode = f.get32(info), source_mode = f.get32(mode_source);
    if (wildcard != setting || wildcard != 0 || copied_mode != source_mode || copied_mode != 0)
        f.reject("__getmainargs requires copied mode zero and wildcard expansion disabled");

    const auto profile = f.environment.path_profile;
    if (!profile || f.environment.command_line_address != arena.command_line_address)
        f.reject("__getmainargs requires the trusted command allocation");
    constexpr auto cave = arena.cwd - command_page + sizeof(R"(C:\runs\offline\cave_track)");
    constexpr auto saharr = arena.cwd - command_page + sizeof(R"(C:\runs\offline\saharr_test_2)");
    static_assert(cave < saharr);
    u32 n{};
    switch (*profile) {
    case cg::Profile::cave_track: n = cave; break;
    case cg::Profile::saharr_test_2: n = saharr; break;
    default: f.reject("__getmainargs unknown loader profile");
    }
    std::array<u8, saharr> scratch;
    for (u32 i = 0; i < n; ++i) scratch[i] = f.get8(command_page + i);
    const auto prefix = std::span<const u8>(scratch).first(n);
    if (!cg::accepts(*profile, arena, prefix))
        f.reject("__getmainargs changed command, vectors, environment, module or profile");

    const auto command = prefix.subspan(arena.command_line_address - command_page,
                                        arena.argv0 - arena.command_line_address);
    std::array<std::size_t, (arena.envp - arena.argv) / 4 - 1> starts; // reserve terminating pointer
    // Reuse the validated prefix's argv0 slice as private scratch. It is
    // disjoint from command; parse must produce every byte including NUL.
    auto strings = std::span(scratch).subspan<arena.argv0 - command_page, arena.module_name - arena.argv0>();
    const auto args = parse(command, starts, strings);
    if (!args || args->bytes != strings.size() || args->count != starts.size())
        f.reject("__getmainargs parsed objects do not exactly fit W5 reservations");

    // The entire loader allocation was read, including the empty env vector.
    // Rights are per page and its accessible interval is contiguous. A word
    // probe proves both vectors and the whole argv0 interval writable. The
    // trusted collision-rejecting loader mapped exactly n bytes for this
    // profile; no indirect address, heap object, stack or second map is used.
    const auto writable = [&](u32 address) {
        const auto status = f.ram.check_word_store(f.site, address);
        if (status != Status::ok) throw Fault{Stop::memory, f.site.va, status};
    };
    writable(arena.argv);
    for (const u32 cell : {argc, argv, envp}) writable(cell);

    // All writes below are now infallible in this single-owner guest snapshot.
    // Materialize parsed bytes and pointers, not the loader's expected-output
    // values. envp denotes the independently verified empty guest vector; no
    // process environment is consulted. The 3 output words are contiguous.
    f.write(arena.argv0, strings);
    const u32 count = static_cast<u32>(args->count);
    for (u32 i = 0; i < count; ++i) f.put32(arena.argv + i * 4, arena.argv0 + static_cast<u32>(starts[i]));
    f.put32(arena.argv + count * 4, 0);
    f.put32(argc, count);
    f.put32(argv, arena.argv);
    f.put32(envp, arena.envp);
    f.set_result(0); // MSVCR80 success indication, only after all publication
}
} // namespace whole::command_crt
