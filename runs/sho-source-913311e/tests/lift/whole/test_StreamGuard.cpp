#include "guest_heap.hpp"
#include "stream_words.hpp"

#include <optional>
#include <span>
#include <string_view>
#include <type_traits>
#include <variant>

namespace {
using namespace whole;
using namespace pcode;
using namespace std::string_view_literals;
using T = StreamWords;
using D = T::Refusal;
using E = VfsError;
using R = VfsReader;
using Rights = GuestMemory::Rights;
constexpr auto ok = Status::ok;
constexpr Site site{0x1200, 6, Site::whole_instruction};
constexpr u32 name_at = 0x1000, key_at = 0x1080, mode_at = 0x1100, out = 0x1800;
constexpr auto path = "C:/Storm Hawks Sky Race/dev/game/paths.xml"sv;
constexpr auto key = "resources.xml"sv;
constexpr u8 module[]{0xa4, 0, 0x32, 0xfe};
constexpr u32 size = sizeof(module);
constexpr u8 resource[]{0x41, 0xaa};
constexpr VfsKey keys[]{{VfsOrigin::res, key, VfsApproval::data}};
constexpr R::Payload files[]{resource};
constexpr R catalog{keys, files};
static_assert(catalog.valid() && T::name_bytes == path.size());
static_assert(!std::is_copy_constructible_v<T> && !std::is_move_constructible_v<T>);
static_assert(!std::is_constructible_v<T, GuestMemory&, R::Payload, R>);
static_assert((T::word_budget - 1) * T::stride + T::file_bytes <= GuestMemory::page_size);
static_assert(T::window_begin >= 0x80000000 &&
              std::uint64_t{T::window_begin} + std::uint64_t{T::window_pages} * GuestMemory::page_size < UINT32_MAX);

template<class Result, class V>
bool is(const Result& result, V expected) {
    const auto* value = std::get_if<V>(&result);
    return value && *value == expected;
}
bool done(T::Update result) { return std::holds_alternative<std::monostate>(result); }

bool text(GuestMemory& ram, u32 address, std::string_view s, bool terminate = true) {
    const std::span bytes{reinterpret_cast<const u8*>(s.data()), s.size()};
    return ram.store_bytes(site, address, bytes) == ok &&
           (!terminate || ram.store(site, address + static_cast<u32>(s.size()), u8{0}) == ok);
}
bool seed(GuestMemory& ram) {
    return ram.map_page(site, 0x1000, Rights::read_write) == ok && text(ram, name_at, path) &&
           text(ram, key_at, key) && text(ram, mode_at, "rb") && ram.store(site, out, UINT64_MAX) == ok;
}
template<class V>
bool contains(GuestMemory& ram, u32 address, V expected) {
    V value{};
    return ram.load(site, address, value) == ok && value == expected;
}

// Zero is never a stream word, so it can denote a refused open here.
u32 open(T& table) {
    const auto result = table.open(site, name_at, mode_at);
    const auto* word = std::get_if<u32>(&result);
    return word ? *word : 0;
}
bool live(T& table, u32 word, u32 position = 0) { return word && is(table.tell(word), position); }
bool dead(T& table, u32 word) {
    return is(table.tell(word), D::bad_handle) && is(table.seek(word, 0, 0), D::bad_handle) &&
           is(table.seek(word, 0, 2), D::bad_handle) && is(table.read(site, out, size, 1, word), D::bad_handle) &&
           is(table.close(word), D::bad_handle);
}

template<class V>
bool refuses_access(GuestMemory& ram, u32 address) {
    V value{0x5a};
    return ram.load(site, address, value) == GuestMemory::denied && value == V{0x5a} &&
           ram.store(site, address, value) == GuestMemory::denied;
}
bool opaque(GuestMemory& ram, u32 word) {
    for (u32 i = 0; i < T::file_bytes; ++i) {
        if (!refuses_access<u8>(ram, word + i)) return false;
        if (i + 2 <= T::file_bytes && !refuses_access<u16>(ram, word + i)) return false;
        if (i + 4 <= T::file_bytes && !refuses_access<u32>(ram, word + i)) return false;
        if (i + 8 <= T::file_bytes && !refuses_access<std::uint64_t>(ram, word + i)) return false;
    }
    const u32 page = word / GuestMemory::page_size * GuestMemory::page_size;
    for (u32 i = 0; i < GuestMemory::page_size; ++i)
        if (!refuses_access<u8>(ram, page + i)) return false;
    return ram.store_bytes(site, word, module) == GuestMemory::denied &&
           ram.map_page(site, page, Rights::read_write) == GuestMemory::alias;
}

bool reservation() {
    GuestMemory ram;
    constexpr u32 page = 0x40000000;
    u32 block{}, moved{};
    if (ram.reserve_page(site, page + 4) != GuestMemory::bad_alignment || ram.reserve_page(site, page) != ok ||
        ram.reserve_page(site, page) != GuestMemory::alias || !opaque(ram, page) ||
        ram.map_page(site, 0x1000, Rights::read_write) != ok || ram.store(site, 0x1000, u32{7}) != ok ||
        ram.reserve_page(site, 0x1000) != GuestMemory::alias || !contains(ram, 0x1000, u32{7}) ||
        GuestHeap::allocate(ram, site, 8, block) != ok || ram.reserve_page(site, block) != GuestMemory::alias ||
        GuestHeap::release(ram, site, block) != ok || ram.reserve_page(site, block) != GuestMemory::alias) return false;
    // Neither a heap allocation nor a word crossing the edge can enter a reservation.
    const u32 next = block + GuestMemory::page_size;
    return ram.reserve_page(site, next) == ok && GuestHeap::allocate(ram, site, 8, moved) == GuestMemory::alias &&
           moved == 0 && ram.map_page(site, page - GuestMemory::page_size, Rights::read_write) == ok &&
           refuses_access<u32>(ram, page - 2);
}

bool admission() {
    GuestMemory ram;
    if (!seed(ram)) return false;
    T table{ram, module, catalog};
    T empty{ram, {}, catalog};
    // The catalog does admit this resource key; this table must not.
    if (!is(empty.open(site, name_at, mode_at), E::invalid_manifest) ||
        !is(table.open(site, key_at, mode_at), E::invalid_name) ||
        !is(table.open(site, 0, mode_at), E::invalid_name) || !is(table.open(site, name_at, 0), D::bad_mode) ||
        !is(table.open(site, 0x5000, mode_at), GuestMemory::unmapped) ||
        !is(table.open(site, name_at, 0x5000), GuestMemory::unmapped) ||
        !is(table.open(site, UINT32_MAX - 3, mode_at), GuestMemory::wrap)) return false;
    for (auto name : {"paths.xml"sv, "C:\\Storm Hawks Sky Race\\dev\\game\\paths.xml"sv,
                      "c:/Storm Hawks Sky Race/dev/game/paths.xml"sv, "C:/Storm Hawks Sky Race/dev/game/paths.xm"sv,
                      "C:/Storm Hawks Sky Race/dev/game/paths.xmlx"sv})
        if (!text(ram, out, name) || !is(table.open(site, out, mode_at), E::invalid_name)) return false;
    for (auto mode : {"r"sv, "wb"sv, "ab"sv, "r+b"sv, "rb+"sv, "RB"sv, ""sv})
        if (!text(ram, out, mode) || !is(table.open(site, name_at, out), D::bad_mode)) return false;
    // None of those refusals used a slot. Words are nonzero and pairwise distinct.
    const u32 a = open(table), b = open(table), c = open(table);
    return live(table, a) && live(table, b) && live(table, c) && a != b && b != c && a != c &&
           is(table.open(site, name_at, mode_at), D::full) && done(table.close(b)) && live(table, open(table)) &&
           dead(table, b);
}

bool opacity() {
    GuestMemory ram;
    if (!seed(ram)) return false;
    T table{ram, module, catalog};
    const u32 word = open(table);
    if (!word || !opaque(ram, word) || !live(table, word)) return false;
    // A word is not storage for its own stream, before or after close.
    if (!is(table.read(site, word, size, 1, word), GuestMemory::denied) || !live(table, word)) return false;
    // Forged words: null, small, misaligned, not yet issued, other pages, guest pointers.
    for (const u32 forged : {u32{0}, u32{1}, word - 1, word + 1, word + 2, word + T::stride,
                             word + T::file_bytes, word + GuestMemory::page_size, word ^ 0x80000000u,
                             name_at, out, UINT32_MAX})
        if (!dead(table, forged)) return false;
    return live(table, word) && contains(ram, out, UINT64_MAX) && done(table.close(word)) &&
           dead(table, word) && opaque(ram, word);
}

bool lifecycle() {
    GuestMemory ram;
    if (!seed(ram)) return false;
    T table{ram, module, catalog};
    const u32 word = open(table), other = open(table);
    if (!live(table, word) || !live(table, other) || !done(table.seek(word, 0, 2)) || !live(table, word, size) ||
        !live(table, other) || !is(table.seek(word, 0, 1), D::unsupported_seek) ||
        !is(table.seek(word, 1, 0), D::unsupported_seek) ||
        !is(table.read(site, out, size, 1, word), D::unsupported_read) || !done(table.seek(word, 0, 0)) ||
        !is(table.read(site, out, size - 1, 1, word), D::unsupported_read) ||
        !is(table.read(site, out, size + 1, 1, word), D::unsupported_read) ||
        !is(table.read(site, out, 1, size, word), D::unsupported_read) ||
        !is(table.read(site, out, size, 0, word), D::unsupported_read) ||
        !is(table.read(site, 0, size, 1, word), D::unsupported_read) ||
        !contains(ram, out, UINT64_MAX) || !live(table, word)) return false;
    if (!is(table.read(site, out, size, 1, word), u32{1}) || !live(table, word, size) || !live(table, other)) return false;
    for (u32 i = 0; i < size; ++i) if (!contains(ram, out + i, module[i])) return false;
    if (!contains(ram, out + size, UINT32_MAX) || !is(table.read(site, out, size, 1, word), D::unsupported_read) ||
        !done(table.close(word)) || !dead(table, word)) return false;
    // Guest changes to its copy never reach the payload; the other stream still works.
    return ram.store(site, out, u32{0}) == ok && is(table.read(site, out, size, 1, other), u32{1}) &&
           contains(ram, out, module[0]) && done(table.close(other)) && dead(table, other) && dead(table, word);
}

bool atomic_read() {
    GuestMemory ram;
    if (!seed(ram) || ram.map_page(site, 0x3000, Rights::read_write) != ok ||
        ram.map_page(site, 0x4000, Rights::read) != ok || ram.map_page(site, 0xfffff000, Rights::read_write) != ok)
        return false;
    T table{ram, module, catalog};
    const u32 word = open(table);
    if (!word) return false;
    const auto refuses = [&](u32 address, Status expected) {
        return ram.store(site, address, u16{0xcafe}) == ok &&
               is(table.read(site, address, size, 1, word), expected) &&
               contains(ram, address, u16{0xcafe}) && live(table, word);
    };
    if (!refuses(0x1ffe, GuestMemory::unmapped) || !refuses(0x3ffe, GuestMemory::denied) ||
        !refuses(0xfffffffe, GuestMemory::wrap)) return false;
    u32 first{}, second{};
    if (GuestHeap::allocate(ram, site, GuestMemory::page_size, first) != ok ||
        GuestHeap::allocate(ram, site, 8, second) != ok || second != first + GuestMemory::page_size ||
        !refuses(second - 2, GuestMemory::denied)) return false;
    u8 byte{};
    if (ram.load(site, second, byte) != GuestMemory::uninitialized) return false;
    // A failed read leaves the stream usable, and closable exactly once.
    return is(table.read(site, second, size, 1, word), u32{1}) && contains(ram, second + 3, module[3]) &&
           done(table.close(word)) && dead(table, word);
}

bool isolation() {
    GuestMemory ram, foreign_ram;
    if (!seed(ram) || !seed(foreign_ram)) return false;
    std::optional<T> table{std::in_place, ram, module, catalog};
    T foreign{foreign_ram, module, catalog};
    const u32 closed = open(*table), held = open(*table), alien = open(foreign);
    if (!closed || !held || !alien || alien == closed || alien == held || !dead(*table, alien) ||
        !dead(foreign, closed) || !dead(foreign, held)) return false;
    // Restoring RAM from while the stream was open does not reopen it.
    const GuestMemory saved = ram;
    if (!done(table->close(closed))) return false;
    ram = saved;
    if (!dead(*table, closed) || !live(*table, held) || !opaque(ram, closed)) return false;
    // Rebuild in the same storage over the same RAM, abandoning a live stream.
    table.emplace(ram, module, catalog);
    for (std::size_t i = 0; i < BootstrapFiles::capacity; ++i) {
        const u32 fresh = open(*table);
        if (!fresh || fresh == closed || fresh == held || fresh == alien || !opaque(ram, fresh)) return false;
    }
    return dead(*table, closed) && dead(*table, held) && live(foreign, alien) &&
           opaque(ram, held) && contains(ram, out, UINT64_MAX) && contains(foreign_ram, out, UINT64_MAX);
}

bool word_budget() {
    GuestMemory ram;
    if (!seed(ram)) return false;
    T table{ram, module, catalog};
    const u32 held = open(table);
    if (!held) return false;
    u32 last = held;
    for (u32 i = 1; i < T::word_budget; ++i) {
        const u32 word = open(table);
        if (word <= last || !live(table, word) || !done(table.close(word)) || !dead(table, word)) return false;
        last = word;
    }
    if (last / GuestMemory::page_size != held / GuestMemory::page_size || !opaque(ram, last)) return false;
    // No wrap to an earlier word, even when slots are free. Live streams continue.
    for (unsigned i = 0; i < 3; ++i)
        if (!is(table.open(site, name_at, mode_at), D::exhausted)) return false;
    return dead(table, last) && dead(table, held + T::stride) && is(table.read(site, out, size, 1, held), u32{1}) &&
           done(table.close(held)) && dead(table, held) && is(table.open(site, name_at, mode_at), D::exhausted);
}

bool collision() {
    GuestMemory ram, probe_ram;
    if (!seed(ram) || !seed(probe_ram)) return false;
    T probe{probe_ram, module, catalog};
    const u32 word = open(probe);
    if (!word) return false;
    // This test is single threaded: the next table takes the following page.
    const u32 next = (word / GuestMemory::page_size + 1) * GuestMemory::page_size;
    if (ram.map_page(site, next, Rights::read_write) != ok || ram.store(site, next, u32{0x12345678}) != ok) return false;
    T blocked{ram, module, catalog};
    return is(blocked.open(site, name_at, mode_at), GuestMemory::alias) && dead(blocked, next) &&
           contains(ram, next, u32{0x12345678}) && live(probe, word);
}

// Last: consumes every remaining page of this process.
bool window_budget() {
    for (u32 i = 0; i <= T::window_pages; ++i) {
        GuestMemory ram;
        if (!seed(ram)) return false;
        T table{ram, module, catalog};
        const auto result = table.open(site, name_at, mode_at);
        if (const auto* word = std::get_if<u32>(&result)) {
            if (*word < T::window_begin || *word - T::window_begin >= T::window_pages * GuestMemory::page_size)
                return false;
            continue;
        }
        T again{ram, module, catalog};
        return is(result, D::exhausted) && is(again.open(site, name_at, mode_at), D::exhausted);
    }
    return false;
}
}  // namespace

int main() {
    if (!admission()) return 1;
    if (!opacity()) return 2;
    if (!lifecycle()) return 3;
    if (!atomic_read()) return 4;
    if (!isolation()) return 5;
    if (!word_budget()) return 6;
    if (!collision()) return 7;
    if (!reservation()) return 8;
    if (!window_budget()) return 9;
    return 0;
}
