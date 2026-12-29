// Synthetic storage only: no call dispatch or CRT inputs.
#include "guest_heap.hpp"

namespace {
using namespace pcode;
using H = GuestHeap;
using R = GuestMemory;
constexpr Site site{0x2345, 6, Site::whole_instruction};
constexpr auto ok = Status::ok;
constexpr u32 page = R::page_size, guard = 0xdeadbeef;
#define CHECK(x) do { if (!(x)) return __LINE__; } while (false)

int refusals() {
    R ram;
    u32 first{}, out = guard;
    CHECK(H::allocate(ram, site, 4, first) == ok);
    CHECK(ram.store(site, first, guard) == ok);
    const u32 origin = first + page;
    const auto refused = [&](H::Size n, u32 align, Status status, std::uint64_t at) {
        if (H::allocate_aligned(ram, site, n, align, out) != status || out != guard) return false;
        const auto f = ram.last_fault();
        return f && f->status == status && f->access == R::Access::heap &&
               f->site.va == site.va && f->site.op == site.op && f->site.length == site.length &&
               f->address == origin && f->size == std::min<std::uint64_t>(n.value_or(0), SIZE_MAX) &&
               f->failed_at == at && !H::storage_remaining(ram, origin);
    };
    for (u32 align : {0u, 1u, 4u, 8u, 15u, 17u, 32u, page, 0x80000010u})
        CHECK(refused(17, align, R::bad_alignment, origin));
    CHECK(refused({}, 16, H::unknown_size, origin));
    CHECK(refused(0, 16, H::zero_size, origin));
    constexpr auto top = std::uint64_t{1} << 32;
    CHECK(refused(top + 1, 16, R::wrap, top));
    CHECK(refused(top - origin + 1, 16, R::wrap, top));
    CHECK(refused(H::arena_bytes - page + 1, 16, H::exhausted, H::base + H::arena_bytes));

    // A collision on the final page must leave the first page available and
    // the original partial mapping intact, not silently skip the collision.
    CHECK(ram.map_page(site, origin + page, R::Rights::read_write, {}, 8, 12) == ok);
    CHECK(ram.store(site, origin + page + 8, u32{41}) == ok);
    CHECK(refused(page + 1, 16, R::alias, origin + page));
    CHECK(ram.load(site, origin, out) == R::unmapped && out == guard);
    CHECK(H::release_aligned(ram, site, origin) == H::invalid_origin);
    CHECK(H::allocate_aligned(ram, site, page, 16, out) == ok && out == origin);
    CHECK(H::release_aligned(ram, site, out) == ok);
    CHECK(ram.load(site, origin + page + 8, out) == ok && out == 41);
    CHECK(ram.load(site, first, out) == ok && out == guard);
    return 0;
}

int adjacent() {
    R ram;
    u32 left{}, p{}, out = guard;
    CHECK(H::allocate(ram, site, page, left) == ok);
    CHECK(H::allocate_aligned(ram, site, page + 3, 16, p) == ok && p == left + page && p % 16 == 0);
    CHECK(H::storage_remaining(ram, p) == page + 3 && !H::live_scalar_size(ram, p));
    CHECK(H::storage_remaining(ram, p + page) == 3 && !H::storage_remaining(ram, p + page + 3));
    CHECK(ram.load(site, p, out) == R::uninitialized && out == guard);
    CHECK(ram.store(site, p - 4, guard) == ok);
    CHECK(ram.store(site, p - 1, u32{0}) == R::denied);
    CHECK(ram.load(site, p - 4, out) == ok && out == guard);
    CHECK(ram.load(site, p, out) == R::uninitialized && out == guard);
    CHECK(ram.store(site, p + page, guard) == R::denied);
    u8 tail = 9;
    CHECK(ram.load(site, p + page + 2, tail) == R::uninitialized && tail == 9);
    CHECK(ram.store(site, p + page - 1, u32{123}) == ok);
    CHECK(ram.store(site, p + page + 3, tail) == R::denied);

    // Same-size resize must not bypass family lookup. Growing a *different*
    // C block must relocate it without annexing or copying the aligned tail.
    CHECK(H::resize(ram, site, p, page + 3, out) == H::aligned_c_origin && out == guard);
    CHECK(H::release(ram, site, p) == H::aligned_c_origin);
    CHECK(H::release_new_storage(ram, site, p) == H::aligned_c_origin);
    CHECK(H::release_new_array_storage(ram, site, p) == H::aligned_c_origin);
    CHECK(H::release_aligned(ram, site, left) == H::c_origin);
    u32 moved{};
    CHECK(H::resize(ram, site, left, 2 * page + 3, moved) == ok && moved == p + 2 * page);
    CHECK(ram.load(site, moved + page - 4, out) == ok && out == guard);
    CHECK(ram.load(site, moved + 2 * page - 1, out) == R::uninitialized && out == guard);
    CHECK(H::release_aligned(ram, site, p + page) == H::invalid_origin);
    CHECK(ram.load(site, p + page - 1, out) == ok && out == 123);
    CHECK(H::release_aligned(ram, site, p) == ok);
    CHECK(H::release_aligned(ram, site, p) == H::retired_origin);
    CHECK(ram.load(site, p + page, tail) == R::unmapped && tail == 9);
    CHECK(ram.load(site, moved + page - 4, out) == ok && out == guard);
    CHECK(H::release(ram, site, moved) == ok);
    return 0;
}
} // namespace

int main() {
    if (int line = refusals()) return line;
    return adjacent();
}
