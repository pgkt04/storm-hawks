// Diagnostic only. Every address and operand is invented; there is no Client,
// frame retirement, import dispatch, generated owner, or native synchronization.
#include "counter_change.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <type_traits>

namespace {
using namespace pcode;
using namespace whole::counter_test;
constexpr Site site{0x231, 1, Site::whole_instruction};
constexpr auto ok = Status::ok;
constexpr auto denied = GuestMemory::denied;
constexpr u32 poison = 0x693ac8d2u;
constexpr std::array dirs{Delta::increment, Delta::decrement};

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "DeltaProof:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

static_assert(!std::is_copy_constructible_v<Counter> && !std::is_move_constructible_v<Counter>);
static_assert(!std::is_copy_assignable_v<Counter> && !std::is_move_assignable_v<Counter>);

// Bit-flip oracle, independent of modulo addition/subtraction: flip trailing
// ones for increment (zeros for decrement), then the first nonmatching bit.
constexpr u32 adjacent(u32 old, Delta dir) {
    u32 result = old;
    for (unsigned i = 0; i != 32; ++i) {
        const auto mask = u32{1} << i;
        result ^= mask;
        if (bool(old & mask) != (dir == Delta::increment)) break;
    }
    return result;
}

constexpr bool carry_chains() {
    for (unsigned i = 0; i != 32; ++i) {
        const auto bit = u32{1} << i;
        for (u32 old : {bit, bit - 1, ~bit, ~(bit - 1)}) {
            for (auto dir : dirs) {
                const auto next = changed(old, dir);
                if (!next || *next != adjacent(old, dir)) return false;
            }
        }
    }
    return true;
}
static_assert(carry_chains());

u32 word(Counter& c) {
    u32 value = poison;
    CHECK(c.load(site, c.address(), value) == ok);
    return value;
}

void publications() {
    // These pairs distinguish sign-only/old results, saturation, signed
    // overflow and narrow writes. EAX starts as the very operand address.
    struct Vector { u32 old, next; Delta dir; };
    constexpr Vector cases[]{
        {0x7fffffffu, 0x80000000u, Delta::increment},
        {0x80000000u, 0x7fffffffu, Delta::decrement},
        {0xffffffffu, 0u, Delta::increment}, {0u, 0xffffffffu, Delta::decrement},
        {0x98ffffffu, 0x99000000u, Delta::increment},
        {0x66000000u, 0x65ffffffu, Delta::decrement},
        {0x81a54fffu, 0x81a55000u, Delta::increment},
        {0x7d845000u, 0x7d844fffu, Delta::decrement},
    };
    for (const auto& v : cases) {
        Counter c;
        CHECK(c.issue(site, v.old) == ok);
        u32 eax = c.address();
        CHECK(c.change(site, c, eax, v.dir, eax) == ok);
        CHECK(eax == v.next && word(c) == v.next);
        const auto back = v.dir == Delta::increment ? Delta::decrement : Delta::increment;
        CHECK(c.change(site, c, c.address(), back, eax) == ok);
        CHECK(eax == v.old && word(c) == v.old);
    }
}

void source_and_extent() {
    Counter a, b, never;
    constexpr u32 initial = 0xfedcba10u;
    CHECK(a.issue(site, initial) == ok && b.issue(site, initial) == ok);
    const auto p = a.address();
    CHECK(b.address() == p && word(a) == word(b)); // Identical VA and value, different issuers.

    // In unrelated synthetic RAM the pending return aliases exactly p and
    // the adjacent argument contains p. The matching numbers are not grants.
    const u32 sp = p + 4;
    GuestMemory other;
    CHECK(other.map_page(site, p, GuestMemory::Rights::read_write) == ok);
    CHECK(other.store(site, sp, p) == ok && other.store(site, sp - 4, initial) == ok);
    u32 arg{}, pending{};
    CHECK(other.load(site, sp, arg) == ok && arg == p);
    CHECK(other.load(site, sp - 4, pending) == ok && pending == initial);

    u32 eax = poison;
    for (auto dir : dirs) {
        CHECK(never.change(site, never, arg, dir, eax) == denied && eax == poison);
        CHECK(a.change(site, never, arg, dir, eax) == denied && eax == poison);
        CHECK(a.change(site, b, b.address(), dir, eax) == denied && eax == poison);
        CHECK(b.change(site, a, p, dir, eax) == denied && eax == poison);
        CHECK(word(a) == initial && word(b) == initial);
        for (u32 wrong : {sp, 0u, 1u, p - 1, p + 1, p + 2, p + 3, p + 8, p + 11, p + 12,
                          pending, 0xfffffffcu, 0xffffffffu}) {
            CHECK(a.change(site, a, wrong, dir, eax) == denied);
            CHECK(eax == poison && word(a) == initial);
        }
    }
    CHECK(a.retire(site) == ok);
    CHECK(a.change(site, a, p, Delta::decrement, eax) == denied && eax == poison);
    CHECK(b.change(site, a, p, Delta::decrement, eax) == denied);
    CHECK(eax == poison && word(b) == initial);
    CHECK(b.change(site, b, b.address(), Delta::decrement, eax) == ok);
    CHECK(eax == 0xfedcba0fu && word(b) == eax);
}

void undeclared_directions() {
    Counter c;
    constexpr u32 initial = 0x5d21a69cu;
    CHECK(c.issue(site, initial) == ok);
    u32 eax = poison;
    for (unsigned i = 0; i <= std::numeric_limits<u8>::max(); ++i) {
        const auto dir = static_cast<Delta>(i);
        if (dir == Delta::increment || dir == Delta::decrement) continue;
        CHECK(!changed(initial, dir));
        CHECK(c.change(site, c, c.address(), dir, eax) == denied);
        CHECK(eax == poison && word(c) == initial);
    }
    CHECK(c.withdraw(site, 4) == denied);
    CHECK(c.withdraw(site, std::numeric_limits<std::size_t>::max()) == denied);
    CHECK(word(c) == initial);
    CHECK(c.change(site, c, c.address(), Delta::increment, eax) == ok);
    CHECK(eax == 0x5d21a69du && word(c) == eax);
}

void withdrawn_bytes() {
    // All 15 nonempty holes, including noncontiguous holes and a missing most
    // significant byte with plausible low bits. A refusal must preserve BOTH
    // the previous EAX and every surviving byte/definition bit of the field.
    constexpr u32 before = 0xa5c34719u, after = 0xa5c3471au;
    for (unsigned holes = 1; holes != 16; ++holes) {
        Counter c;
        CHECK(c.issue(site, before) == ok);
        const u32 p = c.address();
        u32 eax = poison;
        CHECK(c.change(site, c, p, Delta::increment, eax) == ok && eax == after);
        for (unsigned i = 0; i != 4; ++i)
            if (holes & (1u << i)) CHECK(c.withdraw(site, i) == ok);
        // A control outside the two declared directions is never a memory
        // operation. Its refusal must not vary with the readability of p.
        CHECK(c.change(site, c, p, static_cast<Delta>(0xff), eax) == denied && eax == after);
        for (auto dir : dirs) {
            CHECK(c.change(site, c, p, dir, eax) == GuestMemory::uninitialized);
            CHECK(eax == after);
            u32 missing = poison;
            CHECK(c.load(site, p, missing) == GuestMemory::uninitialized && missing == poison);
            for (unsigned i = 0; i != 4; ++i) {
                u8 out = 0xed;
                const auto s = c.load_byte(site, p + i, out);
                if (holes & (1u << i)) CHECK(s == GuestMemory::uninitialized && out == 0xed);
                else CHECK(s == ok && out == u8(after >> (8 * i)));
            }
        }
    }
}
} // namespace

int main() {
    publications();
    source_and_extent();
    undeclared_directions();
    withdrawn_bytes();
}
