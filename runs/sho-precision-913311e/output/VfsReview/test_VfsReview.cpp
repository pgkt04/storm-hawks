#include "vfs_reader.hpp"

#include <array>
#include <cstdint>
#include <limits>
#include <string_view>
#include <variant>

namespace {
using namespace whole;
using namespace std::string_view_literals;
using namespace pcode;
using R = VfsReader;
using O = VfsOrigin;
using A = VfsApproval;
using E = VfsError;
using F = R::From;
using Rights = GuestMemory::Rights;
constexpr Site site{0x1234, 5, Site::whole_instruction};
constexpr auto ok = Status::ok;

// Two roots share the first name; the third entry is available only in packed.
constexpr std::array<VfsKey, 3> keys{{
    {O::res, "a.xml", A::data},
    {O::big_res_packed, "a.xml", A::data},
    {O::big_res_packed, "b.xml", A::data},
}};
constexpr u8 primary[]{0x41, 0, 0x9a, 0xfe, 0x33};
constexpr u8 shadow[]{0xff, 0xff};
constexpr u8 packed[]{0x72};
constexpr std::array<R::Payload, 3> payloads{primary, shadow, packed};
constexpr R reader{keys, payloads};
static_assert(reader.valid());

constexpr bool rejected(VfsKey last, R::Payload bytes = packed) {
    const VfsKey entries[]{keys[0], last};
    const R::Payload files[]{primary, bytes};
    return !R{entries, files}.valid();
}
static_assert(rejected(keys[0]));
static_assert(rejected({O::big_res_packed, "A.xml", A::data}));
static_assert(rejected({O::res, "0.xml", A::data}));
static_assert(rejected({O::res, "bad/../b.xml", A::data}));
static_assert(rejected({O::res, "b.xml"}));
static_assert(rejected({O::res, "b.xml", A::checked_literal}));
static_assert(rejected({O::res, "b.txt", A::data}));
static_assert(rejected({O::profile, "paths.xml", A::data}));
static_assert(rejected({static_cast<O>(99), "b.xml", A::data}));
static_assert(rejected(keys[2], {}));
constexpr std::array<u8, R::max_file_bytes + 1> large{};
static_assert(rejected(keys[2], large));
static_assert(!rejected(keys[2], R::Payload{large}.first(R::max_file_bytes)));
constexpr VfsKey many[]{keys[0], keys[1], keys[2], {O::res, "c.xml", A::data}};
constexpr R::Payload files[]{primary, shadow, packed, primary};
static_assert(!R{many, files}.valid());
static_assert(!R{keys, files}.valid());
static_assert(!R{keys, std::span{payloads}.first(2)}.valid());

// Seed a counted name, without any trailing NUL requirement.
R::Open named(GuestMemory& ram, std::string_view name) {
    const std::span bytes{reinterpret_cast<const u8*>(name.data()), name.size()};
    if (auto status = ram.store_bytes(site, 0x1000, bytes); status != ok) return status;
    return reader.open(ram, site, 0x1000, static_cast<u32>(name.size()));
}

template<class T>
bool denied(const R::Open& result, T expected) {
    const auto* failure = std::get_if<T>(&result);
    return failure && *failure == expected;
}

template<class T>
bool contains(GuestMemory& ram, u32 address, T expected) {
    T value{};
    return ram.load(site, address, value) == ok && value == expected;
}

bool names() {
    GuestMemory ram;
    if (!denied(R{keys, files}.open(ram, site, 0x1000, 5), E::invalid_manifest) ||
        !denied(reader.open(ram, site, 0x1000, 0), E::invalid_name) ||
        !denied(reader.open(ram, site, 0x1000, 260), E::invalid_name) ||
        !denied(reader.open(ram, site, UINT32_MAX - 3, 5), GuestMemory::wrap)) return false;
    if (ram.map_page(site, 0x1000, Rights::read_write) != ok) return false;
    if (!denied(named(ram, "a.xml\0b.xml"sv), E::invalid_name) ||
        !denied(named(ram, "../a.xml"), E::invalid_name) ||
        !denied(named(ram, "res/a.xml"), E::invalid_name) ||
        !denied(named(ram, "A.xml"), E::not_listed) ||
        !denied(named(ram, "paths.xml"), E::not_listed)) return false;
    constexpr u8 name[]{'a', '.', 'x', 'm', 'l'};
    if (ram.store_bytes(site, 0x1ffb, name) != ok ||
        !std::holds_alternative<R::Cursor>(reader.open(ram, site, 0x1ffb, 5)) ||
        !denied(reader.open(ram, site, 0x1ffb, 6), GuestMemory::unmapped) ||
        ram.map_page(site, 0x2000, Rights::write) != ok ||
        !denied(reader.open(ram, site, 0x1ffb, 6), GuestMemory::denied)) return false;
    return contains(ram, 0x1ffb, u32{0x6d782e61});
}

bool transferred(R::Read result, u32 count) {
    return result.status == ok && result.count == count;
}

bool cursors() {
    GuestMemory ram;
    if (ram.map_page(site, 0x1000, Rights::read_write) != ok ||
        ram.map_page(site, 0xfffff000, Rights::read_write) != ok) return false;
    auto first = named(ram, "a.xml"), second = named(ram, "a.xml"), third = named(ram, "b.xml");
    auto* a = std::get_if<R::Cursor>(&first);
    auto* other = std::get_if<R::Cursor>(&second);
    auto* b = std::get_if<R::Cursor>(&third);
    if (!a || !other || !b || a->origin() != O::res || a->size() != 5 ||
        b->origin() != O::big_res_packed || b->size() != 1 ||
        !transferred(b->read(ram, site, 0x1000, 1), 1) || !contains(ram, 0x1000, u8{0x72})) return false;
    if (!transferred(a->read(ram, site, 0x3000, 0), 0) || a->tell() != 0 ||
        !transferred(a->read(ram, site, 0x1000, 2), 2) || !contains(ram, 0x1000, u16{0x41}) ||
        a->tell() != 2 || other->tell() != 0 || a->size() != 5) return false;
    if (a->seek(F::begin, -1) || a->seek(F::end, 1) || a->seek(F::current, -3) ||
        a->seek(F::current, std::numeric_limits<std::int64_t>::max()) ||
        a->seek(F::end, std::numeric_limits<std::int64_t>::min()) ||
        a->seek(static_cast<F>(99), 0) || a->tell() != 2) return false;
    if (!a->seek(F::current, -1) || a->tell() != 1 || !a->seek(F::end, -1) ||
        !transferred(a->read(ram, site, UINT32_MAX, UINT32_MAX), 1) ||
        !contains(ram, UINT32_MAX, u8{0x33}) || a->tell() != a->size() ||
        !transferred(a->read(ram, site, 0x3000, 1), 0)) return false;
    return a->seek(F::begin, 0) && transferred(a->read(ram, site, 0x1000, 4), 4) &&
           contains(ram, 0x1000, u32{0xfe9a0041}) && a->seek(F::end, 0) && a->tell() == 5;
}

bool atomicity() {
    GuestMemory ram;
    for (const u32 page : {0x1000u, 0x4000u, 0x6000u, 0x8000u, 0xfffff000u})
        if (ram.map_page(site, page, Rights::read_write) != ok) return false;
    constexpr u8 guard[]{0xab, 0xcd};
    if (ram.map_page(site, 0x7000, Rights::read_write, guard, 0, 1) != ok ||
        ram.map_page(site, 0x9000, Rights::read, guard) != ok) return false;
    auto result = named(ram, "a.xml");
    auto* cursor = std::get_if<R::Cursor>(&result);
    if (!cursor || !cursor->seek(F::begin, 1)) return false;
    const auto refuses = [&](u32 address, Status expected) {
        if (ram.store(site, address, u16{0xbeef}) != ok) return false;
        const auto read = cursor->read(ram, site, address, 4);
        const auto fault = ram.last_fault();
        return read.status == expected && read.count == 0 && cursor->tell() == 1 &&
               contains(ram, address, u16{0xbeef}) && fault && fault->status == expected &&
               fault->address == address && fault->access == GuestMemory::Access::store &&
               fault->site.va == site.va && fault->size == 4;
    };
    if (!refuses(0x4ffe, GuestMemory::unmapped) || !refuses(0x6ffe, GuestMemory::denied) ||
        !contains(ram, 0x7000, u8{0xab}) || !refuses(0x8ffe, GuestMemory::denied) ||
        !contains(ram, 0x9000, u16{0xcdab}) || !refuses(0xfffffffe, GuestMemory::wrap)) return false;
    // Make the original transfer possible; it must still start at byte one.
    return ram.map_page(site, 0x5000, Rights::read_write) == ok &&
           transferred(cursor->read(ram, site, 0x4ffe, 4), 4) && cursor->tell() == 5 &&
           contains(ram, 0x4ffe, u32{0x33fe9a00});
}
}  // namespace

int main() {
    if (!names()) return 1;
    if (!cursors()) return 2;
    if (!atomicity()) return 3;
    return 0;
}
