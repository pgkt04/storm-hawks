// Isolated C++ records, invented RAM, resource metadata and private issuers.
// No client image, Windows headers, generated operations, callback or dispatch.
#include "class_window_frame.hpp"
#include "cursor_fixture.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <type_traits>
#include <utility>

namespace {
using namespace whole;
using namespace whole::class_window;
using Rights = GuestMemory::Rights;
constexpr Site audit{0x1210, 0, Site::whole_instruction};
constexpr u32 module = 0x400000, procedure = 0x4012b0, name_va = 0x8a694c;
constexpr u32 page = GuestMemory::page_size, name_page = name_va / page * page;
// Deliberately split the 40-byte record between two newly mapped guest pages.
constexpr u32 storage = 0x32000, address = storage + page - 20;
constexpr std::array<u8, 4> spelling{'A', 'p', 'p', 0};
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"ClassWindow:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

GuestMemory synthetic_resources(u32 group_id) {
    GuestMemory ram;
    if (group_id == cursor_fixture::group) {
        cursor_fixture::map(ram, audit);
    } else {
        auto bytes = cursor_fixture::data;
        cursor_fixture::put32(bytes, 0x48, group_id); // sole synthetic RT_GROUP_CURSOR id entry
        cursor_fixture::map(ram, audit, bytes);
    }
    return ram;
}

struct Universe {
    GuestMemory ram;
    Cursors cursors;
    Registry classes;
    std::optional<Cursors::Handle> origin;
    std::array<u32, 10> words{};

    explicit Universe(Rights name_rights = Rights::read, std::array<u8, 4> text = spelling,
                      u32 name_length = 4, u32 tail_length = 20, u32 group_id = cursor_fixture::group)
        : ram(synthetic_resources(group_id)), cursors(ram, cursor_fixture::directory), classes(cursors) {
        auto load = cursors.load(audit, cursor_fixture::directory.module, group_id);
        CHECK(std::holds_alternative<Cursors::Handle>(load));
        origin.emplace(std::get<Cursors::Handle>(load));
        CHECK(origin->group() == group_id && origin->word());
        constexpr u32 offset = name_va - name_page;
        std::array<u8, offset + spelling.size()> bytes{};
        for (std::size_t i = 0; i != text.size(); ++i) bytes[offset + i] = text[i];
        CHECK(ram.map_page(audit, name_page, name_rights, bytes, offset, offset + name_length) == Status::ok);
        words = {3, procedure, 0, 0, module, 0, origin->word(), 0, 0, name_va};
        CHECK(ram.map_page(audit, storage, Rights::read_write) == Status::ok);
        // Initialize a restricted final page directly, including a malformed
        // 39-byte record case where the last pointer byte cannot be read.
        std::array<u8, 20> tail{};
        for (u32 i = 0; i != tail.size(); ++i) tail[i] = u8(words[5 + i/4] >> (8 * (i%4)));
        CHECK(ram.map_page(audit, storage + page, Rights::read_write, tail, 0, tail_length) == Status::ok);
        for (u32 i = 0; i != 5; ++i) put(i, words[i]);
    }
    void put(u32 field, u32 value) { CHECK(ram.store(audit, address + 4*field, value) == Status::ok); }
    Registry::Preparation prepare() { return classes.prepare_record(ram, audit, address, *origin); }
};

template<class T, class V>
bool is(const V& v, T expected) { const auto* value = std::get_if<T>(&v); return value && *value == expected; }

void transactional_lifetime() {
    Universe u;
    CHECK(!u.classes.contains_exact(module, spelling));
    static_assert(!std::is_copy_constructible_v<Registry> && !std::is_move_constructible_v<Registry>);
    static_assert(!std::is_copy_constructible_v<Registry::Pending> && !std::is_default_constructible_v<Atom>);
    {
        auto p = u.prepare();
        CHECK(std::holds_alternative<Registry::Pending>(p));
        auto& original = std::get<Registry::Pending>(p);
        Registry::Pending moved(std::move(original));
        CHECK(moved.word() != 0 && original.word() == 0);
        CHECK(is(u.classes.commit(std::move(original)), Refusal::invalid_pending));
        CHECK(is(u.prepare(), Refusal::registration_pending));
        CHECK(!u.classes.contains_exact(module, spelling));
        // An unrelated fault in the caller can abandon the reservation here.
    }
    auto p = u.prepare();
    auto& reservation = std::get<Registry::Pending>(p);
    const auto promised = reservation.word();
    static_assert(std::is_same_v<decltype(reservation.word()), u16>);
    // A staged record owns its data. Neither commit nor inspection re-reads a
    // dead stack record; corrupt even its name pointer and cursor field.
    for (u32 i = 0; i != u.words.size(); ++i) u.put(i, 0xf7f7f7f7u);
    auto committed = u.classes.commit(std::move(reservation));
    auto atom = std::get<Atom>(committed);
    CHECK(atom.word() == promised && atom.word() != 0 && reservation.word() == 0);
    CHECK(is(u.classes.commit(std::move(reservation)), Refusal::invalid_pending));
    const Definition* d = u.classes.inspect(atom);
    CHECK(d && d->name == spelling && d->procedure == Procedure::supplied_window_procedure && d->style == 3);
    CHECK(d->module == module && !d->icon && !d->background && !d->menu);
    CHECK(!d->class_extra_bytes && !d->window_extra_bytes);
    CHECK(u.cursors.owns(d->cursor, d->module, u.origin->word()));
    CHECK(u.classes.contains_exact(module, spelling) && !u.classes.contains_exact(module + 4, spelling));
    CHECK(!u.classes.contains_exact(module, std::span{spelling}.first(3)));
    for (u32 i = 0; i != u.words.size(); ++i) u.put(i, u.words[i]);
    CHECK(is(u.prepare(), Refusal::already_registered));
    CHECK(u.classes.inspect(atom) == d);
}

void reject_changed_record() {
    Universe u;
    for (u32 i = 0; i != u.words.size(); ++i) {
        u.put(i, u.words[i] ^ 1u);
        const auto reason = i == 9 ? Refusal::unsupported_name :
                            i == 6 ? Refusal::unproven_cursor : Refusal::unsupported_fields;
        CHECK(is(u.prepare(), reason));
        u.put(i, u.words[i]);
    }
    CHECK(is(u.classes.prepare_record(u.ram, audit, UINT32_MAX - 38, *u.origin), Refusal::wrong_record));
    CHECK(is(u.classes.prepare_record(u.ram, audit, 0, *u.origin), Refusal::wrong_record));
    // An unreadable byte must not be shrugged off because the expected field
    // would be zero. Invalidate one byte of hIcon, then restore it.
    constexpr std::array<u8, 3> three{};
    CHECK(u.ram.store_partial(audit, address + 20, three, 4) == Status::ok);
    CHECK(is(u.prepare(), GuestMemory::uninitialized));
    u.put(5, 0);
    CHECK(std::holds_alternative<Registry::Pending>(u.prepare()));
}

void name_and_boundaries() {
    Universe wrong_case(Rights::read, {'a','p','p',0});
    CHECK(is(wrong_case.prepare(), Refusal::unsupported_name));
    Universe no_nul(Rights::read, {'A','p','p','X'});
    CHECK(is(no_nul.prepare(), Refusal::unsupported_name));
    Universe writable(Rights::read_write);
    CHECK(is(writable.prepare(), Refusal::unsupported_name));
    Universe truncated_name(Rights::read, spelling, 3);
    CHECK(is(truncated_name.prepare(), GuestMemory::denied));
    Universe truncated_record(Rights::read, spelling, 4, 19);
    CHECK(is(truncated_record.prepare(), GuestMemory::denied));
    // A valid cursor for a different group is still not the observed producer.
    Universe other_group(Rights::read, spelling, 4, 20, 1003);
    CHECK(is(other_group.prepare(), Refusal::unproven_cursor));
}

void separate_universes() {
    Universe a, b;
    // Even if a guest copies the exact foreign word AND the caller presents
    // that foreign receipt, this cursor issuer does not own the pair.
    a.put(6, b.origin->word());
    CHECK(is(a.classes.prepare_record(a.ram, audit, address, *b.origin), Refusal::unproven_cursor));
    CHECK(is(a.classes.prepare_record(b.ram, audit, address, *b.origin), Refusal::foreign_universe));
    a.put(6, a.origin->word());
    auto ap = a.prepare();
    auto& at = std::get<Registry::Pending>(ap);
    CHECK(is(b.classes.commit(std::move(at)), Refusal::invalid_pending));
    auto aa = std::get<Atom>(a.classes.commit(std::move(at)));
    auto bp = b.prepare();
    auto ba = std::get<Atom>(b.classes.commit(std::move(std::get<Registry::Pending>(bp))));
    CHECK(aa.word() == ba.word() && a.classes.inspect(aa) && b.classes.inspect(ba));
    CHECK(!a.classes.inspect(ba) && !b.classes.inspect(aa));
}
} // namespace

int main() {
    transactional_lifetime();
    reject_changed_record();
    name_and_boundaries();
    separate_universes();
}
