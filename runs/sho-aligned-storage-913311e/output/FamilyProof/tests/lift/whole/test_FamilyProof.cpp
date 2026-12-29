// Invented reservations and bytes only. No host input, dispatch or generated rules.
#include "guest_heap.hpp"

#include <array>
#include <utility>

namespace {
using namespace pcode;
using H = GuestHeap;
using R = GuestMemory;
using u64 = std::uint64_t;
constexpr Site site{0x31, 2, Site::whole_instruction};
constexpr Site check{0x57, 1, Site::whole_instruction};
constexpr auto ok = Status::ok;
constexpr u32 page = R::page_size, guard = 0xdeadbabe;
#define CHECK(x) do { if (!(x)) return 1 + __LINE__ % 251; } while (false)

Status aligned(R& r, Site s, H::Size n, u32& p) {
    return H::allocate_aligned(r, s, n, 16, p);
}

struct Family {
    Status (*reserve)(R&, Site, H::Size, u32&);
    Status (*drop)(R&, Site, u32) noexcept;
    Status origin;
};
constexpr std::array<Family, 4> families{{
    {H::allocate, H::release, H::c_origin},
    {aligned, H::release_aligned, H::aligned_c_origin},
    {H::reserve_new_storage, H::release_new_storage, H::cpp_scalar_origin},
    {H::reserve_new_array_storage, H::release_new_array_storage, H::cpp_array_origin},
}};

bool fault(const R& r, Status reason, R::Access access, u32 address, std::size_t size, u64 at) {
    const auto f = r.last_fault();
    return f && f->status == reason && f->access == access && f->address == address &&
           f->size == size && f->failed_at == at && f->site.va == check.va &&
           f->site.op == check.op && f->site.length == check.length;
}

template<class T> bool reads(R& r, u32 p, T want) {
    T actual{};
    return r.load(site, p, actual) == ok && actual == want;
}

int family_matrix() {
    R r;
    constexpr u32 n = 35;
    std::array<u32, families.size()> p{};
    for (std::size_t i = 0; i < families.size(); ++i) {
        CHECK(families[i].reserve(r, site, n, p[i]) == ok && p[i]);
        CHECK(r.store(site, p[i], guard) == ok);
    }
    for (std::size_t i = 0; i < families.size(); ++i) {
        const auto& f = families[i];
        for (std::size_t j = 0; j < families.size(); ++j) {
            if (j == i) continue;
            CHECK(f.origin != families[j].origin);
            CHECK(families[j].drop(r, check, p[i]) == f.origin);
            CHECK(fault(r, f.origin, R::Access::heap, p[i], 0, p[i]));
        }
        u32 result = guard;
        // If a same-size fast path precedes ownership lookup, the other three
        // families incorrectly become valid realloc operands.
        if (f.origin == H::c_origin) {
            CHECK(H::resize(r, check, p[i], n, result) == ok && result == p[i]);
        } else {
            CHECK(H::resize(r, check, p[i], n, result) == f.origin && result == guard);
            CHECK(fault(r, f.origin, R::Access::heap, p[i], 0, p[i]));
        }
        CHECK(H::storage_remaining(r, p[i] + 16) == n - 16 && reads(r, p[i], guard));
        CHECK(H::live_scalar_size(r, p[i]) == (f.origin == H::cpp_scalar_origin ? n : 0));
        CHECK(f.drop(r, site, p[i]) == ok);
        for (const auto& other : families) {
            CHECK(other.drop(r, check, p[i]) == H::retired_origin);
            CHECK(fault(r, H::retired_origin, R::Access::heap, p[i], 0, p[i]));
            CHECK(other.drop(r, check, p[i] + 16) == H::invalid_origin);
        }
        result = guard;
        CHECK(H::resize(r, check, p[i], n, result) == H::retired_origin && result == guard);
        CHECK(H::storage_remaining(r, p[i]) == 0 && H::live_scalar_size(r, p[i]) == 0);
        CHECK(r.load(site, p[i], result) == R::unmapped && result == guard);
    }
    u32 from_null = 0;
    CHECK(H::resize(r, site, 0, n, from_null) == ok && from_null != 0);
    CHECK(H::release_aligned(r, check, from_null) == H::c_origin);
    CHECK(H::release_aligned(r, check, 0) == ok);
    CHECK(fault(r, H::c_origin, R::Access::heap, from_null, 0, from_null));
    CHECK(H::release(r, site, from_null) == ok);
    return 0;
}

int fork_and_replace() {
    R plain;
    R special = plain;
    constexpr u32 n = page + 3;
    u32 p{}, q{};
    CHECK(H::allocate(plain, site, n, p) == ok && aligned(special, site, n, q) == ok);
    CHECK(p == q && q && !(q % 16)); // same VA, different reservations
    CHECK(plain.store(site, p, u8{0x43}) == ok && special.store(site, q, u8{0x83}) == ok);
    CHECK(H::release_aligned(plain, check, q) == H::c_origin);
    CHECK(H::release(special, check, p) == H::aligned_c_origin);
    const auto old = plain.snapshot_epoch();
    plain = special;
    CHECK(plain.snapshot_epoch() != old && reads(plain, p, u8{0x83}));
    CHECK(H::release(plain, check, p) == H::aligned_c_origin);
    CHECK(plain.store(site, p + page, u8{0x42}) == ok);
    u8 out = 0x67;
    CHECK(special.load(site, q + page, out) == R::uninitialized && out == 0x67);
    for (u32 interior : {q + 16, q + page, q + n, q + 2 * page}) {
        CHECK(H::release_aligned(special, check, interior) == H::invalid_origin);
        CHECK(fault(special, H::invalid_origin, R::Access::heap, interior, 0, interior));
    }
    CHECK(H::release_aligned(special, site, q) == ok);
    CHECK(H::storage_remaining(special, q + page) == 0 && reads(plain, p + page, u8{0x42}));

    const auto before_move = plain.snapshot_epoch();
    R moved{std::move(plain)};
    CHECK(plain.snapshot_epoch() != before_move && H::storage_remaining(plain, p) == 0);
    CHECK(H::release_aligned(plain, check, p) == H::invalid_origin);
    CHECK(reads(moved, p + page, u8{0x42}) && H::storage_remaining(moved, p + page) == 3);
    CHECK(H::release(moved, check, p) == H::aligned_c_origin);
    CHECK(H::allocate(plain, site, n, q) == ok && q == p);
    CHECK(H::release_aligned(plain, check, q) == H::c_origin);

    const auto before_restore = plain.snapshot_epoch();
    plain = special; // replace a live C reservation with the aligned tombstone
    CHECK(plain.snapshot_epoch() != before_restore && H::release(plain, check, p) == H::retired_origin);
    for (const u32 origin : {p, p + page}) {
        CHECK(plain.map_page(check, origin, R::Rights::read_write) == R::alias);
        CHECK(plain.reserve_page(check, origin) == R::alias);
        CHECK(plain.load(check, origin, out) == R::unmapped && out == 0x67);
        CHECK(moved.reserve_page(check, origin) == R::alias);
    }
    CHECK(H::allocate(plain, site, 1, q) == ok && q >= p + n);
    CHECK(H::release_aligned(moved, site, p) == ok);
    return 0;
}

int definitions_and_edges() {
    R r;
    u32 p{}, neighbor{};
    CHECK(aligned(r, site, 2 * page, p) == ok && !(p % 16));
    CHECK(H::allocate(r, site, 5, neighbor) == ok && neighbor == p + 2 * page);
    CHECK(H::storage_remaining(r, p - 1) == 0 && H::storage_remaining(r, p + 1) == 2 * page - 1);
    CHECK(H::storage_remaining(r, neighbor - 1) == 1 && H::storage_remaining(r, neighbor) == 5);
    CHECK(H::storage_remaining(r, neighbor + 5) == 0 && H::storage_remaining(r, UINT32_MAX) == 0);
    // A known prefix does not make the unknown suffix of a word readable.
    u32 out = guard;
    CHECK(r.store(site, p + page - 2, u16{0xa1b2}) == ok);
    CHECK(r.load(check, p + page - 2, out) == R::uninitialized && out == guard);
    CHECK(fault(r, R::uninitialized, R::Access::load, p + page - 2, 4, p + page));
    CHECK(r.store(site, p + page, u16{0xc3d4}) == ok && reads(r, p + page - 2, u32{0xc3d4a1b2}));
    // Both halves of this second word are defined and writable, but not by
    // the same reservation. No partial store or borrowed definition may leak.
    CHECK(r.store(site, neighbor - 2, u16{0x5678}) == ok);
    CHECK(r.store(site, neighbor, u16{0x1234}) == ok);
    CHECK(r.load(check, neighbor - 2, out) == R::denied && out == guard);
    CHECK(fault(r, R::denied, R::Access::load, neighbor - 2, 4, neighbor));
    CHECK(r.store(check, neighbor - 2, guard) == R::denied);
    constexpr std::array<u8, 1> prefix{7};
    CHECK(r.store_partial(check, neighbor - 2, prefix, 4) == R::denied);
    CHECK(reads(r, neighbor - 2, u16{0x5678}) && reads(r, neighbor, u16{0x1234}));
    CHECK(H::release_aligned(r, site, p) == ok && reads(r, neighbor, u16{0x1234}));
    CHECK(H::storage_remaining(r, neighbor - 1) == 0 && H::storage_remaining(r, neighbor) == 5);
    return 0;
}

int retired_budget() {
    R r;
    u32 first{};
    CHECK(aligned(r, site, 1, first) == ok && first == H::base);
    CHECK(H::release_aligned(r, site, first) == ok);
    const u32 next = first + page, top = H::base + H::arena_bytes;
    const u32 available = top - next, last = top - page;
    constexpr std::array<u8, 1> seed{0x6f};
    CHECK(r.map_page(site, last, R::Rights::read, seed, 0, 1) == ok);
    // Exact fit must reach the collision; one extra byte must hit the virtual
    // budget first. No large successful allocation is needed for this test.
    const auto reject = [&](H::Size n, u32 alignment, Status reason, u64 at) {
        u32 out = guard;
        const auto sz = static_cast<std::size_t>(std::min<u64>(SIZE_MAX, n.value_or(0)));
        return H::allocate_aligned(r, check, n, alignment, out) == reason && out == guard &&
               fault(r, reason, R::Access::heap, next, sz, at);
    };
    for (u32 a : {0u, 1u, 8u, 15u, 17u, 32u, page, UINT32_MAX})
        CHECK(reject(1, a, R::bad_alignment, next));
    CHECK(reject(std::nullopt, 32, R::bad_alignment, next));
    CHECK(reject(std::nullopt, 16, H::unknown_size, next));
    CHECK(reject(0, 16, H::zero_size, next));
    CHECK(reject(available, 16, R::alias, last));
    CHECK(reject(available + 1, 16, H::exhausted, top));
    constexpr u64 address_space = u64{1} << 32;
    CHECK(reject(address_space - next, 16, H::exhausted, top));
    CHECK(reject(address_space - next + 1, 16, R::wrap, address_space));
    CHECK(reject(address_space + 1, 16, R::wrap, address_space));
    CHECK(reject(UINT64_MAX, 16, R::wrap, address_space));
    CHECK(H::storage_remaining(r, next) == 0 && H::storage_remaining(r, last) == 0);
    CHECK(H::release_aligned(r, check, next) == H::invalid_origin && reads(r, last, seed.front()));
    CHECK(r.store(check, last, u8{1}) == R::denied);
    u32 p = guard;
    CHECK(aligned(r, site, page + 1, p) == ok && p == next);
    CHECK(H::storage_remaining(r, p + page) == 1 && H::storage_remaining(r, p + page + 1) == 0);
    u8 untouched = 0xe1;
    CHECK(r.load(check, p + page, untouched) == R::uninitialized && untouched == 0xe1);
    CHECK(r.store(check, p + page + 1, u8{1}) == R::denied);
    return 0;
}
} // namespace

int main() {
    if (int n = family_matrix()) return n;
    if (int n = fork_and_replace()) return n;
    if (int n = definitions_and_edges()) return n;
    return retired_budget();
}
