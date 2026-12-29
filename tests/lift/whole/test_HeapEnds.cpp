// Synthetic guest RAM only. Exercise both C++ storage families, not call dispatch.
#include "guest_heap.hpp"

namespace {
using namespace pcode;
using H = GuestHeap;
using R = GuestMemory;
constexpr auto ok = Status::ok;
constexpr Site access{0x1000, 1, Site::whole_instruction};
constexpr Site drop{0x2000, 5, Site::whole_instruction};
constexpr u32 page = R::page_size, bytes = page + 7, trusted = 0x3000;
constexpr u32 marker = 0x12345678, guard = 0xdecafbad;
#define CHECK(x) do { if (!(x)) return __LINE__; } while (false)

bool fault(const R& ram, u32 ptr, Status reason) {
    const auto f = ram.last_fault();
    return f && f->status == reason && f->access == R::Access::heap &&
           f->address == ptr && f->failed_at == ptr && f->size == 0 &&
           f->site.va == drop.va && f->site.length == drop.length && f->site.op == drop.op;
}

bool live(R& ram, u32 p) {
    u32 value{};
    u8 tail{};
    return H::storage_remaining(ram, p) == bytes && H::storage_remaining(ram, p + page) == 7 &&
           ram.load(access, p, value) == ok && value == marker &&
           ram.load(access, p + page - 2, value) == ok && value == guard &&
           ram.load(access, p + bytes - 1, tail) == ok && tail == 42 &&
           ram.load(access, p + 4, value) == R::uninitialized && value == guard &&
           ram.store(access, p + bytes, u8{1}) == R::denied;
}

bool stale(R& ram, u32 p) {
    u8 out = 71;
    for (u32 offset : {0u, 4u, page - 2, page, bytes - 1}) {
        if (H::storage_remaining(ram, p + offset) ||
            ram.load(access, p + offset, out) != R::unmapped || out != 71 ||
            ram.store(access, p + offset, u8{1}) != R::unmapped) return false;
    }
    return true;
}

int exercise(auto reserve, auto release, auto other, Status family) {
    R ram;
    CHECK(release(ram, drop, 0) == ok && !ram.last_fault());
    CHECK(ram.map_page(access, trusted, R::Rights::read_write) == ok);
    CHECK(ram.store(access, trusted, marker) == ok);
    u32 c{}, p{}, out = guard;
    CHECK(H::allocate(ram, access, 4, c) == ok && ram.store(access, c, guard) == ok);
    CHECK(reserve(ram, access, bytes, p) == ok);
    CHECK(ram.store(access, p, marker) == ok);
    CHECK(ram.store(access, p + page - 2, guard) == ok);
    CHECK(ram.store(access, p + bytes - 1, u8{42}) == ok);
    R snapshot = ram;

    // A mapped non-heap pointer, a possible array-cookie displacement, and
    // even a page-aligned interior address must not identify a reservation.
    for (u32 bad : {trusted, p + 1, p + 4, p + page, p + bytes - 1, p + bytes, UINT32_MAX}) {
        CHECK(release(ram, drop, bad) == H::invalid_origin && fault(ram, bad, H::invalid_origin));
        CHECK(live(ram, p));
    }
    CHECK(release(ram, drop, c) == H::c_origin && fault(ram, c, H::c_origin));
    CHECK(release(ram, drop, 0) == ok && fault(ram, c, H::c_origin));
    CHECK(other(ram, drop, p) == family && fault(ram, p, family) && live(ram, p));
    CHECK(H::release(ram, drop, p) == family && live(ram, p));
    CHECK(H::resize(ram, drop, p, 1, out) == family && out == guard && live(ram, p));
    CHECK(ram.load(access, trusted, out) == ok && out == marker);

    // Compare the next allocation against the same snapshot without refusals.
    u32 right{}, expected{};
    CHECK(H::allocate(snapshot, access, 4, expected) == ok);
    CHECK(H::allocate(ram, access, 4, right) == ok && right == expected);
    CHECK(ram.store(access, right, marker) == ok);
    CHECK(release(ram, drop, p) == ok && stale(ram, p) && live(snapshot, p));
    CHECK(release(ram, drop, p) == H::retired_origin && fault(ram, p, H::retired_origin));
    CHECK(other(ram, drop, p) == H::retired_origin && H::release(ram, drop, p) == H::retired_origin);
    CHECK(H::resize(ram, drop, p, 16, out) == H::retired_origin && out == marker);
    CHECK(ram.load(access, c, out) == ok && out == guard);
    CHECK(ram.load(access, right, out) == ok && out == marker);
    CHECK(ram.map_page(access, p, R::Rights::read_write) == R::alias);
    CHECK(ram.reserve_page(access, p + page) == R::alias);
    CHECK(H::release(ram, drop, right) == ok && H::release(ram, drop, c) == ok);
    CHECK(release(ram, drop, c) == H::retired_origin);

    // Even retirement of the newest reservation cannot rewind the VA frontier.
    u32 fresh{}, next{};
    CHECK(reserve(ram, access, bytes, fresh) == ok && stale(ram, p));
    CHECK(release(ram, drop, fresh) == ok);
    CHECK(reserve(ram, access, bytes, next) == ok && stale(ram, fresh));
    CHECK(ram.load(access, next, out) == R::uninitialized && out == marker);
    CHECK(release(ram, drop, fresh) == H::retired_origin);
    CHECK(ram.store(access, next, marker) == ok && release(ram, drop, next) == ok);
    return 0;
}
} // namespace

int main() {
    if (int line = exercise(H::reserve_new_storage, H::release_new_storage,
                            H::release_new_array_storage, H::cpp_scalar_origin)) return line;
    return exercise(H::reserve_new_array_storage, H::release_new_array_storage,
                    H::release_new_storage, H::cpp_array_origin);
}
