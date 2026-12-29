// Standalone issuer/RAM fixtures. All addresses, sites and threads are invented.
// These calls exercise metadata and scalar storage; they do not execute a guest.
#include "mutex_guest.hpp"

#include <array>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <type_traits>

namespace {
using pcode::Site;
using pcode::u8;
using pcode::u32;
using Ram = pcode::GuestMemory;
using State = whole::mutex_guest::State;
using Space = whole::anon_mutex::WordSpace;
using Semaphore = whole::mutex_guest::Semaphore;
using Mutex = whole::anon_mutex::Table::Handle;
static_assert(!std::is_constructible_v<Semaphore, u32> && !std::is_convertible_v<Semaphore, u32>);
static_assert(!std::is_constructible_v<Semaphore, Mutex> && !std::is_constructible_v<Mutex, Semaphore>);
static_assert(!std::is_constructible_v<Semaphore, Space&>); // holding a word issuer is not a create result
constexpr auto ok = pcode::Status::ok;
constexpr auto rw = Ram::Rights::read_write;
constexpr u32 data = 0x5b000, tid = 7, other_tid = 19;
constexpr Site setup{0x801, 0, Site::whole_instruction};
enum class Kind { mutex, sem };
constexpr Kind mutex = Kind::mutex, sem = Kind::sem;
constexpr Kind opposite(Kind kind) { return kind == sem ? mutex : sem; }
struct Key { u32 pc, save, cell; };
constexpr Key key(u32 n) { return {0x8010 + 32*n, 0x8020 + 32*n, data + 8*n}; }
constexpr Site writer(Key k) { return {k.save, 5, Site::whole_instruction}; }
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "IssuerProof:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

std::optional<u32> issue(Kind kind, State& s, Ram& r, Key k, u32 t = tid) {
    return kind == sem ? s.create_semaphore(r, t, k.pc, k.save, k.cell) : s.create(r, t, k.pc, k.save, k.cell);
}
bool seen(Kind kind, const State& s, const Ram& r, Key k, u32 t = tid) {
    return kind == sem ? s.witnessed_semaphore(r, t, k.pc, k.save, k.cell) : s.witnessed(r, t, k.pc, k.save, k.cell);
}
void map(Ram& r) { CHECK(r.map_page(setup, data, rw) == ok); }
u32 value(Ram& r, Key k) { u32 v{}; CHECK(r.load(setup, k.cell, v) == ok); return v; }
void save(Ram& r, Key k, u32 v) { CHECK(r.store(writer(k), k.cell, v) == ok); }

// A mutex and a semaphore from parallel snapshots can have exactly the same
// bits, labels, thread and valid store. Each snapshot attests only its own kind.
void equal_words() {
    constexpr auto a = key(0), orphan = key(1);
    Ram r, peer;
    map(r); map(peer);
    State s{r}, p{peer};
    const auto sw = issue(sem, s, r, a), mw = issue(mutex, p, peer, a);
    CHECK(sw && mw && *sw == *mw);
    save(peer, a, *mw);
    CHECK(seen(mutex, p, peer, a) && !seen(sem, p, peer, a));
    CHECK(!seen(sem, s, r, a) && !seen(sem, s, peer, a));
    save(r, a, *sw);
    CHECK(seen(sem, s, r, a) && !seen(mutex, s, r, a));
    CHECK(!seen(sem, p, r, a) && !seen(mutex, p, r, a));

    // A fully witnessed dword with no corresponding successful result is
    // stronger than incidental matching bytes, but neither family may use it.
    CHECK(r.can_watch_word(orphan.cell));
    r.watch_word(orphan.cell, orphan.save, *mw);
    CHECK(!issue(sem, s, r, orphan) && !issue(mutex, s, r, orphan));
    CHECK(value(r, orphan) == 0);
    save(r, orphan, *mw);
    CHECK(r.witnessed_word(orphan.cell, orphan.save, *mw));
    CHECK(!seen(sem, s, r, orphan) && !seen(mutex, s, r, orphan));
    CHECK(!issue(sem, s, r, orphan) && !issue(mutex, s, r, orphan));
    CHECK(seen(sem, s, r, a));
}

// Run in both directions: an outstanding receipt consumes its three roles
// globally, not only in the table for its kind. No refused operation may claim
// a thread, word, fresh role, or disturb another cell's armed watch.
void interleaved(Kind first) {
    const auto second = opposite(first);
    constexpr auto a = key(0), b = key(1), c = key(2);
    Ram r, control;
    map(r); map(control);
    State s{r}, ref{control};
    save(r, a, 0x8712);
    CHECK(!issue(second, s, r, a, other_tid) && value(r, a) == 0x8712 && r.can_watch_word(a.cell));
    save(r, a, 0);
    CHECK(!issue(second, s, r, a, 0));
    CHECK(!issue(second, s, r, {0, a.save, a.cell}, other_tid));
    CHECK(!issue(second, s, r, {a.pc, 0, a.cell}, other_tid));
    CHECK(!issue(second, s, r, {a.pc, a.save, 0}, other_tid));
    const auto aw = issue(first, s, r, a);
    CHECK(aw && aw == issue(mutex, ref, control, a));
    CHECK(!seen(first, s, r, a) && !seen(second, s, r, a));
    CHECK(!issue(second, s, r, a));
    for (Key collision : {Key{a.pc, b.save, b.cell}, Key{b.pc, a.save, b.cell}, Key{b.pc, b.save, a.cell}}) {
        CHECK(!issue(first, s, r, collision) && !issue(second, s, r, collision));
    }
    CHECK(!issue(second, s, r, b, other_tid) && !issue(second, s, control, b));
    CHECK(r.can_watch_word(b.cell) && value(r, b) == 0);
    const auto bw = issue(second, s, r, b), cw = issue(first, s, r, c);
    CHECK(bw && bw == issue(mutex, ref, control, b));
    CHECK(cw && cw == issue(mutex, ref, control, c));
    CHECK(*aw != *bw && *aw != *cw && *bw != *cw);
    CHECK(*bw > Space::band_begin && *bw < Space::band_end && !(*bw % 4));
    CHECK(!seen(first, s, r, a) && !seen(second, s, r, b));
    save(r, b, *bw); save(r, c, *cw); save(r, a, *aw);
    CHECK(seen(first, s, r, a) && seen(second, s, r, b) && seen(first, s, r, c));
    CHECK(!seen(second, s, r, a) && !seen(first, s, r, b) && !seen(second, s, r, c));
    CHECK(!seen(first, s, r, a, other_tid) && !seen(second, s, r, b, 0));
    for (Key crossed : {Key{a.pc, a.save, b.cell}, Key{a.pc, b.save, a.cell}, Key{b.pc, a.save, a.cell}})
        CHECK(!seen(first, s, r, crossed) && !seen(second, s, r, crossed));
    // Modify one interior byte, then put back a full correct dword. The first
    // receipt is spent forever; its neighboring receipts remain valid.
    CHECK(r.store(setup, a.cell + 1, static_cast<u8>((*aw >> 8) ^ 0x80u)) == ok);
    CHECK(value(r, a) != *aw && !seen(first, s, r, a));
    save(r, a, *aw);
    CHECK(value(r, a) == *aw && !seen(first, s, r, a) && !seen(second, s, r, a));
    save(r, a, 0);
    CHECK(!issue(first, s, r, a) && !issue(second, s, r, a));
    constexpr auto fresh = key(3);
    for (Key dead_role : {Key{a.pc, fresh.save, fresh.cell}, Key{fresh.pc, a.save, fresh.cell}})
        CHECK(!issue(first, s, r, dead_role) && !issue(second, s, r, dead_role));
    CHECK(r.can_watch_word(fresh.cell) && value(r, fresh) == 0);
    CHECK(seen(second, s, r, b) && seen(first, s, r, c));
}

// Matching the dword is not the same as witnessing its exact scalar store.
// A wrong first write, even prior to any successful save, is terminal.
void rejected_saves() {
    for (unsigned mode = 0; mode < 4; ++mode) {
        constexpr auto a = key(0), b = key(1);
        Ram r;
        map(r);
        State s{r};
        const auto sw = issue(sem, s, r, a), mw = issue(mutex, s, r, b);
        CHECK(sw && mw && *sw != *mw);
        switch (mode) {
        case 0: {
            const auto raw = std::bit_cast<std::array<u8, sizeof(u32)>>(*sw);
            CHECK(r.store_bytes(writer(a), a.cell, raw) == ok && value(r, a) == *sw);
            break;
        }
        case 1: CHECK(r.store(writer(b), a.cell, *sw) == ok && value(r, a) == *sw); break;
        case 2: save(r, a, *mw); break;
        case 3: CHECK(r.store_partial(writer(a), a.cell, {}, sizeof(u32)) == ok); break;
        }
        CHECK(!seen(sem, s, r, a) && !seen(mutex, s, r, a));
        save(r, a, *sw); save(r, b, *mw);
        CHECK(value(r, a) == *sw && !seen(sem, s, r, a) && !seen(mutex, s, r, a));
        CHECK(seen(mutex, s, r, b) && !seen(sem, s, r, b));
    }
}

void reservation_and_capacity() {
    constexpr auto a = key(0);
    {
        Ram r;
        map(r);
        CHECK(r.reserve_page(setup, Space::band_end - Ram::page_size) == ok);
        State blocked{r};
        CHECK(!blocked.ready(r) && !issue(sem, blocked, r, a) && !issue(mutex, blocked, r, a));
        CHECK(value(r, a) == 0 && r.can_watch_word(a.cell));
        CHECK(!seen(sem, blocked, r, a) && !seen(mutex, blocked, r, a));
    }
    Ram r;
    map(r);
    State s{r};
    constexpr u32 n = whole::anon_mutex::Table::capacity;
    std::array<u32, n> words{};
    constexpr auto family = [](u32 i) { return (i == 1 || i == n-1) ? sem : mutex; };
    for (u32 i = 0; i < n; ++i) {
        const auto w = issue(family(i), s, r, key(i));
        CHECK(w);
        words[i] = *w;
        for (u32 j = 0; j < i; ++j) CHECK(words[j] != *w);
    }
    // All slots are armed but unsaved. A failed result gets no grant later,
    // even after an ordinary scalar save of the right bits at the right label.
    const auto spill = key(n);
    CHECK(!issue(sem, s, r, spill) && !issue(mutex, s, r, spill));
    save(r, spill, words[n-1]);
    CHECK(!seen(sem, s, r, spill) && !seen(mutex, s, r, spill));
    for (u32 i = n; i-- > 0;) save(r, key(i), words[i]);
    for (u32 i = 0; i < n; ++i)
        CHECK(seen(family(i), s, r, key(i)) && !seen(opposite(family(i)), s, r, key(i)));
    save(r, key(n-1), words[n-1]); // equal second store invalidates, never frees
    CHECK(!seen(sem, s, r, key(n-1)) && !issue(mutex, s, r, key(n+1)) && !issue(sem, s, r, key(n+1)));
}

void snapshot_reset() {
    constexpr auto a = key(0), b = key(1), c = key(2);
    Ram r;
    map(r);
    State old{r};
    const auto aw = issue(sem, old, r, a), bw = issue(mutex, old, r, b);
    CHECK(aw && bw);
    save(r, a, *aw); save(r, b, *bw);
    CHECK(seen(sem, old, r, a) && seen(mutex, old, r, b));
    const Ram copy(r);
    CHECK(!old.ready(copy) && !seen(sem, old, copy, a) && !seen(mutex, old, copy, b));
    const auto original = r.snapshot_epoch();
    r = copy;
    CHECK(r.snapshot_epoch() != original && value(r, a) == *aw && value(r, b) == *bw);
    State blocked{r};
    CHECK(!blocked.ready(r) && !old.ready(r) && !issue(sem, blocked, r, c));
    CHECK(!seen(sem, old, r, a) && !seen(mutex, old, r, b));
    CHECK(!issue(sem, old, r, c) && !issue(mutex, old, r, c));
    r = Ram{};
    map(r);
    State fresh{r};
    // Same RAM address and numeric words, now assigned to the opposite kinds.
    CHECK(aw == issue(mutex, fresh, r, a) && bw == issue(sem, fresh, r, b));
    save(r, a, *aw); save(r, b, *bw);
    CHECK(seen(mutex, fresh, r, a) && seen(sem, fresh, r, b));
    CHECK(!seen(sem, fresh, r, a) && !seen(mutex, fresh, r, b));
    CHECK(!seen(sem, old, r, a) && !seen(mutex, old, r, b));
    CHECK(!issue(sem, old, r, c) && !issue(mutex, old, r, c) && r.can_watch_word(c.cell));
}
} // namespace

int main() {
    equal_words();
    interleaved(mutex); interleaved(sem);
    rejected_saves();
    reservation_and_capacity();
    snapshot_reset();
}
