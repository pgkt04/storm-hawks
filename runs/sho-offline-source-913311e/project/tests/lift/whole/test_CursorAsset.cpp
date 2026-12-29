// Standalone synthetic test. No imported code, PE bytes or host resources.
#include "cursor_fixture.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <type_traits>
#include <variant>

namespace {
using namespace cursor_fixture;
using whole::cursor_resource::Directory;
using whole::cursor_resource::Refusal;
using whole::cursor_resource::Table;
using Handle = Table::Handle;
using Rights = GuestMemory::Rights;
constexpr Site site{0x2700, 6, Site::whole_instruction};
constexpr u32 module = directory.module;
#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "CursorAsset:%d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

template<class T>
bool is(const Table::Load& result, T failure) {
    const auto* value = std::get_if<T>(&result);
    return value && *value == failure;
}

void conflict() {
    // Occupy the first reservation before constructing any issuers.
    GuestMemory ram;
    CHECK(ram.map_page(site, Table::window_begin, Rights::read_write) == Status::ok);
    map(ram, site);
    Table table(ram, directory);
    CHECK(is(table.load(site, module, group), GuestMemory::alias));
    CHECK(ram.store(site, Table::window_begin, u32{1}) == Status::ok);
}

void lifetime() {
    static_assert(!std::is_copy_constructible_v<Table> && !std::is_move_constructible_v<Table>);
    static_assert(!std::is_constructible_v<Handle, u32> && !std::is_default_constructible_v<Handle>);
    GuestMemory ram, other;
    map(ram, site);
    map(other, site);
    Table table(ram, directory), foreign(other, directory);
    CHECK(table.bound_to(ram) && !table.bound_to(other));
    CHECK(is(table.load(site, 0, group), Refusal::module));
    CHECK(is(table.load(site, module + 4, group), Refusal::module));
    CHECK(is(table.load(site, module, 0), Refusal::integer_id));
    CHECK(is(table.load(site, module, 0x10000 | group), Refusal::integer_id));
    CHECK(is(table.load(site, module, group + 1), Refusal::link));
    const auto h = std::get<Handle>(table.load(site, module, group));
    const auto repeat = std::get<Handle>(table.load(site, module, group));
    const auto other_h = std::get<Handle>(foreign.load(site, module, group));
    CHECK(h.word() && h.group() == group && h.word() == repeat.word());
    CHECK(table.owns(h, module, repeat.word()));
    CHECK(!table.owns(h, module + 1, h.word()) && !table.owns(h, module, h.word() + 1));
    CHECK(!table.owns(other_h, module, h.word()) && !foreign.owns(h, module, other_h.word()));
    CHECK(is(table.load(site, module, group - 1), Refusal::link));
    u32 word{0x1234};
    CHECK(ram.load(site, h.word(), word) == GuestMemory::denied && word == 0x1234);
    CHECK(ram.store(site, h.word(), word) == GuestMemory::denied);
    CHECK(ram.map_page(site, h.word(), Rights::read_write) == GuestMemory::alias);
}

void mapping() {
    GuestMemory absent;
    Table missing(absent, directory);
    CHECK(is(missing.load(site, module, group), Refusal::not_read_only));
    for (const Directory d : {Directory{module, directory.rva, directory.size - 1},
                              Directory{module, 0xffc00000, directory.size},
                              Directory{module, directory.rva, 0xffffffff},
                              Directory{module, directory.rva + 2, directory.size}}) {
        GuestMemory ram;
        map(ram, site);
        Table t(ram, d);
        CHECK(is(t.load(site, module, group), Refusal::extent));
    }
    GuestMemory writable;
    map(writable, site, data, Rights::read_write);
    Table t(writable, directory);
    CHECK(is(t.load(site, module, group), Refusal::not_read_only));

    // The last inaccessible byte is in the uninterpreted mask, not the header.
    GuestMemory partial;
    map(partial, site, data, Rights::read, directory.size - GuestMemory::page_size - 1);
    Table short_mask(partial, directory);
    CHECK(is(short_mask.load(site, module, group), GuestMemory::denied));
    const auto fault = partial.last_fault();
    CHECK(fault && fault->site.va == site.va && fault->address == base + directory.size - 1);

    GuestMemory hole;
    CHECK(hole.map_page(site, base, Rights::read, std::span{data}.first(GuestMemory::page_size)) == Status::ok);
    CHECK(hole.map_page(site, base + GuestMemory::page_size, Rights::read,
                        std::span{data}.subspan(GuestMemory::page_size), 1) == Status::ok);
    Table inaccessible_start(hole, directory);
    CHECK(is(inaccessible_start.load(site, module, group), Refusal::not_read_only));
}

void reject(const Bytes& bytes, Refusal why) {
    GuestMemory ram;
    map(ram, site, bytes);
    Table t(ram, directory);
    CHECK(is(t.load(site, module, group), why));
}

void malformed() {
    const auto change = [](u32 at, u32 value, Refusal why, bool narrow = false) {
        Bytes b = data;
        if (narrow) put16(b, at, value);
        else put32(b, at, value);
        reject(b, why);
    };
    change(12, 1, Refusal::malformed, true);        // named key
    change(24, 1, Refusal::malformed);              // duplicate type
    change(20, 0x20, Refusal::malformed);           // early data entry
    change(20, 0x80000000, Refusal::malformed);     // root cycle
    change(20, 0xfffffffc, Refusal::extent);
    change(0x34, 0x80000051, Refusal::extent);      // unaligned directory
    change(0x64, 0x80000080, Refusal::malformed);   // fourth level
    change(0x5e, 2, Refusal::selection, true);      // ambiguous language
    change(0x78, language + 1, Refusal::language);
    change(0x80, directory.rva - 4, Refusal::malformed);
    change(0x80, directory.rva + 0x80, Refusal::malformed);
    change(0x84, 0xffffffff, Refusal::extent);
    change(0x8c, 1, Refusal::malformed);
    change(0x94, 18, Refusal::group);
    change(group_at + 2, 1, Refusal::group, true);
    change(group_at + 4, 2, Refusal::group, true);
    change(group_at + 8, 15, Refusal::bitmap, true);
    change(group_at + 14, image_size - 1, Refusal::link);
    change(group_at + 18, image + 1, Refusal::link, true);
    change(image_at, width, Refusal::bitmap, true);
    change(image_at + 2, height, Refusal::bitmap, true);
    change(image_at + 4, 108, Refusal::bitmap);
    change(image_at + 8, width + 1, Refusal::bitmap);
    change(image_at + 12, 0xfffffff0, Refusal::bitmap);
    change(image_at + 18, 8, Refusal::bitmap, true);
    change(image_at + 20, 1, Refusal::bitmap);
    change(image_at + 24, 2 * plane_bytes, Refusal::bitmap);
    change(image_at + 36, 3, Refusal::bitmap);
    Bytes b = data;
    put32(b, 0x84, image_size - 4);
    put32(b, group_at + 14, image_size - 4);
    reject(b, Refusal::bitmap); // agreeing sizes still do not cover both masks
}

// Leave the two selected paths intact but introduce a third unrelated type.
Bytes additional_type(u32 names) {
    Bytes b = data;
    std::copy_n(b.begin() + 0x20, 24, b.begin() + 0x100);
    put32(b, 0x14, 0x80000100);
    put16(b, 14, 3);
    put32(b, 0x20, 24);
    put32(b, 0x24, 0x80000120);
    put16(b, 0x12e, names);
    for (u32 i = 0; i < names; ++i) {
        const u32 at = 0x200 + 48 * i;
        put32(b, 0x130 + 8 * i, i + 1);
        put32(b, 0x134 + 8 * i, 0x80000000 | at);
        put16(b, at + 14, 1);
        put32(b, at + 16, language);
        put32(b, at + 20, at + 24);
        put32(b, at + 24, directory.rva + at + 40);
        put32(b, at + 28, 8);
    }
    return b;
}

void ownership() {
    auto b = additional_type(1);
    put32(b, 0x218, directory.rva + group_at + 4);
    reject(b, Refusal::malformed); // unrelated payload aliases the group
    reject(additional_type(19), Refusal::selection); // disjoint, but exceeds the bounded claim set

    // A full claim set, different integer IDs and a non-byte-aligned width.
    auto full = additional_type(18);
    put32(full, 0x110, 0xffff); // moved RT_CURSOR directory's first name
    put16(full, group_at + 18, 0xffff);
    put32(full, 0x48, 49);
    put16(full, group_at + 6, 9);
    put32(full, image_at + 8, 9);
    GuestMemory ram;
    map(ram, site, full);
    Table t(ram, directory);
    const auto h = std::get<Handle>(t.load(site, module, 49));
    CHECK(h.group() == 49 && t.owns(h, module, h.word()));
}
} // namespace

int main() {
    conflict();
    lifetime();
    mapping();
    malformed();
    ownership();
}
