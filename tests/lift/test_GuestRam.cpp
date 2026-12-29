// Synthetic RAM only. Nonzero exit identifies the failing source line.
#include "guest_memory.hpp"

using namespace pcode;
using Ram = GuestMemory;
using Access = Ram::Access;
using Rights = Ram::Rights;
using Word64 = std::uint64_t;

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (false)

template <class T>
concept CanLoad = requires(Ram& m, T& out) {
    { m.load(Site{}, u32{}, out) } -> std::same_as<Status>;
};
template <class T>
concept CanStore = requires(Ram& m, T value) {
    { m.store(Site{}, u32{}, value) } -> std::same_as<Status>;
};
static_assert(!CanLoad<bool> && !CanLoad<int> && !CanLoad<u8*> && !CanLoad<const u32>);
static_assert(!CanStore<bool> && !CanStore<int> && !CanStore<u8*> && !CanStore<F32>);

constexpr Site setup{0x120, 1, Site::whole_instruction};
constexpr Site read_site{0x568, 3, 7};
constexpr Site write_site{0x768, 4, 11};
constexpr u32 boundary = 0x12000;
constexpr auto rw = Rights::read_write;
constexpr auto ok = Status::ok;

bool fault_is(const Ram& m, Status status, Site site, Access access,
              u32 start, std::size_t width, Word64 failed_at) {
    const auto f = m.last_fault();
    return f && f->status == status && f->site.va == site.va && f->site.length == site.length &&
           f->site.op == site.op && f->access == access && f->address == start &&
           f->size == width && f->failed_at == failed_at;
}

template <GuestMemoryWord T>
int exercise_width() {
    Ram m;
    CHECK(m.map_page(setup, boundary - Ram::page_size, rw) == ok);
    CHECK(m.map_page(setup, boundary, rw) == ok);
    constexpr Word64 bits = 0xf1e2d3c4b5a69788ULL;
    constexpr T value = static_cast<T>(bits);
    // Every split, exact first-page end, and an unaligned in-page operation.
    for (u32 prefix = 1; prefix <= sizeof(T) + 1; ++prefix) {
        const u32 addr = boundary - prefix;
        CHECK(m.store(write_site, addr - 1, u8{0x51}) == ok);
        CHECK(m.store(write_site, addr + sizeof(T), u8{0x52}) == ok);
        CHECK(m.store(write_site, addr, value) == ok);
        T out = 0;
        CHECK(m.load(read_site, addr, out) == ok && out == value);
        u8 byte = 0;
        for (u32 i = 0; i < sizeof(T); ++i) {
            CHECK(m.load(read_site, addr + i, byte) == ok);
            CHECK(byte == static_cast<u8>(bits >> (8 * i)));
        }
        CHECK(m.load(read_site, addr - 1, byte) == ok && byte == 0x51);
        CHECK(m.load(read_site, addr + sizeof(T), byte) == ok && byte == 0x52);
    }
    CHECK(!m.last_fault());
    return 0;
}

int main() {
    {
        Ram views;
        CHECK(!views.is_read_only(boundary));
        CHECK(views.map_page(setup, boundary, Rights::read, {}, 9, 24) == ok);
        CHECK(!views.is_read_only(boundary + 8) && views.is_read_only(boundary + 9));
        CHECK(views.is_read_only(boundary + 23) && !views.is_read_only(boundary + 24));
        CHECK(views.reserve_page(setup, boundary - Ram::page_size) == ok);
        CHECK(!views.is_read_only(boundary - 1));
        CHECK(views.map_page(setup, 0xfffff000u, rw) == ok && !views.is_read_only(0xffffffffu));
        CHECK(!views.last_fault());
    }
    if (int n = exercise_width<u8>()) return n;
    if (int n = exercise_width<u16>()) return n;
    if (int n = exercise_width<u32>()) return n;
    if (int n = exercise_width<Word64>()) return n;

    Ram m;
    constexpr u32 base = boundary - Ram::page_size;
    CHECK(m.map_page(setup, base + 1, rw) == Ram::bad_alignment);
    CHECK(m.map_page(setup, base, static_cast<Rights>(0)) == Ram::bad_rights);
    CHECK(m.map_page(setup, base, static_cast<Rights>(5)) == Ram::bad_rights);
    const std::array<u8, Ram::page_size + 1> excess{};
    CHECK(m.map_page(setup, base, rw, excess) == Ram::oversized);
    CHECK(fault_is(m, Ram::oversized, setup, Access::map, base, excess.size(), base));

    std::array<u8, 2> seed{0x23, 0x45};
    CHECK(m.map_page(setup, base, rw, seed) == ok);
    seed[0] = 0;
    CHECK(m.map_page(setup, base, Rights::read, seed) == Ram::alias);
    u32 word = 0;
    CHECK(m.load(read_site, base, word) == ok && word == 0x4523);
    CHECK(fault_is(m, Ram::alias, setup, Access::map, base, seed.size(), base));
    CHECK(m.store(write_site, base, u8{0x77}) == ok && seed[0] == 0);

    constexpr Word64 guard = 0x0102030405060708ULL;
    CHECK(m.store(write_site, boundary - 8, guard) == ok);
    Word64 result = guard;
    CHECK(m.load(read_site, boundary - 1, result) == Ram::unmapped && result == guard);
    CHECK(fault_is(m, Ram::unmapped, read_site, Access::load, boundary - 1, 8, boundary));
    CHECK(m.store(write_site, boundary - 7, Word64{}) == Ram::unmapped);
    CHECK(fault_is(m, Ram::unmapped, write_site, Access::store, boundary - 7, 8, boundary));
    CHECK(m.load(read_site, boundary - 8, result) == ok && result == guard);

    std::array<u8, Ram::page_size> initial{};
    initial.fill(0xff);
    CHECK(m.map_page(setup, boundary, Rights::read, initial) == ok);
    CHECK(m.store(write_site, boundary - 3, Word64{}) == Ram::denied);
    CHECK(fault_is(m, Ram::denied, write_site, Access::store, boundary - 3, 8, boundary));
    CHECK(m.load(read_site, boundary - 3, result) == ok && result == 0xffffffffff010203ULL);
    CHECK(m.store(write_site, boundary, u8{}) == Ram::denied);
    CHECK(m.map_page(setup, boundary + Ram::page_size, Rights::write) == ok);
    constexpr u32 wo = boundary + Ram::page_size;
    CHECK(m.store(write_site, wo, guard) == ok);
    word = 0x56;
    CHECK(m.load(read_site, wo - 2, word) == Ram::denied && word == 0x56);
    CHECK(fault_is(m, Ram::denied, read_site, Access::load, wo - 2, 4, wo));
    CHECK(m.load(read_site, wo + 1, word) == Ram::denied && word == 0x56);
    CHECK(fault_is(m, Ram::denied, read_site, Access::load, wo + 1, 4, wo + 1));

    // Page zero is mapped too: arithmetic wrap must not silently alias it.
    constexpr u32 top = 0xffffffffu;
    CHECK(m.map_page(setup, top - Ram::page_size + 1, rw) == ok);
    CHECK(m.map_page(setup, 0, rw) == ok);
    CHECK(m.store(write_site, 0, guard) == ok);
    CHECK(m.store(write_site, top - 7, guard) == ok);
    result = 0x42;
    CHECK(m.load(read_site, top - 6, result) == Ram::wrap && result == 0x42);
    CHECK(fault_is(m, Ram::wrap, read_site, Access::load, top - 6, 8, 0x100000000ULL));
    CHECK(m.store(write_site, top, Word64{}) == Ram::wrap);
    CHECK(fault_is(m, Ram::wrap, write_site, Access::store, top, 8, 0x100000000ULL));
    CHECK(m.load(read_site, top - 7, result) == ok && result == guard);
    CHECK(m.load(read_site, 0, result) == ok && result == guard);
    return 0;
}
