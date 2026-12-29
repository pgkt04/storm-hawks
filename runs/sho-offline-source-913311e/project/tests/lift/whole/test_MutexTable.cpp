// Invented locations and thread labels. No dispatch, service or generated code.
#include "mutex_guest.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <variant>

namespace {
using Ram = pcode::GuestMemory;
using Rights = Ram::Rights;
using State = whole::mutex_guest::State;
using whole::anon_mutex::Table;
using whole::anon_mutex::WordSpace;
using pcode::Site;
using pcode::u8;
using pcode::u32;
constexpr auto ok = pcode::Status::ok;
constexpr Site setup{0x543, 0, Site::whole_instruction};
constexpr u32 cells = 0x71000, page = Ram::page_size, thread = 23;
constexpr u32 pc(u32 n) { return 0x3000 + 32*n; }
constexpr u32 save(u32 n) { return pc(n) + 12; }
constexpr u32 cell(u32 n) { return cells + 4*n; }
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "MutexTable:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

void cell_preflight() {
    Ram ram;
    State issuer{ram};
    CHECK(ram.map_page(setup, cells, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, cells + page, Rights::read) == ok);
    CHECK(ram.map_page(setup, cells + 2*page, Rights::write) == ok);
    CHECK(ram.map_page(setup, cells + 3*page, Rights::read_write, {}, 0, 3) == ok);
    CHECK(ram.store_partial(setup, cells + 3, {}, 1) == ok);
    u32 heap{};
    CHECK(pcode::GuestHeap::allocate(ram, setup, 4, heap) == ok);
    CHECK(ram.store(setup, heap, u32{0}) == ok);
    for (u32 address : {cells, cells + page, cells + 2*page, cells + 3*page, heap})
        CHECK(!issuer.create(ram, thread + 1, pc(0), save(0), address));
    CHECK(!ram.last_fault());
    CHECK(ram.store(setup, cells + 3, u8{0}) == ok);
    const auto first = issuer.create(ram, thread, pc(0), save(0), cell(0));
    CHECK(first && !issuer.witnessed(ram, thread, pc(0), save(0), cell(0)));
    CHECK(ram.store({save(0), 5, Site::whole_instruction}, cell(0), *first) == ok);
    CHECK(issuer.witnessed(ram, thread, pc(0), save(0), cell(0)));
}

void occupied_snapshots() {
    constexpr u32 base = WordSpace::band_end - 5*page;
    Ram mapped;
    CHECK(mapped.map_page(setup, base, Rights::read_write) == ok);
    CHECK(mapped.store(setup, base, u32{91}) == ok);
    Ram copied = mapped;
    Ram moved = std::move(mapped);
    for (auto* ram : {&copied, &moved}) {
        State blocked{*ram};
        CHECK(!blocked.ready(*ram));
        u32 retained{};
        CHECK(ram->load(setup, base, retained) == ok && retained == 91);
    }
    // A failed attempt to map a vacant snapshot must not poison its marker.
    CHECK(mapped.map_page(setup, base, Rights::read_write, {}, 0, 0) == Ram::oversized);
    State fresh{mapped};
    CHECK(fresh.ready(mapped));
    CHECK(mapped.reserve_page(setup, base) == Ram::alias);
}

void slots() {
    Ram ram;
    CHECK(ram.map_page(setup, cells, Rights::read_write) == ok);
    State issuer{ram};
    WordSpace separate;
    Table control{separate, thread};
    constexpr u32 count = Table::capacity;
    std::array<u32, count> words{};
    for (u32 i = 0; i < count; ++i) {
        if (i) CHECK(!issuer.create(ram, thread + 1, pc(i), save(i), cell(i)));
        const auto word = issuer.create(ram, thread, pc(i), save(i), cell(i));
        const auto reference = control.create(thread, 0, 0, 0);
        const auto* handle = std::get_if<Table::Handle>(&reference);
        CHECK(handle && word && *word == handle->word());
        words[i] = *word;
        CHECK(!issuer.witnessed(ram, thread, pc(i), save(i), cell(i)));
        CHECK(!issuer.create(ram, thread, pc(i), save(i), cell(i)));
    }
    CHECK(!issuer.create(ram, thread, pc(count), save(count), cell(count)));
    // Commit in reverse order. Retiring a witness is not a slot release.
    for (u32 i = count; i-- > 0;)
        CHECK(ram.store({save(i), 5, Site::whole_instruction}, cell(i), words[i]) == ok);
    constexpr u32 middle = count / 2;
    CHECK(issuer.witnessed(ram, thread, pc(middle), save(middle), cell(middle)));
    CHECK(ram.store({save(middle), 5, Site::whole_instruction}, cell(middle), words[middle]) == ok);
    CHECK(!issuer.create(ram, thread, pc(count), save(count), cell(count)));
    for (u32 i = 0; i < count; ++i)
        CHECK(issuer.witnessed(ram, thread, pc(i), save(i), cell(i)) == (i != middle));
}
} // namespace

int main() {
    cell_preflight();
    occupied_snapshots();
    slots();
}
