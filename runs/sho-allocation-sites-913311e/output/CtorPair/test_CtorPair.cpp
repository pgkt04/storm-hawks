// Invented arithmetic and host identities only. No instruction, service, guest
// register, guest memory access, actual caller address or frame is exercised.
#include "ctor_storage.hpp"
#include <cstdio>
#include <cstdlib>

namespace {
using namespace whole::ctor_pair::detail;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "CtorPair:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

void receipt_identity() {
    // Only addresses of these two blank hosts are used. All scalar inputs,
    // including the seven-row interval, are unrelated to the reviewed sites.
    const Machine one({}, 0x2000, 0x2800, 0x9000, 0xa000, 99);
    const Machine two({}, 0x2000, 0x2800, 0x9000, 0xa000, 99);
    const Stamp issued{&one, 3, 91, 57, 0x9180, 0xba10};
    const Stamp seen{&one, 3, 84, 57, 0x9180, 0xba10};
    CHECK(retained(issued, seen, 7));
    CHECK(!retained({}, seen, 7));
    CHECK(!retained(issued, seen, 6));
    CHECK(!retained(issued, seen, 8));
    for (const int delta : {-1, 1}) {
        auto off = seen;
        off.steps = delta < 0 ? 83 : 85;
        CHECK(!retained(issued, off, 7));
    }
    auto changed = seen;
    changed.issuer = &two;
    CHECK(!retained(issued, changed, 7));
    changed = seen;
    ++changed.epoch;
    CHECK(!retained(issued, changed, 7));
    changed = seen;
    changed.calls -= 2; // Same visible slots after an intervening call and return.
    CHECK(!retained(issued, changed, 7));
    changed = seen;
    changed.sp -= 12;
    CHECK(!retained(issued, changed, 7));
    changed = seen;
    changed.origin = 0xbdd0; // An unrelated, equally plausible allocation.
    CHECK(!retained(issued, changed, 7));
    auto empty = issued;
    empty.origin = changed.origin = 0;
    CHECK(!retained(empty, changed, 7));
    empty = issued;
    changed = seen;
    empty.issuer = changed.issuer = nullptr;
    CHECK(!retained(empty, changed, 7));
    empty = issued;
    changed = seen;
    empty.steps = 2;
    changed.steps = UINT64_MAX - 4;
    CHECK(!retained(empty, changed, 7));
}

void join_and_ranges() {
    constexpr Source rows[]{{0x110, 0x630, 0x2040}, {0x180, 0x440, 0x2070}, {0x1a0, 0x820, 0x2020}};
    for (const auto& i : rows) {
        for (const auto& j : rows) {
            const auto* match = binding(rows, i.wrapper, j.root);
            if (&i == &j) CHECK(match && match->base == i.base);
            else CHECK(!match);
        }
    }
    CHECK(!binding({}, 0x110, 0x630));
    CHECK(!binding(rows, 0x17f, 0x440));
    CHECK(!binding(rows, 0x1a1, 0x820));
    CHECK(!binding(rows, 0x100, 0x630));
    // Adjacent domains are legal; a one-byte collision at either end is not.
    CHECK(separate(315, 5, 320, 3));
    CHECK(separate(320, 3, 315, 5));
    CHECK(!separate(315, 5, 319, 3));
    CHECK(!separate(319, 3, 315, 5));
    CHECK(!separate(315, 5, 316, 1));
    CHECK(!separate(315, 5, 315, 5));
    CHECK(!separate(315, 0, 315, 5));
    CHECK(separate(UINT32_MAX - 2, 3, 5, 7));
    CHECK(!separate(UINT32_MAX - 2, 5, 5, 7));
    CHECK(!separate(5, 7, UINT32_MAX - 2, 5));
    CHECK(!separate(Word{UINT32_MAX} + 1, 1, 5, 7));
    CHECK(!separate(2, UINT64_MAX, 15, 5));
}
} // namespace

int main() {
    receipt_identity();
    join_and_ranges();
}
