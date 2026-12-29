#include "guest_memory.hpp"
#include "thread_view.hpp"

#include <cstdio>

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); return 1; } } while (false)

int main() {
    using namespace pcode;
    constexpr u32 base = 0x51234000, low = 0x10000, high = 0x18000;
    constexpr Site site{0x1010, 1, Site::whole_instruction};
    constexpr auto initial = whole::thread_prefix(base, low, high);
    GuestMemory memory;
    CHECK(memory.map_page(site, base, GuestMemory::Rights::read_write, initial) == Status::ok);
    u32 address{}, word{};
    CHECK(memory.load(site, base + 0x18, address) == Status::ok && address == base);
    CHECK(memory.load(site, address + 4, word) == Status::ok && word == high);
    CHECK(memory.load(site, address + 8, word) == Status::ok && word == low);
    CHECK(memory.load(site, base, word) == Status::ok && word == 0xffffffffu);
    constexpr u32 next = high - 0x20;
    CHECK(memory.store(site, base, next) == Status::ok);
    CHECK(memory.load(site, base, word) == Status::ok && word == next);
    CHECK(memory.load(site, base + 0x18, address) == Status::ok && address == base);
    CHECK(memory.load(site, address + 4, word) == Status::ok && word == high);
    return 0;
}
