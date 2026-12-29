// Isolated guest-memory/issuer fixtures. All sites, cells and thread identifiers
// below are invented; none describe a client instruction, frame or constructor.
#include "anon_mutex.hpp"
#include "mutex_guest.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <type_traits>
#include <utility>
#include <variant>

namespace {
using Ram = pcode::GuestMemory;
using State = whole::mutex_guest::State;
using pcode::Site;
using pcode::Status;
using pcode::u8;
using pcode::u32;
constexpr auto ok = Status::ok;
constexpr auto rw = Ram::Rights::read_write;
constexpr Site setup{0x371, 0, Site::whole_instruction};
constexpr u32 page = Ram::page_size, begin = 0xd4000000, end = 0xd5000000;
constexpr u32 data = 0x4b000, tid = 37, other = 61;
struct Key { u32 pc, save, cell; };
constexpr Key a{0x2010, 0x2020, data + 4}, b{0x2110, 0x2120, data + 12},
              c{0x2210, 0x2220, data + 20};

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "TableProof:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

static_assert(!std::is_copy_constructible_v<State> && !std::is_copy_assignable_v<State>);
static_assert(!std::is_move_constructible_v<State> && !std::is_move_assignable_v<State>);
static_assert(std::is_nothrow_constructible_v<State, Ram&>);

std::optional<u32> issue(State& s, Ram& r, u32 thread, Key k) {
    return s.create(r, thread, k.pc, k.save, k.cell);
}
bool seen(const State& s, const Ram& r, u32 thread, Key k) {
    return s.witnessed(r, thread, k.pc, k.save, k.cell);
}
void write(Ram& r, Key k, u32 word) {
    CHECK(r.store({k.save, 5, Site::whole_instruction}, k.cell, word) == ok);
}
u32 value(Ram& r, u32 at) {
    u32 out = 0x76543210;
    CHECK(r.load(setup, at, out) == ok);
    return out;
}
void map_cells(Ram& r) { CHECK(r.map_page(setup, data, rw) == ok); }
void check_fault(const Ram& r, const Ram::Fault& f) {
    const auto actual = r.last_fault();
    CHECK(actual && actual->status == f.status && actual->address == f.address &&
          actual->failed_at == f.failed_at && actual->access == f.access && actual->size == f.size &&
          actual->site.va == f.site.va && actual->site.op == f.site.op && actual->site.length == f.site.length);
}

void band_edges() {
    Ram r;
    map_cells(r);
    // Adjacent mappings already present must not preclude the reservation.
    CHECK(r.map_page(setup, begin - page, rw) == ok);
    CHECK(r.map_page(setup, end, rw) == ok);
    State s{r};
    CHECK(s.ready(r));
    CHECK(r.store(setup, begin - 1, u8{0x51}) == ok);
    CHECK(r.store(setup, end, u8{0x52}) == ok);
    CHECK(r.reserve_page(setup, begin - 2*page) == ok);
    CHECK(r.reserve_page(setup, end + page) == ok);
    // Check both ingress paths; middle and last are outside the tiny subset of
    // words that actually get emitted, but must still be reserved.
    for (const auto at : {begin, begin + page, begin + (end - begin)/2, end - page}) {
        CHECK(r.map_page(setup, at, rw) == Ram::alias);
        CHECK(r.reserve_page(setup, at) == Ram::alias);
    }
    const auto word = issue(s, r, tid, a);
    CHECK(word && *word >= begin && *word < end && (*word & 3u) == 0);
    u32 old = 0xa3b2c1d0;
    CHECK(r.load(setup, *word, old) == Ram::denied && old == 0xa3b2c1d0);
    CHECK(r.store(setup, *word, u32{0x13579bdf}) == Ram::denied);
    // A transfer that merely enters the band still fails atomically. The low
    // boundary cuts off its suffix; the high boundary cuts off its prefix.
    constexpr std::array<u8, 2> bytes{0xe8, 0xf9};
    for (const auto at : {begin-1, end-1}) {
        CHECK(r.store_bytes(setup, at, bytes) == Ram::denied);
        CHECK(r.check_word_store(setup, at) == Ram::denied);
        CHECK(r.load(setup, at, old) == Ram::denied && old == 0xa3b2c1d0);
    }
    u8 adjacent{};
    CHECK(r.load(setup, begin-1, adjacent) == ok && adjacent == 0x51);
    CHECK(r.load(setup, end, adjacent) == ok && adjacent == 0x52);
    CHECK(!seen(s, r, tid, a) && value(r, a.cell) == 0);
    write(r, a, *word);
    CHECK(seen(s, r, tid, a));
}

void existing_overlaps() {
    // Both empty reservations and nonempty mappings count. Include a mapped
    // window exposing only the last byte; checking issued words cannot find it.
    for (const auto at : {begin, begin + 97*page, end - page}) {
        for (bool empty : {false, true}) {
            Ram r;
            map_cells(r);
            if (empty) {
                CHECK(r.reserve_page(setup, at) == ok);
            } else {
                CHECK(r.map_page(setup, at, rw, {}, page-1, page) == ok);
                CHECK(r.store(setup, at + page-1, u8{0xa9}) == ok);
            }
            u8 byte = 0;
            CHECK(r.load(setup, data - page, byte) == Ram::unmapped);
            CHECK(r.last_fault());
            const auto prior = *r.last_fault();
            State s{r};
            CHECK(!s.ready(r) && !issue(s, r, tid, a) && !seen(s, r, tid, a));
            check_fault(r, prior);
            CHECK(r.can_watch_word(a.cell) && value(r, a.cell) == 0);
            // Refusal must not leave a partial band or overwrite the old page.
            CHECK(r.map_page(setup, at == begin ? end - page : begin, rw) == ok);
            if (!empty) CHECK(r.load(setup, at + page-1, byte) == ok && byte == 0xa9);
            else CHECK(r.map_page(setup, at, rw) == Ram::alias);
        }
    }
}

void private_receipts() {
    Ram r, peer;
    map_cells(r); map_cells(peer);
    State s{r}, t{peer};
    CHECK(s.ready(r) && t.ready(peer) && !s.ready(peer) && !t.ready(r));
    const auto foreign = issue(t, peer, tid, a);
    CHECK(foreign);
    write(peer, a, *foreign);
    CHECK(seen(t, peer, tid, a));

    // Keep a real, copied receipt from a prior low-level table. Its WordSpace
    // outlives the copy, but the prior table has gone away. Even these bits
    // AND a genuine memory witness do not create a receipt in State.
    whole::anon_mutex::WordSpace old_space;
    const auto carried = [&] {
        using Table = whole::anon_mutex::Table;
        Table old_table{old_space, tid};
        const auto made = old_table.create(tid, 0, 0, 0);
        const auto* handle = std::get_if<Table::Handle>(&made);
        CHECK(handle);
        return *handle;
    }();
    CHECK(carried.word() == *foreign && r.can_watch_word(c.cell));
    r.watch_word(c.cell, c.save, carried.word());
    write(r, c, carried.word());
    CHECK(r.witnessed_word(c.cell, c.save, *foreign));
    CHECK(!seen(s, r, tid, c) && !seen(t, r, tid, c));
    // Nonzero cell without a watch must also fail, without changing bytes or
    // claiming this first attempted thread. Retrying may use a different thread.
    write(r, b, *foreign);
    u8 missing{};
    CHECK(r.load(setup, data - 2*page, missing) == Ram::unmapped && r.last_fault());
    const auto prior = *r.last_fault();
    CHECK(!issue(s, r, other, b) && value(r, b.cell) == *foreign);
    CHECK(r.can_watch_word(b.cell));
    CHECK(!issue(s, r, other, c) && !issue(s, peer, other, a));
    CHECK(!issue(s, r, 0, a));
    CHECK(!issue(s, r, other, {0, a.save, a.cell}));
    CHECK(!issue(s, r, other, {a.pc, 0, a.cell}));
    CHECK(!issue(s, r, other, {a.pc, a.save, 0}));
    CHECK(!issue(s, r, other, {a.pc, a.save, a.cell + 1}));
    CHECK(!issue(s, r, other, {a.pc, a.save, data - page}));
    check_fault(r, prior);
    CHECK(r.can_watch_word(a.cell) && value(r, a.cell) == 0);

    const auto first = issue(s, r, tid, a);
    // Independent deterministic WordSpaces issue the same number. Neither the
    // sibling's observation nor a pending local issuance authenticates a store.
    CHECK(first && *first == *foreign && !seen(s, r, tid, a));
    CHECK(!seen(s, peer, tid, a) && !seen(t, r, tid, a));
    CHECK(!seen(s, r, tid, c) && !issue(s, r, tid, a));
    write(r, a, *first);
    CHECK(seen(s, r, tid, a) && !seen(s, r, 0, a) && !seen(s, r, other, a));
    CHECK(!seen(s, r, tid, {b.pc, a.save, a.cell}));
    CHECK(!seen(s, r, tid, {a.pc, b.save, a.cell}));
    CHECK(!seen(s, r, tid, {a.pc, a.save, b.cell}));
    CHECK(!seen(t, r, tid, a) && !seen(s, peer, tid, a));

    // A previous refusal didn't reserve b. An identical re-store at a is an
    // overlapping write, not a reusable receipt, even after restoring zero.
    write(r, b, 0);
    CHECK(!issue(s, r, other, b) && !issue(s, r, 0, b));
    CHECK(!issue(s, r, tid, {a.pc, b.save, b.cell}));
    CHECK(!issue(s, r, tid, {b.pc, a.save, b.cell}));
    CHECK(seen(s, r, tid, a) && r.can_watch_word(b.cell));
    write(r, a, *first);
    CHECK(!seen(s, r, tid, a) && value(r, a.cell) == *first);
    write(r, a, 0);
    CHECK(!issue(s, r, tid, {b.pc, b.save, a.cell}) && !issue(s, r, tid, a));
    const auto second = issue(s, r, tid, b), control = issue(t, peer, tid, b);
    CHECK(second && control && *second != *first && *second == *control);
    write(r, b, *second);
    CHECK(seen(s, r, tid, b) && !seen(s, r, tid, a) && !seen(s, r, tid, c));
}

void replacement() {
    Ram r;
    map_cells(r);
    std::optional<State> holder;
    auto& s = holder.emplace(r);
    const auto word = issue(s, r, tid, a);
    CHECK(word);
    write(r, a, *word);
    CHECK(seen(s, r, tid, a));
    // Distinct object, identical bytes and (possibly) equal numeric epoch.
    // Creating a copy must not revoke the source.
    Ram saved(r);
    CHECK(value(saved, a.cell) == *word && !saved.witnessed_word(a.cell, a.save, *word));
    CHECK(!s.ready(saved) && !seen(s, saved, tid, a) && !issue(s, saved, tid, b));
    CHECK(s.ready(r) && seen(s, r, tid, a));
    State copied{saved}, competing{r};
    CHECK(!copied.ready(saved) && !issue(copied, saved, tid, b));
    CHECK(!competing.ready(r) && !seen(competing, r, tid, a) && !issue(competing, r, tid, b));
    CHECK(saved.map_page(setup, end - page, rw) == Ram::alias);
    CHECK(seen(s, r, tid, a));
    // Destroying the issuer in place must not reincarnate previously issued
    // words, even if the old watch is still attested on the unchanged RAM.
    auto& rebuilt = holder.emplace(r);
    CHECK(!rebuilt.ready(r) && !seen(rebuilt, r, tid, a) && !issue(rebuilt, r, tid, b));
    CHECK(value(r, a.cell) == *word);
}

void snapshot_epoch() {
    for (bool move : {false, true}) {
        Ram r;
        map_cells(r);
        State s{r};
        const auto word = issue(s, r, tid, a);
        CHECK(word);
        write(r, a, *word);
        CHECK(seen(s, r, tid, a));
        const auto original_epoch = r.snapshot_epoch();
        if (move) {
            Ram moved(std::move(r));
            CHECK(!s.ready(r) && !s.ready(moved));
            CHECK(!seen(s, r, tid, a) && !seen(s, moved, tid, a));
            CHECK(value(moved, a.cell) == *word && !moved.witnessed_word(a.cell, a.save, *word));
            CHECK(moved.reserve_page(setup, begin) == Ram::alias);
            r = std::move(moved);
        } else {
            const Ram copy(r);
            r = copy;
        }
        CHECK(original_epoch != r.snapshot_epoch() && value(r, a.cell) == *word);
        CHECK(!s.ready(r) && !seen(s, r, tid, a) && !issue(s, r, tid, b));
        CHECK(r.can_watch_word(b.cell));
        CHECK(r.map_page(setup, begin, rw) == Ram::alias);
        // A fresh RAM with a fresh epoch can be reissued to a new State, but
        // retaining this stale borrower must not let it adopt that universe.
        r = Ram{};
        map_cells(r);
        State fresh{r};
        CHECK(fresh.ready(r) && !s.ready(r));
        const auto same_number = issue(fresh, r, tid, a);
        CHECK(same_number && *same_number == *word);
        write(r, a, *same_number);
        CHECK(seen(fresh, r, tid, a) && !seen(s, r, tid, a) && !issue(s, r, tid, b));
    }
}
} // namespace

int main() {
    band_edges();
    existing_overlaps();
    private_receipts();
    replacement();
    snapshot_epoch();
}
