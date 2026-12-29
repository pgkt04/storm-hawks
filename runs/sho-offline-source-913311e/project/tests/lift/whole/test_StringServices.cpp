#include "string_services.hpp"

#include "integer/machine.hpp"

#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <new>
#include <string_view>
#include <vector>

namespace {
using namespace whole;
using namespace pcode::integer;
using namespace std::string_view_literals;
using Rights = GuestMemory::Rights;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); std::abort(); } } while (false)

constexpr Site site{0x1111, 6, 0};
constexpr u32 page = GuestMemory::page_size;
constexpr u32 stack_page = 0x3000, arg_base = stack_page + 0x40;
constexpr u32 data = 0x10000, data_pages = 3, data_size = data_pages * page;
constexpr u32 delims = 0x20000, unmapped = 0x30000, last_page = 0xfffff000u;
constexpr u32 far_unmapped = 0x30000000;  // farther than one maximum transfer
constexpr u32 minus_one = 0xffffffffu;
constexpr auto token = Service::string_token, copy = Service::memory_copy,
               move = Service::memory_move, set = Service::memory_set,
               length = Service::string_length, compare = Service::string_compare;

struct Fixture {
    Machine machine{{}, 0x1000, 0x2000, stack_page, stack_page + page, 32};
    Environment env{};

    Fixture() {
        map(stack_page);
        for (u32 i = 0; i < data_pages; ++i) map(data + i * page);
        map(delims);
        Step setup(machine, site.va, 1);
        setup.put(esp, sizeof(arg_base), arg_base);
        setup.retire();
    }
    void map(u32 base, Rights rights = Rights::read_write, std::string_view initial = {}) {
        std::vector<u8> bytes(initial.begin(), initial.end());
        CHECK(machine.ram.map_page(site, base, rights, bytes) == Status::ok);
    }
    void put8(u32 address, u8 value) { CHECK(machine.ram.store(site, address, value) == Status::ok); }
    void put(u32 address, std::string_view bytes) {
        for (char c : bytes) put8(address++, static_cast<u8>(c));
    }
    std::vector<u8> bytes(u32 address, u32 size) {
        std::vector<u8> out(size);
        for (u8& byte : out) CHECK(machine.ram.load(site, address++, byte) == Status::ok);
        return out;
    }
    bool holds(u32 address, std::string_view expected) {
        const auto actual = bytes(address, static_cast<u32>(expected.size()));
        return std::ranges::equal(actual, expected, {}, {}, [](char c) { return static_cast<u8>(c); });
    }
    void args(std::initializer_list<u32> values) {
        u32 slot = arg_base;
        for (u32 value : values) {
            CHECK(machine.ram.store(site, slot, value) == Status::ok);
            slot += sizeof(u32);
        }
    }
    u32 call(Service service, std::initializer_list<u32> values) {
        args(values);
        Frame frame(machine, env, site);
        string_service(frame, service);
        CHECK(frame.has_result());
        return frame.result();
    }
    void refused(Service service, std::initializer_list<u32> values) {
        args(values);
        const auto before = bytes(data, data_size);
        const u32 cursor = env.token_cursor;
        Frame frame(machine, env, site);
        bool threw = false;
        try {
            string_service(frame, service);
        } catch (const std::bad_alloc&) {
            CHECK(false);
        } catch (...) {
            threw = true;  // The Frame contract does not name its exception type.
        }
        CHECK(threw && !frame.has_result());
        CHECK(env.token_cursor == cursor && bytes(data, data_size) == before);
    }
    // Service limits refuse before touching RAM; bad pointers leave a RAM fault.
    void refused_by_limit(Service service, std::initializer_list<u32> values) {
        CHECK(!machine.ram.last_fault());
        refused(service, values);
        CHECK(!machine.ram.last_fault());
    }
    void refused_load(Service service, std::initializer_list<u32> values, u32 failed_at) {
        refused(service, values);
        const auto fault = machine.ram.last_fault();
        CHECK(fault && fault->access == GuestMemory::Access::load && fault->failed_at == failed_at);
    }
    void pattern() {
        for (u32 i = 0; i < data_size; ++i) put8(data + i, static_cast<u8>(i * 7 + i / 256 + 3));
    }
};

void lengths_and_order() {
    Fixture f;
    CHECK(f.call(length, {data}) == 0);
    f.put(data + page - 2, "ab\x80z\0tail"sv);  // crosses a page
    CHECK(f.call(length, {data + page - 2}) == 4);

    const auto order = [&](std::string_view a, std::string_view b) {
        f.put(data, a);
        f.put8(data + static_cast<u32>(a.size()), 0);
        f.put(delims, b);
        f.put8(delims + static_cast<u32>(b.size()), 0);
        return f.call(compare, {data, delims});
    };
    CHECK(order("", "") == 0 && order("same", "same") == 0);
    CHECK(order("a", "c") == minus_one && order("c", "a") == 1);
    CHECK(order("ab", "abc") == minus_one && order("abc", "ab") == 1);
    CHECK(order("\x80", "\x7f") == 1 && order("\x7f", "\xff") == minus_one);

    // A decided comparison does not read further. An undecided one faults.
    f.put(delims + page - 1, "a"sv);
    f.put(data, "b\0"sv);
    CHECK(f.call(compare, {data, delims + page - 1}) == 1);
    f.put(data, "ab\0"sv);
    f.refused_load(compare, {data, delims + page - 1}, delims + page);
    f.refused_load(length, {delims + page - 1}, delims + page);
    f.refused_load(length, {0}, 0);
}

void tokens() {
    Fixture f;
    f.put(delims, " \n\0"sv);
    f.put(data, "  one two\n\nend\0"sv);
    CHECK(f.call(token, {data, delims}) == data + 2 && f.env.token_cursor == data + 6);
    CHECK(f.holds(data, "  one\0two\n\nend\0"sv));
    CHECK(f.call(token, {0, delims}) == data + 6 && f.env.token_cursor == data + 10);
    CHECK(f.call(token, {0, delims}) == data + 11 && f.env.token_cursor == data + 14);
    CHECK(f.holds(data, "  one\0two\0\nend\0"sv));
    CHECK(f.call(token, {0, delims}) == 0 && f.call(token, {0, delims}) == 0);
    CHECK(f.env.token_cursor == data + 14);

    // Delimiters may change, and a new string replaces an unfinished one.
    f.put(data, "a;b,c\0"sv);
    f.put(delims, ";\0,\0\0"sv);
    CHECK(f.call(token, {data, delims}) == data);
    CHECK(f.call(token, {0, delims + 2}) == data + 2 && f.env.token_cursor == data + 4);
    f.put(data + 32, "x;y\0"sv);
    CHECK(f.call(token, {data + 32, delims}) == data + 32 && f.env.token_cursor == data + 34);

    // No delimiters: whole string, no write. Delimiters are read before any write.
    CHECK(f.call(token, {data + 34, delims + 4}) == data + 34 && f.env.token_cursor == data + 35);
    CHECK(f.call(token, {data + 34, data + 34}) == 0 && f.env.token_cursor == data + 35);

    // Raw bytes above ASCII are ordinary token bytes or delimiters.
    f.put(data, "\x80\xe9\x80q\0"sv);
    f.put(delims, "\x80\0"sv);
    CHECK(f.call(token, {data, delims}) == data + 1 && f.holds(data, "\x80\xe9\0q\0"sv));
}

void token_faults() {
    Fixture f;
    f.put(delims, ";\0"sv);
    f.refused_by_limit(token, {0, delims});
    f.put(data, "a;b\0"sv);
    CHECK(f.call(token, {data, delims}) == data);
    f.refused_load(token, {0, unmapped}, unmapped);
    f.refused_load(token, {unmapped, delims}, unmapped);
    CHECK(f.call(token, {0, delims}) == data + 2);

    // Read-only strings work until a terminator must be written.
    f.map(unmapped + page, Rights::read, "a;b\0"sv);
    f.refused(token, {unmapped + page, delims});
    CHECK(f.holds(unmapped + page, "a;b\0"sv));
    CHECK(f.call(token, {unmapped + page + 2, delims}) == unmapped + page + 2);
    CHECK(f.env.token_cursor == unmapped + page + 3);

    // The byte after a found delimiter is not read until the next call.
    f.put(delims + page - 2, "a;"sv);
    CHECK(f.call(token, {delims + page - 2, delims}) == delims + page - 2);
    f.refused_load(token, {0, delims}, delims + page);

    // A delimiter in the last guest byte leaves no continuation address.
    f.map(last_page);
    f.put(minus_one - 1, "a;"sv);
    CHECK(f.call(token, {minus_one - 1, delims}) == minus_one - 1 && f.env.token_cursor == 0);
    f.refused(token, {0, delims});
}

void moves() {
    constexpr u32 inner = data + 100;
    for (u32 size : {1u, 3u, 4u, 511u, 512u, 513u, page + 3}) {
        for (u32 distance : {0u, 1u, 2u, 700u}) {
            for (bool forward : {false, true}) {
                Fixture f;
                f.pattern();
                const u32 to = forward ? inner + distance : inner;
                const u32 from = forward ? inner : inner + distance;
                auto expected = f.bytes(data, data_size);
                const auto before = expected;
                for (u32 i = 0; i < size; ++i) expected[to - data + i] = before[from - data + i];
                const bool overlap = distance != 0 && distance < size;
                if (overlap) f.refused_by_limit(copy, {to, from, size});
                CHECK(f.call(overlap ? move : copy, {to, from, size}) == to);
                CHECK(f.bytes(data, data_size) == expected);
            }
        }
    }
}

void fills() {
    for (u32 size : {1u, 512u, 513u, page + 1}) {
        Fixture f;
        f.pattern();
        auto expected = f.bytes(data, data_size);
        for (u32 i = 0; i < size; ++i) expected[page - 1 + i] = 0xa5;
        CHECK(f.call(set, {data + page - 1, 0x123456a5, size}) == data + page - 1);
        CHECK(f.bytes(data, data_size) == expected);
    }
}

void transfer_faults() {
    for (auto service : {copy, move, set}) {
        Fixture f;
        CHECK(f.call(service, {0, unmapped, 0}) == 0);  // zero bytes: no access
        f.refused_by_limit(service, {data, delims, string_detail::transfer_limit + 1});
        f.refused_by_limit(service, {data, delims, minus_one});
        f.pattern();
        // The first destination page is writable; none of it may change.
        f.refused(service, {data + data_size - 600, delims, 601});
    }
    for (auto service : {copy, move}) {
        Fixture f;
        f.refused_load(service, {data, delims + page - 600, 601}, delims + page);
        f.refused_load(service, {data, far_unmapped, string_detail::transfer_limit}, far_unmapped);
        f.map(last_page);
        f.put(minus_one - 3, "last"sv);
        CHECK(f.call(service, {data, minus_one - 3, 4}) == data && f.holds(data, "last"sv));
        f.refused(service, {data, minus_one - 3, 5});
    }
    Fixture f;
    f.map(last_page);
    CHECK(f.call(set, {minus_one - 3, 'x', 4}) == minus_one - 3);
    f.refused(set, {minus_one - 3, 'y', 5});
    CHECK(f.holds(minus_one - 3, "xxxx"sv));
    f.refused(Service::tick_count, {data, delims, 1});
}

void string_bounds() {
    constexpr u32 base = 0x100000, limit = string_detail::string_limit;
    Fixture f;
    const std::vector<char> filler(page, 'a');
    for (u32 offset = 0; offset <= limit; offset += page)
        f.map(base + offset, Rights::read_write, {filler.data(), filler.size()});
    f.put8(base + limit, 0);
    CHECK(f.call(length, {base}) == limit);
    f.put8(base + limit, 'a');
    f.put8(base + limit + 1, 0);
    f.refused_by_limit(length, {base});
    f.refused_by_limit(compare, {base, base});
    f.refused_by_limit(token, {base, data});
    f.refused_by_limit(token, {data, base});

    f.map(last_page);
    CHECK(f.call(length, {minus_one}) == 0);
    f.put8(minus_one, 'a');
    f.refused_by_limit(length, {minus_one});
}
}  // namespace

int main() {
    lengths_and_order();
    tokens();
    token_faults();
    moves();
    fills();
    transfer_faults();
    string_bounds();
}
