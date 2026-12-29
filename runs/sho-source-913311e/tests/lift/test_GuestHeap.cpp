// Synthetic guest addresses only. Build against the patched guest_memory.hpp.
#include "guest_heap.hpp"

#include <array>

namespace {
using namespace pcode;
using H = GuestHeap;
using R = GuestMemory;
using A = R::Access;
using Rights = R::Rights;
constexpr auto ok = Status::ok;
constexpr Site site{0x1234, 6, Site::whole_instruction};
constexpr u32 page = R::page_size, base = H::base, guard = 0xdeadc0de;
#define CHECK(x) do { if (!(x)) return __LINE__; } while (false)

template<class T>
bool reads(R& ram, u32 address, T value) {
    T out{};
    return ram.load(site, address, out) == ok && out == value;
}

template<class T>
bool refused(R& ram, u32 address, Status status, T sentinel) {
    auto out = sentinel;
    return ram.load(site, address, out) == status && out == sentinel;
}

int refusals() {
    R ram;
    u32 p = guard;
    CHECK(H::release(ram, site, 0) == ok);
    CHECK(H::allocate(ram, site, std::nullopt, p) == H::unknown_size && p == guard);
    CHECK(H::resize(ram, site, 0, 0, p) == H::zero_size && p == guard);
    CHECK(H::allocate(ram, site, UINT64_MAX, p) == R::wrap && p == guard);
    CHECK(H::allocate(ram, site, UINT32_MAX, p) == R::wrap && p == guard);
    CHECK(H::allocate(ram, site, H::arena_bytes + 1, p) == H::exhausted && p == guard);
    CHECK(refused(ram, base, R::unmapped, guard));
    CHECK(ram.map_page(site, 0x1000, Rights::read_write) == ok);
    CHECK(H::release(ram, site, 0x1000) == H::invalid_origin);
    CHECK(H::resize(ram, site, 0x1000, 12, p) == H::invalid_origin && p == guard);
    CHECK(H::resize(ram, site, 0, 4, p) == ok && p == base);
    CHECK(ram.store(site, p, guard) == ok);
    u32 unchanged = guard;
    CHECK(H::release(ram, site, p + 1) == H::invalid_origin);
    CHECK(H::resize(ram, site, p + 1, 7, unchanged) == H::invalid_origin && unchanged == guard);
    CHECK(H::resize(ram, site, p, 0, unchanged) == H::zero_size && unchanged == guard);
    CHECK(H::resize(ram, site, p, {}, unchanged) == H::unknown_size && unchanged == guard);
    CHECK(H::resize(ram, site, p, UINT64_MAX, unchanged) == R::wrap && unchanged == guard);
    CHECK(reads(ram, p, guard));
    CHECK(H::release(ram, site, p) == ok);
    CHECK(refused(ram, p, R::unmapped, guard));
    CHECK(H::release(ram, site, p) == H::retired_origin);
    CHECK(H::resize(ram, site, p, 8, unchanged) == H::retired_origin && unchanged == guard);
    CHECK(ram.map_page(site, p, Rights::read_write) == R::alias);
    CHECK(H::allocate(ram, site, 4, unchanged) == ok && unchanged != p);
    CHECK(refused(ram, unchanged, R::uninitialized, guard));
    CHECK(reads(ram, u32{0x1000}, u32{0})); // trusted setup zero-tail behavior unchanged
    return 0;
}

int init_mask() {
    R ram;
    u32 p{};
    CHECK(H::allocate(ram, site, page + 3, p) == ok);
    // A writable preflight, even a split one, must not initialize anything.
    CHECK(ram.check_word_store(site, p + page - 2) == ok);
    CHECK(refused(ram, p + page - 2, R::uninitialized, guard));
    CHECK(ram.store(site, p + page - 2, u16{0x5137}) == ok);
    CHECK(refused(ram, p + page - 2, R::uninitialized, guard));
    auto f = ram.last_fault();
    CHECK(f && f->address == p + page - 2 && f->failed_at == p + page &&
          f->access == A::load && f->size == sizeof(u32) && f->site.va == site.va);
    CHECK(ram.store(site, p + page - 2, u32{0xaabbccdd}) == ok);
    CHECK(reads(ram, p + page - 2, u32{0xaabbccdd}));
    // The last destination byte falls in page padding. No partial write and
    // no new definition bits in the valid uninitialized neighboring bytes.
    constexpr std::array<u8, 8> seq{0, 1, 2, 3, 4, 5, 6, 7};
    CHECK(ram.store_bytes(site, p + page - 4, seq) == R::denied);
    CHECK(refused(ram, p + page - 4, R::uninitialized, u8{0x81}));
    CHECK(reads(ram, p + page - 2, u32{0xaabbccdd}));
    CHECK(refused(ram, p + page + 2, R::uninitialized, u8{0x81}));
    CHECK(refused(ram, p + page + 3, R::denied, u8{0x81}));
    CHECK(ram.store_bytes(site, p + page - 5, seq) == ok);
    CHECK(reads(ram, p + page - 5, std::uint64_t{0x0706050403020100}));
    // Byte-granular holes within a bitmap word are not filled by adjacent stores.
    CHECK(ram.store(site, p + 62, u16{0x1234}) == ok);
    CHECK(ram.store(site, p + 65, u8{0x56}) == ok);
    CHECK(refused(ram, p + 62, R::uninitialized, guard));
    CHECK(ram.last_fault()->failed_at == p + 64);
    CHECK(ram.store(site, p + 64, u8{0xab}) == ok);
    CHECK(reads(ram, p + 62, u32{0x56ab1234}));
    return 0;
}

int neighbors() {
    R ram;
    const std::array<u8, 1> tag{0x97};
    CHECK(ram.map_page(site, base + 2 * page, Rights::read, tag, 0, 1) == ok);
    u32 p = guard;
    CHECK(H::allocate(ram, site, 2 * page + 1, p) == R::alias && p == guard);
    CHECK(ram.last_fault()->failed_at == base + 2 * page);
    CHECK(refused(ram, base, R::unmapped, guard) && refused(ram, base + page, R::unmapped, guard));
    CHECK(H::allocate(ram, site, 4, p) == ok && p == base);
    CHECK(ram.store(site, p, guard) == ok);
    u32 out = guard;
    CHECK(H::resize(ram, site, p, 2 * page + 1, out) == R::alias && out == guard);
    CHECK(reads(ram, p, guard) && refused(ram, p + 4, R::denied, u8{1}));
    CHECK(refused(ram, p + page, R::unmapped, guard));
    CHECK(reads(ram, base + 2 * page, tag[0]));
    CHECK(ram.store(site, base + 2 * page, u8{0}) == R::denied);
    CHECK(H::resize(ram, site, p, page + 3, out) == ok && out == p);
    CHECK(reads(ram, p, guard));
    CHECK(refused(ram, p + 4, R::uninitialized, u8{1}));
    CHECK(refused(ram, p + page, R::uninitialized, u8{1}));
    CHECK(refused(ram, p + page + 3, R::denied, u8{1}));
    return 0;
}

int distinct_allocations() {
    R ram;
    u32 a{}, b{};
    CHECK(H::allocate(ram, site, page, a) == ok && H::allocate(ram, site, 8, b) == ok && b == a + page);
    CHECK(ram.store(site, b - 1, u8{0x93}) == ok && ram.store(site, b, u16{0x8742}) == ok);
    CHECK(refused(ram, b - 1, R::denied, u16{0}));
    CHECK(ram.store(site, b - 1, u16{0x4141}) == R::denied);
    CHECK(ram.check_word_store(site, b - 2) == R::denied);
    constexpr std::array<u8, 4> fill{1, 2, 3, 4};
    CHECK(ram.store_bytes(site, b - 2, fill) == R::denied);
    CHECK(refused(ram, b - 2, R::uninitialized, u8{1}));
    CHECK(reads(ram, b - 1, u8{0x93}) && reads(ram, b, u16{0x8742}));
    CHECK(H::release(ram, site, a) == ok && reads(ram, b, u16{0x8742}));
    return 0;
}

int shrink_move() {
    R ram;
    u32 a{}, other{}, out = guard;
    CHECK(H::allocate(ram, site, page + 65, a) == ok);
    CHECK(ram.store(site, a, guard) == ok);
    CHECK(ram.store(site, a + page + 61, u32{0x98765432}) == ok);
    CHECK(H::resize(ram, site, a, page + 63, out) == ok && out == a);
    CHECK(refused(ram, a + page + 63, R::denied, u8{1}));
    CHECK(H::resize(ram, site, a, page + 65, out) == ok && out == a);
    CHECK(reads(ram, a + page + 61, u16{0x5432}));
    CHECK(refused(ram, a + page + 63, R::uninitialized, u8{1}));
    CHECK(refused(ram, a + page + 64, R::uninitialized, u8{1}));
    CHECK(H::allocate(ram, site, 8, other) == ok);
    CHECK(ram.store(site, other, u32{42}) == ok);
    CHECK(H::resize(ram, site, a, 2 * page + 1, out) == ok && out != a && out != other);
    CHECK(reads(ram, out, guard) && reads(ram, out + page + 61, u16{0x5432}));
    CHECK(refused(ram, out + 4, R::uninitialized, u8{1}));
    CHECK(refused(ram, out + page + 63, R::uninitialized, u8{1}));
    CHECK(refused(ram, out + page + 65, R::uninitialized, u8{1}));
    CHECK(refused(ram, out + 2 * page, R::uninitialized, u8{1}));
    CHECK(refused(ram, out + 2 * page + 1, R::denied, u8{1}));
    CHECK(refused(ram, a, R::unmapped, guard) && refused(ram, a + page, R::unmapped, guard));
    CHECK(H::release(ram, site, a) == H::retired_origin && reads(ram, other, u32{42}));
    CHECK(H::resize(ram, site, out, 2, a) == ok && a == out);
    CHECK(reads(ram, a, static_cast<u16>(guard)) && refused(ram, a + 2, R::denied, u8{1}));
    CHECK(refused(ram, a + page, R::unmapped, guard));
    // Existing image setup relies on deep-copyable RAM. A snapshot has an
    // independent ledger, page ownership, byte definitions and backing store.
    R snapshot = ram;
    CHECK(H::release(snapshot, site, other) == ok && reads(ram, other, u32{42}));
    CHECK(H::release(ram, site, a) == ok && reads(snapshot, a, static_cast<u16>(guard)));
    ram = std::move(snapshot); // installation used by image staging
    CHECK(reads(ram, a, static_cast<u16>(guard)) && H::release(ram, site, other) == H::retired_origin);
    CHECK(refused(snapshot, a, R::unmapped, guard));
    CHECK(H::release(snapshot, site, a) == H::invalid_origin);
    return 0;
}

int families() {
    R ram;
    u32 scalar = guard, array = guard, c = guard;
    CHECK(H::reserve_new_storage(ram, site, {}, scalar) == H::unknown_size && scalar == guard);
    CHECK(H::reserve_new_array_storage(ram, site, 0, array) == H::zero_size && array == guard);
    CHECK(H::reserve_new_storage(ram, site, 9, scalar) == ok);
    CHECK(H::reserve_new_array_storage(ram, site, 9, array) == ok && scalar != array);
    CHECK(refused(ram, scalar, R::uninitialized, guard) && refused(ram, array, R::uninitialized, guard));
    CHECK(ram.store(site, scalar, u32{57}) == ok && ram.store(site, array, u32{91}) == ok);
    CHECK(H::release(ram, site, scalar) == H::cpp_scalar_origin);
    CHECK(H::release(ram, site, array) == H::cpp_array_origin);
    CHECK(H::resize(ram, site, scalar, 8, c) == H::cpp_scalar_origin && c == guard);
    CHECK(H::resize(ram, site, array, 8, c) == H::cpp_array_origin && c == guard);
    CHECK(reads(ram, scalar, u32{57}) && reads(ram, array, u32{91}));
    CHECK(ram.store(site, scalar + 8, u8{1}) == ok && ram.store(site, array + 8, u8{2}) == ok);
    CHECK(refused(ram, scalar + 9, R::denied, u8{1}) && refused(ram, array + 9, R::denied, u8{1}));
    CHECK(H::allocate(ram, site, 1, c) == ok && H::release(ram, site, c) == ok);
    return 0;
}

int failed_move() {
    R ram;
    u32 a{}, b{}, out = guard;
    CHECK(H::allocate(ram, site, 2, a) == ok && H::allocate(ram, site, 1, b) == ok);
    CHECK(ram.store(site, a, u8{0x76}) == ok && ram.store(site, b, u8{0xa5}) == ok);
    CHECK(ram.map_page(site, b + 2 * page, Rights::write) == ok);
    CHECK(H::resize(ram, site, a, page + 1, out) == R::alias && out == guard);
    CHECK(reads(ram, a, u8{0x76}) && refused(ram, a + 1, R::uninitialized, u8{1}));
    CHECK(refused(ram, a + 2, R::denied, u8{1}));
    CHECK(reads(ram, b, u8{0xa5}) && refused(ram, b + page, R::unmapped, guard));
    CHECK(H::allocate(ram, site, 3, out) == ok && out == b + page);
    CHECK(H::release(ram, site, a) == ok && H::release(ram, site, b) == ok);
    return 0;
}
} // namespace

int main() {
    if (int line = refusals()) return line;
    if (int line = init_mask()) return line;
    if (int line = neighbors()) return line;
    if (int line = distinct_allocations()) return line;
    if (int line = shrink_move()) return line;
    if (int line = families()) return line;
    return failed_move();
}
