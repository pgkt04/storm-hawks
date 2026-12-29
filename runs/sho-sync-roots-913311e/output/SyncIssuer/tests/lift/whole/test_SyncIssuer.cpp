// Synthetic RAM metadata only. No frame, service, or guest instruction.
#include "mutex_guest.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <type_traits>
#include <variant>

namespace {
using Ram = pcode::GuestMemory;
using Rights = Ram::Rights;
using whole::anon_mutex::Table;
using whole::anon_mutex::WordSpace;
using whole::mutex_guest::Semaphore;
using whole::mutex_guest::State;
using pcode::Site;
using pcode::u8;
using pcode::u32;
constexpr auto ok = pcode::Status::ok;
constexpr u32 tid = 41, data = 0x35000, page = Ram::page_size;
constexpr Site setup{0x511, 0, Site::whole_instruction};
constexpr Site save(u32 pc) { return {pc, 5, Site::whole_instruction}; }
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "SyncIssuer:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

// A semaphore cannot authorize even the low-level mutex operations.
static_assert(!std::is_invocable_v<decltype(&Table::wait), Table&, u32, const Semaphore&, u32, u32>);
static_assert(!std::is_invocable_v<decltype(&Table::release), Table&, u32, const Semaphore&, u32>);
static_assert(!std::is_invocable_v<decltype(&Table::close), Table&, u32, const Semaphore&, u32>);

void cell_preflight() {
    Ram r;
    State s{r};
    CHECK(r.map_page(setup, data, Rights::read_write) == ok);
    CHECK(r.map_page(setup, data + page, Rights::read) == ok);
    CHECK(r.map_page(setup, data + 2*page, Rights::write) == ok);
    CHECK(r.map_page(setup, data + 3*page, Rights::read_write, {}, 1, page) == ok);
    u32 heap{};
    CHECK(pcode::GuestHeap::allocate(r, setup, 4, heap) == ok);
    CHECK(r.store(setup, heap, u32{0}) == ok);
    CHECK(r.store_partial(setup, data + 2, {}, 1) == ok);
    for (u32 at : {data, data + 5, data + page, data + 2*page, data + 3*page, data - page, heap})
        CHECK(!s.create_semaphore(r, tid + 1, 0x810, 0x820, at));
    CHECK(!r.last_fault());
    CHECK(r.store(setup, data + 2, u8{0}) == ok);
    const auto first = s.create_semaphore(r, tid, 0x810, 0x820, data);
    WordSpace space;
    Table comparison{space, tid};
    const auto reference = comparison.create(tid, 0, 0, 0);
    const auto* handle = std::get_if<Table::Handle>(&reference);
    CHECK(first && handle && *first == handle->word());
    u32 old = 1;
    CHECK(r.load(setup, data, old) == ok && !old);
    CHECK(r.load(setup, *first, old) == Ram::denied && !old);
    CHECK(r.store(save(0x820), data, *first) == ok);
    CHECK(s.witnessed_semaphore(r, tid, 0x810, 0x820, data));
}

void last_words() {
    constexpr u32 hi = 0xfffffffcu, lo = hi - 4;
    Ram r;
    CHECK(r.map_page(setup, hi - (page - 4), Rights::read_write) == ok);
    State s{r};
    const auto sem = s.create_semaphore(r, tid, 0x710, 0x720, hi);
    const auto mutex = s.create(r, tid, 0x730, 0x740, lo);
    CHECK(sem && mutex && *sem != *mutex);
    CHECK(r.store(save(0x740), lo, *mutex) == ok);
    // Failed wide stores touch neither a pending nor an established witness.
    CHECK(r.store(setup, hi, std::uint64_t{0}) == Ram::wrap);
    CHECK(r.store(save(0x720), hi, *sem) == ok);
    CHECK(r.store(setup, hi, std::uint64_t{0}) == Ram::wrap);
    CHECK(s.witnessed_semaphore(r, tid, 0x710, 0x720, hi));
    CHECK(s.witnessed(r, tid, 0x730, 0x740, lo));
    // A single identical wide write at the end of RAM spends both receipts.
    CHECK(r.store(setup, lo, (std::uint64_t{*sem} << 32) | *mutex) == ok);
    CHECK(!s.witnessed_semaphore(r, tid, 0x710, 0x720, hi));
    CHECK(!s.witnessed(r, tid, 0x730, 0x740, lo));
    CHECK(!r.can_watch_word(lo) && !r.can_watch_word(hi));
}

void scarce_watches() {
    Ram r;
    CHECK(r.map_page(setup, data, Rights::read_write) == ok);
    State s{r};
    // Watch capacity can be exhausted before the receipt array fills.
    for (u32 i = 0; i < 30; ++i) {
        const u32 cell = data + 32 + 4*i;
        CHECK(r.can_watch_word(cell));
        r.watch_word(cell, 0x900 + 8*i, i + 1);
    }
    const auto a = s.create(r, tid, 0x410, 0x420, data);
    CHECK(a && r.can_watch_word(data + 4));
    CHECK(!s.create_semaphore(r, tid + 1, 0x430, 0x440, data + 4));
    const auto b = s.create_semaphore(r, tid, 0x430, 0x440, data + 4);
    CHECK(b && !r.can_watch_word(data + 8));
    CHECK(!s.create_semaphore(r, tid, 0x450, 0x460, data + 8));
    CHECK(r.store(save(0x420), data, *a) == ok);
    CHECK(r.store(save(0x440), data + 4, *b) == ok);
    CHECK(s.witnessed(r, tid, 0x410, 0x420, data));
    CHECK(s.witnessed_semaphore(r, tid, 0x430, 0x440, data + 4));
    CHECK(r.store(setup, data, u32{0}) == ok);
    CHECK(!s.create(r, tid, 0x450, 0x460, data + 8));
    CHECK(!s.create_semaphore(r, tid, 0x450, 0x460, data + 8));
    CHECK(s.witnessed_semaphore(r, tid, 0x430, 0x440, data + 4));
}
} // namespace

int main() {
    cell_preflight();
    last_words();
    scarce_watches();
}
