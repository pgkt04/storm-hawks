#include "bootstrap_files.hpp"
#include "guest_heap.hpp"

#include <array>
#include <optional>
#include <span>
#include <string_view>
#include <type_traits>
#include <variant>

namespace {
using namespace whole;
using namespace pcode;
using namespace std::string_view_literals;
using F = BootstrapFiles;
using H = F::Handle;
using S = F::Scope;
using D = F::Refusal;
using E = VfsError;
using R = VfsReader;
using Rights = GuestMemory::Rights;
constexpr auto ok = Status::ok;
constexpr Site site{0x1200, 6, Site::whole_instruction};
constexpr u32 module_at = 0x1000, key_at = 0x1080, mode_at = 0x1100, out = 0x1800;
constexpr auto path = "C:/Storm Hawks Sky Race/dev/game/paths.xml"sv;
constexpr auto key = "resources.xml"sv;
constexpr u8 module[]{0xa4, 0, 0x32, 0xfe};
constexpr u8 primary[]{0x41, 0xaa, 0, 0x80, 0xff};
constexpr u8 packed[]{0x99, 0xff, 0x01};
constexpr VfsKey keys[]{
    {VfsOrigin::res, "alternate.xml", VfsApproval::data},
    {VfsOrigin::res, key, VfsApproval::data},
    {VfsOrigin::big_res_packed, key, VfsApproval::data},
};
constexpr R::Payload files[]{packed, primary, packed};
constexpr R catalog{keys, files};
constexpr R packed_only{std::span{keys}.last(1), std::span{files}.last(1)};
constexpr R missing{std::span{keys}.first(1), std::span{files}.first(1)};
constexpr R invalid{keys, std::span{files}.last(1)};
static_assert(catalog.valid() && packed_only.valid() && missing.valid() && !invalid.valid());
static_assert(!std::is_copy_constructible_v<F> && !std::is_move_constructible_v<F>);
static_assert(!std::is_constructible_v<H, u32> && !std::is_convertible_v<H, u32>);

template<class Result, class T>
bool is(const Result& result, T expected) {
    const auto* value = std::get_if<T>(&result);
    return value && *value == expected;
}

bool done(F::Update result) { return std::holds_alternative<std::monostate>(result); }

bool text(GuestMemory& ram, u32 address, std::string_view s, bool terminate = true) {
    const std::span bytes{reinterpret_cast<const u8*>(s.data()), s.size()};
    return ram.store_bytes(site, address, bytes) == ok &&
           (!terminate || ram.store(site, address + static_cast<u32>(s.size()), u8{0}) == ok);
}

bool seed(GuestMemory& ram) {
    return ram.map_page(site, 0x1000, Rights::read_write) == ok &&
           text(ram, module_at, path) && text(ram, key_at, key) && text(ram, mode_at, "rb");
}

template<class T>
bool contains(GuestMemory& ram, u32 address, T expected) {
    T value{};
    return ram.load(site, address, value) == ok && value == expected;
}

F::Open open(F& table, S scope) {
    return scope == S::module ? table.open(site, scope, module_at, path.size(), mode_at)
                              : table.open(site, scope, key_at, key.size(), mode_at);
}

bool admission() {
    GuestMemory ram;
    if (!seed(ram)) return false;
    F table{ram, module, catalog};
    constexpr std::array<u8, R::max_file_bytes + 1> oversized{};
    F empty{ram, {}, catalog}, large{ram, oversized, catalog}, bad{ram, module, invalid}, absent{ram, module, missing};
    if (!is(open(empty, S::module), E::invalid_manifest) || !is(open(large, S::module), E::invalid_manifest) ||
        !is(open(bad, S::resources), E::invalid_manifest) || !is(open(absent, S::resources), E::not_listed) ||
        !is(open(table, static_cast<S>(99)), E::invalid_scope) ||
        !is(table.open(site, S::resources, module_at, path.size(), mode_at), E::invalid_name) ||
        !is(table.open(site, S::module, key_at, key.size(), mode_at), E::invalid_name) ||
        !is(table.open(site, S::module, 0, path.size(), mode_at), E::invalid_name) ||
        !is(table.open(site, S::module, module_at, path.size(), 0), D::bad_mode) ||
        !is(table.open(site, S::resources, key_at, UINT32_MAX, mode_at), E::invalid_name)) return false;
    for (auto mode : {"r", "wb", "ab", "r+", "r+b", "rb+", "rb ", "RB", ""})
        if (!text(ram, out, mode) || !is(table.open(site, S::resources, key_at, key.size(), out), D::bad_mode))
            return false;
    for (auto name : {"paths.xml"sv, "C:\\Storm Hawks Sky Race\\dev\\game\\paths.xml"sv,
                      "c:/Storm Hawks Sky Race/dev/game/paths.xml"sv, "../game/paths.xml"sv,
                      "C:/Storm Hawks Sky Race/dev/game/paths.xml:stream"sv})
        if (!text(ram, out, name) || !is(table.open(site, S::module, out, name.size(), mode_at), E::invalid_name))
            return false;
    // 'alternate.xml' is actually admitted by this synthetic VfsReader.
    for (auto name : {"alternate.xml"sv, "Resources.xml"sv, "res/resources.xml"sv,
                      "resources.xmlx"sv, "resources\0xml"sv, "resources.xml\0hidden"sv}) {
        if (!text(ram, out, name) || !is(table.open(site, S::resources, out, name.size(), mode_at), E::invalid_name))
            return false;
    }
    // Wrong terminator despite a matching counted prefix.
    return text(ram, out, "resources.xmlx") &&
           is(table.open(site, S::resources, out, key.size(), mode_at), E::invalid_name) &&
           contains(ram, out, u8{'r'}) && std::holds_alternative<H>(open(table, S::module));
}

bool input_faults() {
    GuestMemory ram;
    if (!seed(ram)) return false;
    F table{ram, module, catalog};
    constexpr auto end = static_cast<u32>(0x2000 - key.size());
    if (!is(table.open(site, S::resources, UINT32_MAX - 3, key.size(), mode_at), GuestMemory::wrap) ||
        !is(table.open(site, S::resources, key_at, key.size(), UINT32_MAX - 1), GuestMemory::wrap) ||
        !text(ram, 0x1ffe, "rb", false) ||
        !is(table.open(site, S::resources, key_at, key.size(), 0x1ffe), GuestMemory::unmapped) ||
        !text(ram, end, key, false) ||
        !is(table.open(site, S::resources, end, key.size(), mode_at), GuestMemory::unmapped)) return false;
    u32 first{}, second{};
    if (GuestHeap::allocate(ram, site, GuestMemory::page_size, first) != ok ||
        GuestHeap::allocate(ram, site, 64, second) != ok || second != first + GuestMemory::page_size ||
        !text(ram, first, key, false) ||
        !is(table.open(site, S::resources, first, key.size(), mode_at), GuestMemory::uninitialized)) return false;
    const u32 split = second - static_cast<u32>(key.size());
    if (!text(ram, split, key, false) || ram.store(site, second, u8{0}) != ok ||
        !is(table.open(site, S::resources, split, key.size(), mode_at), GuestMemory::denied) ||
        ram.map_page(site, 0x2000, Rights::read) != ok) return false;
    // The same split with a common origin must work. Faults consumed no slots.
    for (std::size_t i = 0; i < F::capacity; ++i)
        if (!std::holds_alternative<H>(table.open(site, S::resources, end, key.size(), mode_at))) return false;
    return is(open(table, S::module), D::full);
}

bool stale(F& table, H h) {
    return is(table.tell(h), D::bad_handle) && is(table.seek(h, 0, 2), D::bad_handle) &&
           is(table.read(site, out, sizeof(module), 1, h), D::bad_handle) && is(table.close(h), D::bad_handle);
}

bool identity() {
    GuestMemory ram;
    if (!seed(ram) || ram.store(site, out, u32{0xdeadbeef}) != ok) return false;
    std::optional<F> table{std::in_place, ram, module, catalog};
    F other{ram, module, catalog};
    auto a = open(*table, S::module), b = open(*table, S::module), foreign = open(other, S::module);
    const auto* first = std::get_if<H>(&a);
    const auto* second = std::get_if<H>(&b);
    const auto* alien = std::get_if<H>(&foreign);
    if (!first || !second || !alien || !stale(*table, {}) || !stale(*table, *alien) || !stale(other, *first) ||
        !done(table->seek(*first, 0, 2)) || !is(table->tell(*second), u32{0}) || !done(table->close(*first)))
        return false;
    const H copy = *first;
    for (unsigned i = 0; i < 260; ++i) {
        const auto current = open(*table, S::module);
        const auto* live = std::get_if<H>(&current);
        if (!live || !stale(*table, copy) || !is(table->tell(*live), u32{0}) || !done(table->close(*live)))
            return false;
    }
    // Destroy a table with a live second handle and reuse precisely its storage.
    table.emplace(ram, module, catalog);
    auto c = open(*table, S::module), d = open(*table, S::module);
    return std::holds_alternative<H>(c) && std::holds_alternative<H>(d) && stale(*table, *first) &&
           stale(*table, *second) && contains(ram, out, u32{0xdeadbeef});
}

bool sequence(S scope, const R& reader, R::Payload payload) {
    GuestMemory ram;
    if (!seed(ram) || ram.store(site, out, UINT64_MAX) != ok) return false;
    F table{ram, module, reader};
    const auto result = open(table, scope);
    const auto* file = std::get_if<H>(&result);
    const auto size = static_cast<u32>(payload.size());
    if (!file || !is(table.tell(*file), u32{0}) || !done(table.seek(*file, 0, 2)) ||
        !is(table.tell(*file), size) || !is(table.seek(*file, 0, 1), D::unsupported_seek) ||
        !is(table.seek(*file, UINT32_MAX, 2), D::unsupported_seek) ||
        !is(table.read(site, out, size, 1, *file), D::unsupported_read) || !is(table.tell(*file), size) ||
        !done(table.seek(*file, 0, 0)) || !is(table.read(site, 0, size, 1, *file), D::unsupported_read) ||
        !is(table.read(site, out, size - 1, 1, *file), D::unsupported_read) ||
        !is(table.read(site, out, size + 1, 1, *file), D::unsupported_read) ||
        !is(table.read(site, out, 0, 1, *file), D::unsupported_read) ||
        !is(table.read(site, out, 1, size, *file), D::unsupported_read) ||
        !is(table.read(site, out, size, 0, *file), D::unsupported_read) ||
        !is(table.read(site, out, UINT32_MAX, UINT32_MAX, *file), D::unsupported_read) ||
        !contains(ram, out, UINT64_MAX) || !is(table.tell(*file), u32{0})) return false;
    for (unsigned i = 0; i < 2; ++i) {
        if (!is(table.read(site, out, size, 1, *file), u32{1}) || !is(table.tell(*file), size) ||
            !contains(ram, out + size, u8{0xff})) return false;
        for (u32 j = 0; j < size; ++j) if (!contains(ram, out + j, payload[j])) return false;
        // Guest mutations must not reach the descriptor or a subsequent copy.
        if (ram.store(site, out, u8{0}) != ok || !done(table.seek(*file, 0, 0))) return false;
    }
    return done(table.close(*file)) && stale(table, *file);
}

bool atomicity(S scope, R::Payload payload) {
    GuestMemory ram;
    constexpr u8 guard[]{0xde, 0xad};
    if (!seed(ram) || ram.map_page(site, 0x3000, Rights::read_write) != ok ||
        ram.map_page(site, 0x4000, Rights::read, guard) != ok ||
        ram.map_page(site, 0xfffff000, Rights::read_write) != ok) return false;
    F table{ram, module, catalog};
    const auto result = open(table, scope);
    const auto* file = std::get_if<H>(&result);
    if (!file) return false;
    const auto size = static_cast<u32>(payload.size());
    const auto refuses = [&](u32 address, Status expected) {
        if (ram.store(site, address, u16{0xcafe}) != ok ||
            !is(table.read(site, address, size, 1, *file), expected)) return false;
        const auto fault = ram.last_fault();
        return fault && fault->size == size && fault->address == address && fault->status == expected &&
               fault->access == GuestMemory::Access::store && fault->site.va == site.va &&
               contains(ram, address, u16{0xcafe}) && is(table.tell(*file), u32{0});
    };
    if (!refuses(0x1ffe, GuestMemory::unmapped) || !refuses(0x3ffe, GuestMemory::denied) ||
        !contains(ram, 0x4000, u16{0xadde}) || !refuses(0xfffffffe, GuestMemory::wrap)) return false;
    u32 first{}, second{};
    if (GuestHeap::allocate(ram, site, GuestMemory::page_size, first) != ok ||
        GuestHeap::allocate(ram, site, 8, second) != ok || !refuses(second - 2, GuestMemory::denied)) return false;
    u8 byte{};
    if (ram.load(site, second, byte) != GuestMemory::uninitialized ||
        ram.map_page(site, 0x2000, Rights::read_write) != ok ||
        !is(table.read(site, 0x1ffe, size, 1, *file), u32{1}) || !is(table.tell(*file), size)) return false;
    for (u32 i = 0; i < size; ++i) if (!contains(ram, 0x1ffe + i, payload[i])) return false;
    return true;
}
}  // namespace

int main() {
    if (!admission()) return 1;
    if (!input_faults()) return 2;
    if (!identity()) return 3;
    if (!sequence(S::module, catalog, module)) return 4;
    if (!sequence(S::resources, catalog, primary)) return 5;
    if (!sequence(S::resources, packed_only, packed)) return 6;
    if (!atomicity(S::module, module)) return 7;
    if (!atomicity(S::resources, primary)) return 8;
    return 0;
}
