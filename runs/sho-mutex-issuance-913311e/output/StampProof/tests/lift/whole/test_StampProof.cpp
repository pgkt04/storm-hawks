// Invented addresses, sites and bytes only. No client, instruction or service.
#include "guest_heap.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <utility>

namespace {
using namespace pcode;
using Ram = GuestMemory;
using Rights = Ram::Rights;
constexpr auto ok = Status::ok;
constexpr Site save{0x5111, 5, Site::whole_instruction};
constexpr u32 page = Ram::page_size, edge = 4 * page, word = 0x5a5a5a5a;
constexpr std::array<u8, 4> same{0x5a, 0x5a, 0x5a, 0x5a};
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "StampProof:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

void map(Ram& ram, u32 base) {
    CHECK(ram.map_page(save, base, Rights::read_write) == ok);
}

bool seen(const Ram& ram, u32 cell) {
    return ram.witnessed_word(cell, save.va, word);
}

void arm(Ram& ram, u32 cell) {
    CHECK(ram.can_watch_word(cell));
    ram.watch_word(cell, save.va, word);
    CHECK(!ram.can_watch_word(cell) && !seen(ram, cell));
}

void issue(Ram& ram, u32 cell) {
    arm(ram, cell);
    CHECK(ram.store(save, cell, word) == ok && seen(ram, cell));
}

void spent(Ram& ram, u32 cell) {
    CHECK(!seen(ram, cell));
    CHECK(ram.store(save, cell, word) == ok);
    CHECK(!seen(ram, cell) && !ram.can_watch_word(cell));
}

void provenance() {
    Ram ram;
    map(ram, edge);
    CHECK(ram.store(save, edge, word) == ok); // preexisting bits confer no authority
    arm(ram, edge);
    CHECK(ram.check_word_store(save, edge) == ok && !seen(ram, edge));
    CHECK(ram.store(save, edge, word) == ok && seen(ram, edge));
    CHECK(!ram.witnessed_word(edge, save.va + 1, word));
    CHECK(!ram.witnessed_word(edge, save.va, word + 1));
    CHECK(!seen(ram, edge + 4));
    CHECK(ram.store_bytes(save, edge + 2, {}) == ok);
    CHECK(ram.store_partial(save, edge + 1, {}, 0) == ok && seen(ram, edge));
    CHECK(ram.store(save, edge, word) == ok); // identical scalar replay
    spent(ram, edge);

    u32 at = edge;
    for (Site wrong : {Site{save.va + 1, 5, save.op}, Site{save.va, 4, save.op}, Site{save.va, 5, 0}}) {
        at += 4;
        arm(ram, at);
        CHECK(ram.store(wrong, at, word) == ok);
        spent(ram, at);
    }
    arm(ram, edge + 16);
    CHECK(ram.store(save, edge + 16, word + 1) == ok);
    spent(ram, edge + 16);
    arm(ram, edge + 20);
    CHECK(ram.store_bytes(save, edge + 20, same) == ok);
    spent(ram, edge + 20);
    arm(ram, edge + 24);
    CHECK(ram.store_partial(save, edge + 24, same, same.size()) == ok);
    spent(ram, edge + 24);
    arm(ram, edge + 28);
    CHECK(ram.store(save, edge + 28, std::uint64_t{word}) == ok);
    spent(ram, edge + 28);
}

// All bytes remain identical. Sweep both sides of a page boundary, including
// writes touching several slots and writes ending exactly before a slot.
void overlaps() {
    constexpr u32 lo = edge - 12, hi = edge + 24;
    Ram::Bytes16 packed;
    packed.fill(0x5a);
    for (u32 at = edge - 8; at <= edge + 4; ++at) {
        for (u32 width : {1u, 2u, 4u, 8u, 16u}) {
            Ram ram;
            map(ram, edge - page);
            map(ram, edge);
            for (u32 p = lo; p < hi; p += 4) issue(ram, p);
            CHECK(ram.check_word_store(save, at) == ok);
            Ram::Bytes16 read{};
            CHECK(ram.load(save, at, read) == ok && read == packed);
            switch (width) {
            case 1: CHECK(ram.store(save, at, u8{0x5a}) == ok); break;
            case 2: CHECK(ram.store(save, at, u16{0x5a5a}) == ok); break;
            case 4: CHECK(ram.store(save, at, word) == ok); break;
            case 8: CHECK(ram.store(save, at, std::uint64_t{0x5a5a5a5a5a5a5a5a}) == ok); break;
            default: CHECK(ram.store_bytes(save, at, packed) == ok); break;
            }
            for (u32 p = lo; p < hi; p += 4) {
                const bool untouched = at + width <= p || p + 4 <= at;
                CHECK(seen(ram, p) == untouched);
                CHECK(!ram.can_watch_word(p));
            }
        }
    }
}

void withdrawn_suffix() {
    Ram ram;
    map(ram, edge - page);
    map(ram, edge);
    issue(ram, edge - 4);
    issue(ram, edge);
    arm(ram, edge + 4);
    issue(ram, edge + 8);
    // The prefix writes only the left page. The right page loses definitions
    // without receiving a single byte, including just one byte of an armed slot.
    CHECK(ram.store_partial(save, edge - 4, same, 9) == ok);
    u32 value{};
    CHECK(ram.load(save, edge - 4, value) == ok && value == word);
    CHECK(ram.load(save, edge, value) == Ram::uninitialized);
    CHECK(ram.load(save, edge + 4, value) == Ram::uninitialized);
    spent(ram, edge - 4);
    spent(ram, edge);
    spent(ram, edge + 4);
    CHECK(seen(ram, edge + 8));
    CHECK(ram.store_partial(save, edge + 11, {}, 1) == ok);
    spent(ram, edge + 8);
}

void refused_writes() {
    Ram ram;
    map(ram, edge - page);
    issue(ram, edge - 4);
    arm(ram, edge - 8);
    CHECK(ram.map_page(save, edge - page, Rights::read_write) == Ram::alias);
    CHECK(ram.reserve_page(save, edge - page) == Ram::alias);
    CHECK(ram.check_word_store(save, edge - 1) == Ram::unmapped);
    CHECK(ram.map_page(save, edge, Rights::read) == ok);
    CHECK(ram.check_word_store(save, edge - 4) == ok);
    CHECK(ram.check_word_store(save, edge - 1) == Ram::denied);
    CHECK(ram.store(save, edge - 1, u16{}) == Ram::denied);
    CHECK(ram.store_bytes(save, edge - 8, Ram::Bytes16{}) == Ram::denied);
    CHECK(ram.store_partial(save, edge - 8, same, 9) == Ram::denied);
    CHECK(ram.store_partial(save, edge - 4, same, 3) == Ram::oversized);
    u32 value{};
    CHECK(ram.load(save, edge - 4, value) == ok && value == word && seen(ram, edge - 4));
    CHECK(ram.load(save, edge - 8, value) == ok && value == 0 && !seen(ram, edge - 8));
    CHECK(ram.store(save, edge - 8, word) == ok && seen(ram, edge - 8));

    constexpr u32 last = UINT32_MAX - 3;
    map(ram, UINT32_MAX - page + 1);
    issue(ram, last);
    CHECK(ram.store(save, last, std::uint64_t{}) == Ram::wrap);
    CHECK(ram.store_bytes(save, last + 1, same) == Ram::wrap);
    CHECK(ram.store_partial(save, last, same, 5) == Ram::wrap && seen(ram, last));
    CHECK(ram.store(save, UINT32_MAX, u8{0x5a}) == ok);
    spent(ram, last);
}

void eligibility() {
    Ram ram;
    CHECK(ram.map_page(save, edge, Rights::read_write, {}, 1, 15) == ok);
    CHECK(ram.map_page(save, edge + page, Rights::read) == ok);
    CHECK(ram.map_page(save, edge + 2 * page, Rights::write) == ok);
    CHECK(ram.reserve_page(save, edge + 3 * page) == ok);
    CHECK(ram.store_partial(save, edge + 7, {}, 1) == ok);
    CHECK(!ram.can_watch_word(edge) && !ram.can_watch_word(edge + 12));
    CHECK(!ram.can_watch_word(edge + 4) && !ram.can_watch_word(edge + 9));
    for (u32 i = 1; i <= 4; ++i) CHECK(!ram.can_watch_word(edge + i * page));
    CHECK(!ram.last_fault());
    CHECK(ram.store(save, edge + 7, u8{}) == ok && ram.can_watch_word(edge + 4));
    issue(ram, edge + 8);

    constexpr u32 boundary = GuestHeap::base;
    map(ram, boundary - page);
    issue(ram, boundary - 4);
    u32 heap{};
    CHECK(GuestHeap::allocate(ram, save, page, heap) == ok && heap == boundary);
    CHECK(ram.store(save, heap, word) == ok && !ram.can_watch_word(heap));
    CHECK(ram.store(save, heap - 1, u16{}) == Ram::denied);
    CHECK(ram.store_bytes(save, heap - 1, same) == Ram::denied);
    CHECK(ram.store_partial(save, heap - 4, same, 5) == Ram::denied);
    CHECK(GuestHeap::release(ram, save, heap) == ok && !ram.can_watch_word(heap));
    CHECK(seen(ram, boundary - 4) && seen(ram, edge + 8));
}

void distinct_slots() {
    Ram ram;
    map(ram, edge);
    for (u32 i = 0; i < 32; ++i) {
        const u32 at = edge + i * 4;
        CHECK(ram.can_watch_word(at));
        ram.watch_word(at, save.va + i, word + i);
        CHECK(!ram.can_watch_word(at));
        CHECK(ram.store(Site{save.va + i, 5, save.op}, at, word + i) == ok);
    }
    CHECK(!ram.can_watch_word(edge + 128));
    CHECK(ram.store(save, edge + 63, u16{}) == ok);
    for (u32 i = 0; i < 32; ++i) {
        const u32 at = edge + i * 4;
        CHECK(ram.witnessed_word(at, save.va + i, word + i) == (i != 15 && i != 16));
        CHECK(!ram.can_watch_word(at));
    }
    CHECK(!ram.can_watch_word(edge + 128));
}

void fresh(Ram& ram) {
    CHECK(!seen(ram, edge));
    CHECK(ram.can_watch_word(edge) && ram.can_watch_word(edge + 4));
    CHECK(ram.store(save, edge + 4, word) == ok && !seen(ram, edge + 4));
}

void snapshots() {
    Ram a;
    map(a, edge);
    issue(a, edge);
    arm(a, edge + 4);
    Ram copy(a);
    fresh(copy);
    issue(copy, edge);
    auto epoch = copy.snapshot_epoch();
    copy = a;
    CHECK(copy.snapshot_epoch() != epoch);
    fresh(copy);
    CHECK(seen(a, edge) && !a.can_watch_word(edge + 4));
    epoch = a.snapshot_epoch();
    Ram moved(std::move(a));
    CHECK(a.snapshot_epoch() != epoch && !seen(a, edge));
    fresh(moved);
    map(a, edge);
    fresh(a);
    issue(moved, edge);
    issue(a, edge);
    epoch = a.snapshot_epoch();
    a = std::move(moved);
    CHECK(a.snapshot_epoch() != epoch && !seen(moved, edge));
    fresh(a);
    issue(copy, edge);
    issue(a, edge);
    std::swap(a, copy);
    fresh(a);
    fresh(copy);
}
} // namespace

int main() {
    provenance();
    overlaps();
    withdrawn_suffix();
    refused_writes();
    eligibility();
    distinct_slots();
    snapshots();
}
