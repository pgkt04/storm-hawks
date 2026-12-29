// Synthetic guest RAM and call-policy records only. No image or OS services.
#include "win_paths.hpp"
#include <array>
#include <cstdio>
#include <string_view>

namespace {
using namespace whole;
using Profile = command_guard::Profile;
using Rights = GuestMemory::Rights;
constexpr Site site{0x40349a, 6, Site::whole_instruction};
constexpr CallEdge entry{0x40362f, 0x403420, 0x403634};
constexpr std::array edges{entry};
constexpr char path[] = R"(C:\Storm Hawks Sky Race\dev\game\sho.exe)";
constexpr u32 dest = 0x4000 - (sizeof(path) - 1); // NUL on the next page
constexpr u32 sp = dest - 0x70, slot = sp + 0x184;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "failed at line %d\n", __LINE__); return false; } } while (false)

template<std::size_t N>
constexpr auto prefix(const char (&cwd)[N]) {
    std::array<u8, 16 + 3 * sizeof(path) + 2 + N> bytes{0x10, 0, 0x30, 0, 0x3b, 0, 0x30};
    std::size_t i = 16;
    bytes[i++] = '"';
    for (char c : std::string_view(path)) bytes[i++] = u8(c);
    bytes[i++] = '"';
    bytes[i++] = 0;
    for (char c : path) bytes[i++] = u8(c);
    for (char c : path) bytes[i++] = u8(c);
    for (char c : cwd) bytes[i++] = u8(c);
    return bytes;
}
constexpr auto cave = prefix(R"(C:\runs\offline\cave_track)");
constexpr auto saharr = prefix(R"(C:\runs\offline\saharr_test_2)");
static_assert(command_guard::accepts(Profile::cave_track, command_guard::expected, cave));
static_assert(command_guard::accepts(Profile::saharr_test_2, command_guard::expected, saharr));

enum class Mode { normal, read_only_nul, missing_source_nul, no_caller, short_frame, long_frame };

bool exercise(Profile profile, std::span<const u8> data, Mode mode = Mode::normal) {
    Client m(edges, 0x400000, 0x500000, 0x3000, 0x5000, 12);
    std::array<u8, GuestMemory::page_size> marked;
    marked.fill(0xa5);
    CHECK(m.ram.map_page(site, 0x3000, Rights::read_write, marked) == Status::ok);
    const auto rights = mode == Mode::read_only_nul ? Rights::read : Rights::read_write;
    CHECK(m.ram.map_page(site, 0x4000, rights, marked) == Status::ok);
    const auto limit = u32(data.size()) - (mode == Mode::missing_source_nul ? 1u : 0u);
    CHECK(m.ram.map_page(site, command_page, Rights::read_write, data.first(limit), 0, limit) == Status::ok);
    m.environment.path_profile = profile;
    m.environment.command_line_address = command_guard::expected.command_line_address;
    if (mode != Mode::no_caller) {
        const u32 outer = mode == Mode::short_frame ? slot - 4 : mode == Mode::long_frame ? slot + 4 : slot;
        CHECK(m.policy.call(CallKind::direct, entry.site, entry.target, entry.resume, outer + 4).status == CallStatus::ok);
    }
    for (unsigned i = 0; i < 4; ++i) m.regs.gpr[esp + i] = u8(sp >> (8 * i));
    Frame frame(m, m.environment, site);
    frame.put32(sp, 0);
    frame.put32(sp + 4, dest);
    frame.put32(sp + 8, 260);
    const auto before = m.regs.gpr;
    const auto unchanged = [&] {
        CHECK(!frame.has_result() && m.regs.gpr == before && m.remaining == 12);
        for (u32 p = sp - 4; p < slot + 4; ++p) {
            if (p >= sp && p < sp + 12) continue;
            u8 byte{};
            CHECK(m.ram.load(site, p, byte) == Status::ok && byte == 0xa5);
        }
        return true;
    };
    const auto blocked = [&](std::string_view reason = {}) {
        try { win_paths::module_file_name(frame, m); }
        catch (const Blocked& b) {
            CHECK(b.site == frame.site.va && std::string_view(b.reason).find(reason) != std::string_view::npos);
            return unchanged();
        }
        return false;
    };
    if (mode == Mode::read_only_nul || mode == Mode::missing_source_nul) {
        try { win_paths::module_file_name(frame, m); }
        catch (const Fault& f) {
            CHECK(f.reason == Stop::memory && f.memory == GuestMemory::denied && f.pc == site.va);
            const auto fault = m.ram.last_fault();
            CHECK(fault && fault->failed_at == (mode == Mode::read_only_nul ? 0x4000 : command_page + limit));
            return unchanged();
        }
        return false;
    }
    if (mode != Mode::normal) return blocked();

    for (u32 pc : {0x7a0eefu, 0x749ecbu, 0x749ee2u, 0x74f42eu, 0x79eaa1u, 0x79eb52u, 0x79e621u}) {
        frame.site.va = pc;
        CHECK(blocked());
    }
    frame.site = {site.va, 5, Site::whole_instruction};
    CHECK(blocked());
    frame.site = {site.va, 6, 0};
    CHECK(blocked());
    frame.site = site;
    frame.put32(sp, 0x400000);
    CHECK(blocked("NULL"));
    frame.put32(sp, 0);
    for (u32 address : {0u, sp - 4, sp - 2, sp, sp + 4, dest - 1, dest + 1, slot, command_page,
                        command_guard::expected.module_name, 0xfffffff0u}) {
        frame.put32(sp + 4, address);
        CHECK(blocked() && frame.arg(1) == address);
    }
    frame.put32(sp + 4, dest);
    for (u32 size : {0u, 1u, u32(sizeof(path) - 1), u32(sizeof(path)), 259u, 261u, 0xffffffffu}) {
        frame.put32(sp + 8, size);
        CHECK(blocked(size < sizeof(path) ? "last-error" : "MAX_PATH"));
    }
    frame.put32(sp + 8, 260);
    m.environment.path_profile.reset();
    CHECK(blocked());
    m.environment.path_profile = static_cast<Profile>(7);
    CHECK(blocked());
    if (profile == Profile::saharr_test_2) {
        m.environment.path_profile = Profile::cave_track;
        CHECK(blocked());
    }
    m.environment.path_profile = profile;
    ++m.environment.command_line_address;
    CHECK(blocked());
    --m.environment.command_line_address;
    for (u32 i = 0; i < data.size(); ++i) {
        CHECK(m.ram.store(site, command_page + i, u8(data[i] ^ 1)) == Status::ok);
        CHECK(blocked());
        CHECK(m.ram.store(site, command_page + i, data[i]) == Status::ok);
    }
    win_paths::module_file_name(frame, m);
    CHECK(frame.has_result() && frame.result() == sizeof(path) - 1);
    for (u32 i = 0; i < sizeof(path); ++i) CHECK(frame.get8(dest + i) == u8(path[i]));
    for (u32 i = sizeof(path); i < 260; ++i) CHECK(frame.get8(dest + i) == 0xa5);
    CHECK(frame.get8(dest - 1) == 0xa5 && frame.get32(dest + 260) == 0xa5a5a5a5);
    CHECK(frame.arg(0) == 0 && frame.arg(1) == dest && frame.arg(2) == 260);
    CHECK(m.regs.gpr == before && m.remaining == 12 && m.policy.depth() == 1);
    return true;
}
} // namespace

int main() {
    if (!exercise(Profile::saharr_test_2, saharr)) return 1;
    for (Mode m : {Mode::normal, Mode::read_only_nul, Mode::missing_source_nul,
                   Mode::no_caller, Mode::short_frame, Mode::long_frame})
        if (!exercise(Profile::cave_track, cave, m)) return 1;
    return 0;
}
