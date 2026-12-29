// Two adjacent, same-valued synthetic cells on different pages. A write may
// touch neither, one or both; only the exact scalar event can gain a witness.
#include "guest_memory.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using Ram = GuestMemory;
constexpr u32 seam = 0x45000, word = 0x3c3c3c3cu;
constexpr std::array<u32, 2> cells{seam - 4, seam};
constexpr std::array<Site, 2> sites{{{0x291, 5, Site::whole_instruction},
                                    {0x315, 5, Site::whole_instruction}}};
constexpr Site setup{};
constexpr auto ok = Status::ok;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "AliasStamp:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

Ram seed() {
    Ram ram;
    for (const auto base : {seam - Ram::page_size, seam})
        CHECK(ram.map_page(setup, base, Ram::Rights::read_write) == ok);
    // Mere possession of an identical dword can never seed a receipt.
    std::array<u8, 32> same;
    same.fill(0x3c);
    CHECK(ram.store_bytes(setup, seam - 8, same) == ok);
    return ram;
}

void arm(Ram& ram, unsigned witnessed) {
    for (unsigned i = 0; i != cells.size(); ++i) {
        CHECK(ram.can_watch_word(cells[i]));
        ram.watch_word(cells[i], sites[i].va, word);
        CHECK(!ram.witnessed_word(cells[i], sites[i].va, word));
        if (witnessed & (1u << i)) CHECK(ram.store(sites[i], cells[i], word) == ok);
    }
}

// Confirm pending, witnessed and revoked as observably different states.
// A revoked registration must never be reusable, even via the proper store.
void expect(Ram& ram, unsigned i, bool witnessed, bool pending) {
    const auto cell = cells[i];
    const auto site = sites[i];
    CHECK(ram.witnessed_word(cell, site.va, word) == witnessed);
    CHECK(!ram.can_watch_word(cell));
    CHECK(!ram.witnessed_word(cell, sites[1 - i].va, word));
    CHECK(!ram.witnessed_word(cell, site.va, word + 1));
    CHECK(ram.store(site, cell, word) == ok);
    CHECK(ram.witnessed_word(cell, site.va, word) == pending);
}

void byte_spans(const Ram& seed_ram) {
    std::array<u8, 16> payload;
    payload.fill(0x3c);
    for (unsigned before = 0; before != 4; ++before)
        for (u32 addr = seam - 8; addr <= seam + 4; ++addr)
            for (unsigned width = 0; width <= payload.size(); ++width) {
                Ram ram(seed_ram);
                arm(ram, before);
                CHECK(ram.store_bytes(sites[0], addr, std::span<const u8>(payload).first(width)) == ok);
                for (unsigned i = 0; i != cells.size(); ++i) {
                    const bool hit = width && addr < cells[i] + 4 && addr + width > cells[i];
                    const bool live = (before & (1u << i)) != 0;
                    expect(ram, i, !hit && live, !hit && !live);
                }
            }
}

// One attempt spans two witnessed words and then a denied suffix. Another
// commits the same bytes to the first word and only withdraws the second.
void partial_pair() {
    Ram ram;
    CHECK(ram.map_page(setup, seam - Ram::page_size, Ram::Rights::read_write) == ok);
    CHECK(ram.map_page(setup, seam, Ram::Rights::read_write, {}, 0, 8) == ok);
    arm(ram, 3);
    std::array<u8, 4> prefix;
    prefix.fill(0x3c);
    CHECK(ram.store_partial(sites[0], cells[0], prefix, 13) == Ram::denied);
    for (unsigned i = 0; i != cells.size(); ++i) {
        u32 out = 0;
        CHECK(ram.load(setup, cells[i], out) == ok && out == word);
        CHECK(ram.witnessed_word(cells[i], sites[i].va, word));
    }
    CHECK(ram.store_partial(sites[0], cells[0], prefix, 8) == ok);
    u32 out = 0;
    CHECK(ram.load(setup, cells[0], out) == ok && out == word);
    CHECK(ram.load(setup, cells[1], out) == Ram::uninitialized);
    for (unsigned i = 0; i != cells.size(); ++i) expect(ram, i, false, false);
}

void scalars(const Ram& seed_ram) {
    constexpr std::array<Site, 5> writes{{sites[0], sites[1],
        {sites[0].va, 4, Site::whole_instruction}, {sites[1].va, 5, 0},
        {sites[0].va + 1, 5, Site::whole_instruction}}};
    for (unsigned before = 0; before != 4; ++before)
        for (u32 addr = seam - 8; addr <= seam + 4; ++addr)
            for (const auto site : writes)
                for (const auto v : {word, word ^ 1u}) {
                    Ram ram(seed_ram);
                    arm(ram, before);
                    CHECK(ram.store(site, addr, v) == ok);
                    for (unsigned i = 0; i != cells.size(); ++i) {
                        const bool hit = addr < cells[i] + 4 && addr + 4 > cells[i];
                        const bool exact = addr == cells[i] && v == word && site.va == sites[i].va &&
                                           site.length == 5 && site.op == Site::whole_instruction;
                        const bool live = (before & (1u << i)) != 0;
                        expect(ram, i, (!hit && live) || (exact && !live), !hit && !live);
                    }
                }
}
} // namespace

int main() {
    const auto seed_ram = seed();
    byte_spans(seed_ram);
    scalars(seed_ram);
    partial_pair();
}
