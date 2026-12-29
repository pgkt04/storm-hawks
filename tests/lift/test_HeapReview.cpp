// Hostile checks of guest allocation ownership. Synthetic RAM only; no client bytes or guest code.
// Asserts observable guest behaviour, not page layout, returned addresses or in-place policy.
#include "guest_heap.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <limits>
#include <vector>

using namespace pcode;
using Ram = GuestMemory;
using Heap = GuestHeap;
using u64 = std::uint64_t;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "failed at line %d: %s\n", __LINE__, #x); return 1; } } while (false)

namespace {
constexpr Site site{0x811b82, 5, Site::whole_instruction};
constexpr auto ok = Status::ok;
constexpr u32 guard = 0xceedf00d;
constexpr u32 page = Ram::page_size;

template <class T> bool readable(Ram& m, u32 at, T want) {
    T value{};
    return m.load(site, at, value) == ok && value == want;
}
// A refused load must leave its destination alone as well as name the reason.
template <class T> bool undefined(Ram& m, u32 at) {
    T value = static_cast<T>(guard);
    return m.load(site, at, value) == Ram::uninitialized && value == static_cast<T>(guard);
}
template <class T> bool dead(Ram& m, u32 at) {
    T value = static_cast<T>(guard);
    const auto s = m.load(site, at, value);
    return s != ok && s != Ram::uninitialized && value == static_cast<T>(guard) &&
           m.store(site, at, T{}) != ok;
}
bool fill(Ram& m, u32 at, std::size_t n, u8 value) {
    const std::vector<u8> bytes(n, value);
    return m.store_bytes(site, at, bytes) == ok;
}

int startup_shapes() {
    Ram m;
    u32 node = guard, table = guard, single = guard, text = guard;
    CHECK(Heap::reserve_new_storage(m, site, 0x30, node) == ok);
    CHECK(Heap::reserve_new_storage(m, site, 0x200, table) == ok);
    CHECK(Heap::reserve_new_storage(m, site, 0x31138, single) == ok);
    CHECK(Heap::reserve_new_array_storage(m, site, 1, text) == ok);
    for (const u32 p : {node, table, single, text}) CHECK(p && p != guard && p % 8 == 0);

    // Tree node: three links, colour, isnil. Value and pad bytes were never stored.
    for (const u32 off : {0u, 4u, 8u}) CHECK(m.store(site, node + off, u32{}) == ok);
    CHECK(m.store(site, node + 0x2c, u8{1}) == ok && m.store(site, node + 0x2d, u8{}) == ok);
    CHECK(readable(m, node + 8, u32{}) && readable(m, node + 0x2c, std::uint16_t{1}));
    CHECK(undefined<u8>(m, node + 0xc) && undefined<u8>(m, node + 0x2b));
    CHECK(undefined<u32>(m, node + 0x2c));  // two known bytes do not make a dword
    CHECK(undefined<u64>(m, node + 8));     // known prefix does not either
    CHECK(dead<u8>(m, node + 0x30) && dead<u32>(m, node + 0x2e));

    CHECK(undefined<u8>(m, table) && undefined<u8>(m, table + 0x1ff));
    CHECK(fill(m, table, 0x200, 0));
    CHECK(readable(m, table + 0x1f8, u64{}) && dead<u8>(m, table + 0x200));

    // Constructor clears [138,31138), crossing many pages, and leaves [34,134) alone.
    CHECK(fill(m, single + 0x138, 0x31000, 0));
    CHECK(readable(m, single + 0x138, u32{}) && readable(m, single + 0x31134, u32{}));
    CHECK(undefined<u32>(m, single + 0x34) && undefined<u64>(m, single + 0x134));
    CHECK(dead<u8>(m, single + 0x31138));

    CHECK(m.store(site, text, u8{}) == ok && readable(m, text, u8{}) && dead<u8>(m, text + 1));
    return 0;
}

// new, new[] and malloc storage may share an arena but not a release operation.
int families() {
    Ram m;
    u32 c = 0, one = 0, many = 0;
    CHECK(Heap::allocate(m, site, 16, c) == ok && Heap::reserve_new_storage(m, site, 16, one) == ok &&
          Heap::reserve_new_array_storage(m, site, 16, many) == ok);
    CHECK(c != one && one != many && c != many);
    for (const u32 p : {c, one, many}) CHECK(undefined<u32>(m, p) && m.store(site, p, p ^ guard) == ok);
    for (const u32 p : {one, many}) {
        u32 out = guard;
        CHECK(Heap::release(m, site, p) != ok);
        for (const u32 n : {8u, 16u, 2 * page}) CHECK(Heap::resize(m, site, p, n, out) != ok && out == guard);
        CHECK(readable(m, p, p ^ guard) && undefined<u8>(m, p + 4) && dead<u8>(m, p + 16));
    }
    for (const Heap::Size n : {Heap::Size{}, Heap::Size{0}, Heap::Size{u64{1} << 32}}) {
        u32 out = guard;
        CHECK(Heap::reserve_new_storage(m, site, n, out) != ok && out == guard);
        CHECK(Heap::reserve_new_array_storage(m, site, n, out) != ok && out == guard);
    }
    CHECK(readable(m, c, c ^ guard) && Heap::release(m, site, c) == ok && dead<u8>(m, c));
    CHECK(readable(m, one, one ^ guard) && readable(m, many, many ^ guard));
    return 0;
}

int refusals_change_nothing() {
    Ram m;
    u32 p = guard;
    constexpr std::array<Heap::Size, 8> bad{
        std::nullopt, 0, u64{Heap::arena_bytes} + 1, 0x7fffffff, 0xffffffff,
        u64{1} << 32, (u64{1} << 32) + 8, std::numeric_limits<u64>::max()};
    for (const auto n : bad) CHECK(Heap::allocate(m, site, n, p) != ok && p == guard);
    CHECK(m.last_fault() && m.last_fault()->site.va == site.va);
    CHECK(Heap::allocate(m, site, 16, p) == ok);
    CHECK(m.store(site, p, u32{0x11223344}) == ok);
    for (const auto n : bad) {
        u32 q = guard;
        CHECK(Heap::resize(m, site, p, n, q) != ok && q == guard);
        CHECK(readable(m, p, u32{0x11223344}) && undefined<u8>(m, p + 4) && dead<u8>(m, p + 16));
    }
    // realloc(NULL, n) allocates; it is not a way around the size checks.
    u32 q = guard;
    CHECK(Heap::resize(m, site, 0, std::nullopt, q) != ok && Heap::resize(m, site, 0, 0, q) != ok && q == guard);
    CHECK(Heap::resize(m, site, 0, 8, q) == ok && q != p && undefined<u32>(m, q));
    CHECK(Heap::release(m, site, 0) == ok && readable(m, p, u32{0x11223344}));
    return 0;
}

int ownership() {
    Ram m;
    constexpr u32 image = 0x400000;
    const std::array<u8, 4> bytes{1, 2, 3, 4};
    CHECK(m.map_page(site, image, Ram::Rights::read_write, bytes) == ok);
    CHECK(readable(m, image + 8, u32{}));  // setup pages keep their defined zero tail
    u32 a = 0, b = 0;
    CHECK(Heap::allocate(m, site, 3 * page, a) == ok && Heap::allocate(m, site, 24, b) == ok);
    CHECK(fill(m, a, 3 * page, 0x5a) && fill(m, b, 24, 0xa5));
    // Interior (also page-aligned), foreign, stack-like and near-miss pointers own nothing.
    for (const u32 bad : {a + 1, a + 8, a + page, a + 3 * page - 1, b + 8, b + 24, a - 8, image, 0x101000u,
                          Heap::base - 1, u32{0xffffffff}}) {
        u32 out = guard;
        CHECK(Heap::release(m, site, bad) != ok);
        CHECK(Heap::resize(m, site, bad, 8, out) != ok && out == guard);
    }
    CHECK(readable(m, a + 2 * page, u32{0x5a5a5a5a}) && readable(m, b, u32{0xa5a5a5a5}));
    CHECK(readable(m, image, u32{0x04030201}));

    CHECK(Heap::release(m, site, a) == ok);
    for (const u32 off : {0u, page - 2, page, 3 * page - 4}) CHECK(dead<u32>(m, a + off));
    u32 out = guard;
    CHECK(Heap::release(m, site, a) != ok && Heap::resize(m, site, a, 8, out) != ok && out == guard);
    CHECK(readable(m, b + 20, u32{0xa5a5a5a5}));
    // A stale pointer must not come back to life through reuse, setup or a different size.
    CHECK(m.map_page(site, a, Ram::Rights::read_write) != ok);
    for (const u32 n : {8u, page, 3 * page, 24u}) {
        CHECK(Heap::allocate(m, site, n, out) == ok);
        CHECK((out >= a + 3 * page || out + n <= a) && (out >= b + 24 || out + n <= b));
        CHECK(undefined<u8>(m, out) && undefined<u8>(m, out + n - 1));  // no recycled contents
    }
    CHECK(dead<u8>(m, a) && Heap::release(m, site, a) != ok);

    // The ledger belongs to its RAM: an equal number in other RAM is not an origin.
    Ram other;
    CHECK(Heap::release(other, site, b) != ok && dead<u8>(other, b));
    Ram snapshot = m;
    CHECK(Heap::release(snapshot, site, b) == ok && dead<u8>(snapshot, b));
    CHECK(readable(m, b, u32{0xa5a5a5a5}) && Heap::release(m, site, b) == ok);
    return 0;
}

int failed_writes_define_nothing() {
    Ram m;
    u32 p = 0, next = 0;
    CHECK(Heap::allocate(m, site, 2 * page - 4, p) == ok && Heap::allocate(m, site, page, next) == ok);
    CHECK(m.check_word_store(site, p) == ok && undefined<u8>(m, p));  // permission is not initialization
    const u32 end = p + 2 * page - 4;
    CHECK(m.store(site, end - 2, u32{}) != ok && undefined<u8>(m, end - 2));
    CHECK(m.check_word_store(site, end - 2) != ok);
    const std::vector<u8> large(2 * page, 7);
    CHECK(m.store_bytes(site, p, large) != ok);
    CHECK(undefined<u8>(m, p) && undefined<u8>(m, p + page) && undefined<u8>(m, next));
    // Split word: defining one side is not enough, defining both is.
    CHECK(m.store(site, p + page - 2, std::uint16_t{0x2211}) == ok && undefined<u32>(m, p + page - 2));
    CHECK(m.store(site, p + page, std::uint16_t{0x4433}) == ok && readable(m, p + page - 2, u32{0x44332211}));
    CHECK(undefined<u8>(m, p + page - 3) && undefined<u8>(m, p + page + 2));
    CHECK(m.store(site, p + page - 5, u64{0x0807060504030201}) == ok);
    CHECK(readable(m, p + page - 5, u64{0x0807060504030201}) && undefined<u8>(m, p + page + 3));

    // A block that ends exactly at a page end may be followed by another block:
    // one access must not span two owners.
    u32 x = 0, y = 0;
    CHECK(Heap::allocate(m, site, page, x) == ok && Heap::allocate(m, site, page, y) == ok);
    CHECK(fill(m, x, page, 1) && fill(m, y, page, 2));
    CHECK(dead<u32>(m, x + page - 2) && dead<u32>(m, y - 2));
    CHECK(m.store_bytes(site, x + page - 8, std::array<u8, 16>{}) != ok);
    CHECK(readable(m, x + page - 4, u32{0x01010101}) && readable(m, y, u32{0x02020202}));
    return 0;
}

int resizing() {
    struct Change { u32 from, to; };
    constexpr Change changes[]{{10, 40}, {page, page + 1}, {page - 1, 3 * page}, {3 * page + 5, page + 1},
                               {2 * page, page}, {40, 10}, {65, 64}};
    for (const bool blocked : {false, true}) {  // a later block denies growth at the frontier
        for (const auto [from, to] : changes) {
            Ram m;
            u32 p = 0, wall = 0, q = guard;
            CHECK(Heap::allocate(m, site, from, p) == ok);
            if (blocked) CHECK(Heap::allocate(m, site, 8, wall) == ok && fill(m, wall, 8, 9));
            const u32 kept = std::min(from, to);
            CHECK(m.store(site, p, u8{0x31}) == ok && m.store(site, p + kept - 1, u8{0x32}) == ok);
            if (to < from) CHECK(m.store(site, p + from - 1, u8{0x33}) == ok);
            CHECK(Heap::resize(m, site, p, to, q) == ok && q % 8 == 0);
            CHECK(readable(m, q, u8{0x31}) && readable(m, q + kept - 1, u8{0x32}));
            CHECK(undefined<u8>(m, q + 1));          // copying must not launder unknown bytes
            CHECK(dead<u8>(m, q + to));
            if (to > from) CHECK(undefined<u8>(m, q + from) && undefined<u8>(m, q + to - 1));
            if (q != p) CHECK(dead<u8>(m, p) && Heap::release(m, site, p) != ok);
            if (blocked) CHECK(readable(m, wall, u64{0x0909090909090909}));
            // Shrink then grow must not expose the discarded suffix.
            u32 r = guard;
            CHECK(Heap::resize(m, site, q, 3 * page + 5, r) == ok);
            CHECK(readable(m, r, u8{0x31}) && readable(m, r + kept - 1, u8{0x32}));
            if (to < from) CHECK(undefined<u8>(m, r + from - 1));
            CHECK(Heap::resize(m, site, r, 3 * page + 5, r) == ok);  // same size, aliased in/out
            CHECK(readable(m, r, u8{0x31}) && Heap::release(m, site, r) == ok && dead<u8>(m, r));
            if (blocked) CHECK(readable(m, wall, u64{0x0909090909090909}));
        }
    }
    return 0;
}

int collisions_and_exhaustion() {
    {
        // Trusted setup got here first. Refusing or stepping around are both fine; reuse is not.
        for (const u32 taken : {Heap::base, Heap::base + page}) {
            Ram m;
            const std::array<u8, 4> mark{0xd, 0xe, 0xa, 0xd};
            CHECK(m.map_page(site, taken, Ram::Rights::read, mark, 0, 16) == ok);
            u32 p = guard;
            const auto s = Heap::allocate(m, site, 2 * page, p);
            CHECK(s == ok ? p >= taken + page || p + 2 * page <= taken : p == guard);
            CHECK(readable(m, taken, u32{0x0d0a0e0d}) && m.store(site, taken, u8{}) != ok);
            if (s != ok) CHECK(dead<u8>(m, Heap::base + (taken == Heap::base ? page : 0)));  // rolled back
        }
    }
    Ram m;
    constexpr u32 chunk = Heap::arena_bytes / 4;
    std::array<u32, 5> got{};
    unsigned n = 0;
    while (n < got.size() && Heap::allocate(m, site, chunk, got[n]) == ok) {
        CHECK(u64{got[n]} >= Heap::base && u64{got[n]} + chunk <= u64{Heap::base} + Heap::arena_bytes);
        CHECK(m.store(site, got[n], u32{0x100} + n) == ok && undefined<u8>(m, got[n] + chunk - 1));
        for (unsigned i = 0; i < n; ++i) CHECK(got[i] + chunk <= got[n] || got[n] + chunk <= got[i]);
        ++n;
    }
    CHECK(n > 0 && n < got.size());
    u32 out = guard;
    CHECK(Heap::resize(m, site, got[0], Heap::arena_bytes, out) != ok && out == guard);
    for (unsigned i = 0; i < n; ++i) CHECK(readable(m, got[i], u32{0x100} + i));
    CHECK(Heap::release(m, site, got[0]) == ok);
    if (Heap::allocate(m, site, chunk, out) == ok) CHECK(out + chunk <= got[0] || out >= got[0] + chunk);
    CHECK(dead<u8>(m, got[0]) && readable(m, got[n - 1], u32{0x100} + n - 1 ));
    return 0;
}

// Independent byte model: -1 is allocated but unknown. No allocator address prediction.
int against_model() {
    struct Block { u32 at; std::vector<int> bytes; };
    Ram m;
    std::vector<Block> live;
    std::vector<u32> gone;
    u32 state = 0x913311e;
    const auto random = [&](u32 bound) {
        state = state * 1664525 + 1013904223;
        return (state >> 8) % bound;
    };
    const auto same = [&](const Block& b, u32 i) {
        return b.bytes[i] < 0 ? undefined<u8>(m, b.at + i) : readable(m, b.at + i, u8(b.bytes[i]));
    };
    for (unsigned step = 0; step < 900; ++step) {
        const u32 action = random(8), size = 1 + random(2 * page + 100);
        if (live.empty() || (action == 0 && live.size() < 8)) {
            u32 p = 0;
            CHECK(Heap::allocate(m, site, size, p) == ok);
            for (const auto& b : live) CHECK(p + size <= b.at || b.at + b.bytes.size() <= p);
            for (const u32 old : gone) CHECK(p != old);
            live.push_back({p, std::vector<int>(size, -1)});
            continue;
        }
        const auto which = random(u32(live.size()));
        auto& b = live[which];
        const auto length = u32(b.bytes.size());
        if (action == 1) {
            CHECK(Heap::release(m, site, b.at) == ok && dead<u8>(m, b.at) && dead<u8>(m, b.at + length - 1));
            gone.push_back(b.at);
            live.erase(live.begin() + which);
        } else if (action == 2) {
            u32 q = guard;
            CHECK(Heap::resize(m, site, b.at, size, q) == ok);
            if (q != b.at) { CHECK(dead<u8>(m, b.at)); gone.push_back(b.at); }
            b.at = q;
            b.bytes.resize(size, -1);
            for (u32 i = 0; i < size; i += 1 + random(37)) CHECK(same(b, i));
            // At an exact page end the next address may legitimately be another block.
            CHECK(same(b, size - 1) && (size % page == 0 || dead<u8>(m, q + size)));
        } else {
            const u32 from = random(length), count = 1 + random(300);
            const auto value = u8(random(256));
            const std::vector<u8> bytes(count, value);
            const auto s = m.store_bytes(site, b.at + from, bytes);
            CHECK((s == ok) == (count <= length - from));
            if (s == ok) std::fill_n(b.bytes.begin() + from, count, int(value));
            CHECK(same(b, from) && same(b, std::min(length - 1, from + count)));
        }
    }
    for (const auto& b : live)
        for (u32 i = 0; i < b.bytes.size(); ++i) CHECK(same(b, i));
    for (const u32 old : gone) CHECK(Heap::release(m, site, old) != ok);
    return 0;
}
} // namespace

int main() {
    return startup_shapes() || families() || refusals_change_nothing() || ownership() || failed_writes_define_nothing() ||
           resizing() || collisions_and_exhaustion() || against_model();
}
