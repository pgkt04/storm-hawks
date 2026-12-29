// Synthetic guest storage only. No production call path or original addresses.
#include "counter_change.hpp"

namespace {
using namespace whole::counter_test;
constexpr Site site{0x1515, 3, Site::whole_instruction};
constexpr auto ok = Status::ok;
constexpr auto denied = GuestMemory::denied;
constexpr auto inc = Delta::increment, dec = Delta::decrement;
constexpr u32 guard = 0xcab005e;
#define CHECK(x) do { if (!(x)) return __LINE__; } while (false)

static_assert(!std::is_move_constructible_v<Counter> && !std::is_copy_constructible_v<Counter>);
static_assert(!std::is_move_assignable_v<Counter> && !std::is_copy_assignable_v<Counter>);

bool undefined_neighbors(Counter& counter, u32 p) {
    // Word loads alone could hide stray writes of one to three bytes.
    u8 byte = 0x35;
    for (u32 i = 4; i < 12; ++i) {
        if (counter.load_byte(site, p + i, byte) != GuestMemory::uninitialized || byte != 0x35)
            return false;
    }
    return counter.load_byte(site, p + 12, byte) == denied && byte == 0x35;
}

int updates() {
    struct Example { u32 before; Delta op; u32 after; };
    constexpr Example cases[] = {
        {0x1234ffff, inc, 0x12350000}, {0x12350000, dec, 0x1234ffff},
        {0x7fffffff, inc, 0x80000000}, {0x80000000, dec, 0x7fffffff},
        {0xffffffff, inc, 0}, {0, dec, 0xffffffff}, {1, dec, 0}, {0, inc, 1}
    };
    for (const auto& [before, op, after] : cases) {
        Counter counter;
        CHECK(counter.issue(site, before) == ok);
        const auto p = counter.address();
        CHECK(p && !(p % 4) && undefined_neighbors(counter, p));
        u32 eax = guard, stored = guard;
        CHECK(counter.change(site, counter, p, op, eax) == ok && eax == after);
        CHECK(counter.load(site, p, stored) == ok && stored == after);
        CHECK(undefined_neighbors(counter, p));
        CHECK(counter.change(site, counter, p, op == inc ? dec : inc, eax) == ok && eax == before);
        CHECK(counter.load(site, p, stored) == ok && stored == before);
        CHECK(undefined_neighbors(counter, p));
    }
    return 0;
}

int lifetime() {
    Counter c;
    u32 eax = guard, out = guard;
    CHECK(c.change(site, c, 0, inc, eax) == denied && eax == guard);
    CHECK(c.retire(site) == denied);
    CHECK(c.issue(site, 4) == ok);
    const auto p = c.address();
    CHECK(c.issue(site, 82) == denied);
    CHECK(c.withdraw(site, 4) == denied);
    CHECK(c.change(site, c, p + 4, inc, eax) == denied && eax == guard);
    CHECK(c.load(site, p, out) == ok && out == 4 && undefined_neighbors(c, p));
    CHECK(c.change(site, c, p, inc, eax) == ok && eax == 5);
    CHECK(c.retire(site) == ok);
    CHECK(c.issue(site, 12) == denied && c.retire(site) == denied);
    CHECK(c.change(site, c, p, dec, eax) == denied && eax == 5);
    CHECK(c.load(site, p, out) == GuestMemory::unmapped && out == 4);
    return 0;
}
} // namespace

int main() {
    if (const auto line = updates()) return line;
    return lifetime();
}
