// Storage transactions only. No Client, instruction lookup, guest image,
// import execution or dispatch. The setup labels below are invented.
#include "npos_page.hpp"
#include "guest_heap.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <utility>

namespace {
using Ram = pcode::GuestMemory;
using Heap = pcode::GuestHeap;
using Page = whole::npos_guest::Page;
using pcode::Site;
using pcode::u8;
using pcode::u32;
constexpr auto ok = pcode::Status::ok;
constexpr Site setup{0x201, 0, Site::whole_instruction}, second{0x352, 0, Site::whole_instruction};
constexpr u32 base = 0x301000;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "NposPage:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

void inspect(Ram& ram) {
    for (u32 offset : {0u, 4u}) {
        const u32 slot = offset ? 0x8a4258 : 0x8a434c;
        bool used = false;
        for (const auto& rule : whole::npos_guest::rules) used |= rule.slot == slot;
        const auto address = base + offset;
        u32 value = 0x1327;
        CHECK(ram.load(setup, address, value) == (used ? ok : Ram::denied));
        CHECK(value == (used ? UINT32_MAX : 0x1327u));
        CHECK(ram.check_word_store(setup, address) == Ram::denied);
        CHECK(!ram.can_watch_word(address));
    }
}

void immutable_extent() {
    Ram ram;
    // Stress the boundary with a fully writable neighbour, even though the
    // actual command-line prefix ends long before this page boundary.
    CHECK(ram.map_page(setup, base - Ram::page_size, Ram::Rights::read_write) == ok);
    constexpr u32 before = 0x351aa435;
    CHECK(ram.store(setup, base - 4, before) == ok);
    Page page(ram, setup);
    constexpr std::array<u8, 8> data{1, 2, 3, 4, 5, 6, 7, 8};
    CHECK(ram.store_bytes(setup, base - 4, data) == Ram::denied);
    CHECK(ram.store_partial(setup, base - 4, data, 12) == Ram::denied);
    CHECK(ram.store(setup, base - 2, u32{42}) == Ram::denied);
    u32 left{};
    CHECK(ram.load(setup, base - 4, left) == ok && left == before);
    for (const auto address : {base, base + 4}) {
        // Refuse withdrawal of definition bits as well as actual writes.
        CHECK(ram.store_partial(setup, address, {}, 4) == Ram::denied);
        CHECK(Heap::storage_remaining(ram, address) == 0);
        CHECK(Heap::release(ram, setup, address) == Heap::invalid_origin);
        CHECK(Heap::release_new_storage(ram, setup, address) == Heap::invalid_origin);
    }
    Ram::Bytes16 out{1,2,3};
    const auto prior = out;
    CHECK(ram.load(setup, base, out) == Ram::denied && out == prior);
    CHECK(page.bound_to(ram));
    inspect(ram);
}

void lifetime() {
    Ram ram;
    {
        Page original(ram, setup);
        CHECK(original.bound_to(ram));
        Ram moved(std::move(ram));
        CHECK(!original.bound_to(ram) && !original.bound_to(moved));
        inspect(moved);
        // The very same bytes return to the very same owner address.
        ram = std::move(moved);
        CHECK(!original.bound_to(ram));
        inspect(ram);
    }
    // Receipt destruction must not release the mapping or let another
    // loader claim the snapshot, even when it wants identical data.
    try { Page again(ram, second); CHECK(false); }
    catch (const pcode::integer::Fault& f) {
        CHECK(f.pc == second.va && f.reason == pcode::integer::Stop::memory && f.memory == Ram::alias);
    }
    const auto fault = ram.last_fault();
    CHECK(fault && fault->access == Ram::Access::map && fault->failed_at == base && fault->site.va == second.va);
    inspect(ram);
    ram = Ram{};
    Page fresh(ram, second);
    CHECK(fresh.bound_to(ram));
    inspect(ram);
}
} // namespace

int main() {
    immutable_extent();
    lifetime();
}
