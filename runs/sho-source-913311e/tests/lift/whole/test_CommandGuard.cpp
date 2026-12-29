#include "command_guard.hpp"
#include "program.hpp"
#include "tls_layout.hpp"

#include <array>
#include <cstdio>

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); return 1; } } while (false)

namespace {
using namespace whole::command_guard;

constexpr Layout supplied{
    0x300000, 0x300004, 0x30000c, 0x300010, 0x30003b, 0x300064, 0x30008d, 0x30003a
};

template<std::size_t N>
constexpr auto synthetic(const char (&cwd)[N]) {
    constexpr char common[] =
        "\"C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\"\0"
        "C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\0"
        "C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe";
    std::array<std::uint8_t, 16 + sizeof(common) + N> data{};
    data[0] = 0x10;
    data[2] = 0x30;
    data[4] = 0x3b;
    data[6] = 0x30;
    std::size_t i = 16;
    for (char c : common) data[i++] = static_cast<std::uint8_t>(c);
    for (char c : cwd) data[i++] = static_cast<std::uint8_t>(c);
    return data;
}
}  // namespace

int main() {
    using namespace whole::command_guard;
    constexpr auto cave = synthetic(R"(C:\runs\offline\cave_track)");
    constexpr auto saharr = synthetic(R"(C:\runs\offline\saharr_test_2)");
    static_assert(accepts(Profile::cave_track, supplied, cave));
    static_assert(accepts(Profile::saharr_test_2, supplied, saharr));
    static_assert(!accepts(Profile::saharr_test_2, supplied, cave));
    static_assert(!accepts(Profile::cave_track, supplied, saharr));
    static_assert(!accepts(static_cast<Profile>(42), supplied, cave));
    static_assert(!accepts(Profile::cave_track, supplied, synthetic(R"(C:\runs\offline\..\altered)")));
    static_assert(!accepts(Profile::cave_track, supplied, synthetic(R"(\\server\share\cave_track)")));
    static_assert(!accepts(Profile::cave_track, supplied, std::span(cave).first<167>()));
    static_assert(!accepts(Profile::cave_track, supplied, {}));
    auto layout = supplied;
    layout.command_line_address = layout.acmdln_cell;
    CHECK(!accepts(Profile::cave_track, layout, cave));
    layout = supplied;
    layout.winmain_tail = layout.argv0;
    CHECK(!accepts(Profile::cave_track, layout, cave));
    auto changed = cave;
    for (std::size_t i = 0; i < changed.size(); ++i) {
        changed[i] ^= 1;
        CHECK(!accepts(Profile::cave_track, supplied, changed));
        changed[i] ^= 1;
    }
    using namespace whole;
    constexpr u32 pc = 0x1000, index = 0xa6b0f4, vector = 0x7ffdb000, block = 0x7ffda000;
    constexpr Site site{pc, 1, Site::whole_instruction};
    using Rights = GuestMemory::Rights;
    Client guest({}, pc, 0x2000, 0x3000, 0x4000, 10);
    initialize_thread(guest, 0x3000, 0x4000, pc);
    auto& ram = guest.ram;
    CHECK(ram.map_page(site, 0x8a4000, Rights::read, {}, 0xa48) == Status::ok);
    CHECK(ram.map_page(site, 0x8a6000, Rights::read) == Status::ok);
    CHECK(ram.map_page(site, 0xa6b000, Rights::read_write) == Status::ok);
    CHECK(ram.map_page(site, 0xa75000, Rights::read, tls32::initial_block) == Status::ok);
    const auto blocked = [](auto fn) {
        try { fn(); } catch (const Blocked&) { return true; }
        return false;
    };
    CHECK(blocked([&] { initialize_loader_data(guest, pc, Profile::saharr_test_2, cave); }));
    CHECK(ram.store(site, index, u32{1}) == Status::ok);
    CHECK(blocked([&] { initialize_loader_data(guest, pc, Profile::saharr_test_2, saharr); }));
    CHECK(ram.store(site, index, u32{0}) == Status::ok);
    initialize_loader_data(guest, pc, Profile::saharr_test_2, saharr);
    load_command_cell(guest, pc);
    Step s(guest, pc, 5);
    CHECK(s.reg(0, 4) == 0x300000 && s.load(0x300000, 4) == 0x300010);
    CHECK(s.load(0x300010, 1) == '"' && s.load(0x30003a, 1) == 0);
    CHECK(tls_vector(s, pc) == vector && tls_block(s, pc, vector, 0) == block);
    CHECK(s.load(block + 0x3c, 4) == 1 && s.load(block + 100, 4) == 0);
    CHECK(ram.store(site, vector, u32{0}) == GuestMemory::denied);
    u32 untouched = 23;
    CHECK(ram.load(site, vector + 1, untouched) == GuestMemory::denied && untouched == 23);
    CHECK(ram.store(site, block + 101, u32{~0u}) == GuestMemory::denied);
    CHECK(s.load(block + 100, 4) == 0);
    CHECK(blocked([&] { tls_block(s, pc, vector, 0x40000000); }));
    CHECK(blocked([&] { tls_block(s, pc, block, 0); }));
    CHECK(ram.store(site, index, u32{0x40000000}) == Status::ok);
    CHECK(blocked([&] { tls_vector(s, pc); }));
    CHECK(ram.store(site, index, u32{0}) == Status::ok);
    CHECK(ram.store(site, 0x7ffde02c, block) == Status::ok);
    CHECK(blocked([&] { tls_block(s, pc, vector, 0); }));
    CHECK(ram.store(site, 0x300000, vector) == Status::ok);
    CHECK(blocked([&] { load_command_cell(guest, pc); }));
    CHECK(guest.remaining == 9);
    return 0;
}
