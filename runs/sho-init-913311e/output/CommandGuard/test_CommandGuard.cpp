#include "command_guard.hpp"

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
    return 0;
}
