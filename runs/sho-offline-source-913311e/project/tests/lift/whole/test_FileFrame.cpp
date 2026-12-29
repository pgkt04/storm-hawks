// Invented records, caller receipts, data and stack only. No guest code or dispatch.
#include "module_attributes.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <span>
#include <string_view>

namespace {
using namespace whole;
using Ram = GuestMemory;
using Rights = Ram::Rights;
using Profile = command_guard::Profile;
constexpr u32 page = Ram::page_size, split = 0x4000, lo = split - page, hi = split + page;
constexpr Site probe{0x419ec4, 6, Site::whole_instruction};
constexpr auto rw = Rights::read_write;
constexpr auto ok = Status::ok;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "FileFrame:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

u8 byte(Ram& ram, u32 address) {
    u8 value{};
    CHECK(ram.load(probe, address, value) == ok);
    return value;
}

template<class T = u8>
void unknown(Ram& ram, u32 address, u32 first) {
    T value = static_cast<T>(-1);
    CHECK(ram.load(probe, address, value) == Ram::uninitialized);
    CHECK(value == static_cast<T>(-1));
    const auto fault = ram.last_fault();
    CHECK(fault && fault->address == address && fault->failed_at == first &&
          fault->access == Ram::Access::load && fault->size == sizeof(T));
}

void partial_records() {
    constexpr std::array<u8, 4> prefix{0x36, 0xf8, 1, 2};
    std::array<u8, page> fill;
    fill.fill(0x72);
    for (u32 offset = 0; offset <= 36; ++offset) {
        Ram ram;
        CHECK(ram.map_page(probe, lo, rw, fill) == ok);
        CHECK(ram.map_page(probe, split, rw, fill) == ok);
        const u32 a = split - offset;
        CHECK(ram.store_partial(probe, a, prefix, 36) == ok);
        CHECK(byte(ram, a - 1) == 0x72 && byte(ram, a + 36) == 0x72);
        for (u32 i = 0; i < 4; ++i) CHECK(byte(ram, a + i) == prefix[i]);
        for (u32 i = 4; i < 36; ++i) unknown(ram, a + i, a + i);
        unknown<std::uint64_t>(ram, a, a + 4);
        unknown<u16>(ram, a + 35, a + 35);
        CHECK(ram.check_word_store(probe, a + 4) == ok);
        unknown<u32>(ram, a + 4, a + 4);

        Ram snapshot = ram;
        CHECK(ram.store(probe, a + 5, u32{0x01020304}) == ok);
        CHECK(byte(ram, a + 5) == 4 && byte(ram, a + 8) == 1);
        unknown(ram, a + 4, a + 4);
        unknown(ram, a + 9, a + 9);
        unknown(snapshot, a + 5, a + 5);
        CHECK(ram.store_bytes(probe, a + 4, std::span(fill).first(32)) == ok);
        for (u32 i = 4; i < 36; ++i) CHECK(byte(ram, a + i) == 0x72);
        CHECK(ram.store_partial(probe, a, prefix, 36) == ok);
        unknown<u32>(ram, a + 4, a + 4);
        CHECK(snapshot.store_partial(probe, a + 3, {}, 2) == ok);
        unknown(snapshot, a + 3, a + 3);
        CHECK(byte(ram, a + 3) == 2);
    }
    Ram ram;
    CHECK(ram.map_page(probe, lo, rw, fill) == ok);
    CHECK(ram.map_page(probe, split, rw, fill, 0, 35) == ok);
    CHECK(ram.store_partial(probe, split - 4, prefix, 40) == Ram::denied);
    for (u32 i = split - 4; i < split + 35; ++i) CHECK(byte(ram, i) == 0x72);
    CHECK(ram.store_partial(probe, lo, prefix, 3) == Ram::oversized);
    CHECK(ram.store_partial(probe, lo, prefix, page + 1) == Ram::oversized);
    CHECK(ram.store_partial(probe, UINT32_MAX - 3, prefix, 5) == Ram::wrap);
    CHECK(ram.store_partial(probe, lo + 3, {}, page) == ok);
    CHECK(byte(ram, lo + 2) == 0x72 && byte(ram, split + 3) == 0x72);
    for (u32 i = 3; i < page + 3; ++i) unknown(ram, lo + i, lo + i);
    CHECK(ram.store_partial(probe, split - 2, prefix, 4) == ok);
    CHECK(byte(ram, split - 2) == 0x36 && byte(ram, split + 1) == 2);
    unknown(ram, split + 2, split + 2);
}

void heap_records() {
    Ram ram;
    u32 a{}, b{}, moved{};
    constexpr std::array<u8, 2> prefix{12, 34};
    CHECK(GuestHeap::allocate(ram, probe, page, a) == ok);
    CHECK(GuestHeap::allocate(ram, probe, page, b) == ok && a + page == b);
    CHECK(ram.store(probe, b - 4, u32{0xabababab}) == ok);
    CHECK(ram.store(probe, b, u32{0xcdcdcdcd}) == ok);
    CHECK(ram.store_partial(probe, b - 4, prefix, 8) == Ram::denied);
    CHECK(byte(ram, b - 4) == 0xab && byte(ram, b - 1) == 0xab && byte(ram, b) == 0xcd);
    CHECK(ram.store_partial(probe, b - 4, prefix, 4) == ok);
    CHECK(GuestHeap::resize(ram, probe, a, 2 * page, moved) == ok && moved != a);
    CHECK(byte(ram, moved + page - 4) == 12 && byte(ram, moved + page - 3) == 34);
    unknown<u16>(ram, moved + page - 2, moved + page - 2);
    CHECK(ram.store_partial(probe, moved + page - 1, prefix, 8) == ok);
    CHECK(byte(ram, moved + page) == 34);
    unknown(ram, moved + page + 1, moved + page + 1);
}

constexpr char path[] = "C:/Storm Hawks Sky Race/dev/game/paths.xml";
constexpr char module[] = R"(C:\Storm Hawks Sky Race\dev\game\sho.exe)";
constexpr std::array<u8, 281> payload{0x42, 0x37}; // synthetic trusted storage identity only
constexpr std::array edges{CallEdge{0x404880, 0x404190, 0x404885},
                           CallEdge{0x404371, 0x419df0, 0x404373},
                           CallEdge{0x404370, 0x419df0, 0x404373}};

template<std::size_t N>
constexpr auto command(const char (&cwd)[N]) {
    std::array<u8, 16 + 3 * sizeof(module) + 2 + N> bytes{0x10, 0, 0x30, 0, 0x3b, 0, 0x30};
    unsigned n = 16;
    bytes[n++] = '"';
    for (char c : std::string_view(module)) bytes[n++] = u8(c);
    bytes[n++] = '"';
    bytes[n++] = 0;
    for (char c : module) bytes[n++] = u8(c);
    for (char c : module) bytes[n++] = u8(c);
    for (char c : cwd) bytes[n++] = u8(c);
    return bytes;
}
constexpr auto cave = command(R"(C:\runs\offline\cave_track)");
constexpr auto saharr = command(R"(C:\runs\offline\saharr_test_2)");
static_assert(command_guard::accepts(Profile::cave_track, command_guard::expected, cave));
static_assert(command_guard::accepts(Profile::saharr_test_2, command_guard::expected, saharr));

enum class Expect { blocked, success, denied, undefined };
struct Fixture {
    Client m{edges, 0x400000, 0x500000, lo, hi, 50};
    const u32 out, p, caller;
    u32 root{}, fs{}, buffer{}, src{};

    explicit Fixture(u32 dest = split - 16, Profile profile = Profile::saharr_test_2,
                     Rights upper = rw, unsigned inner = 1, u32 parent_delta = 0, Rights lower = rw)
        : out(dest), p(out - 0x54), caller(p + 0x88) {
        m.stack = {lo, hi};
        m.environment.command_line_address = command_page + 16;
        m.environment.path_profile = profile;
        m.module_paths = payload;
        const auto prefix = profile == Profile::cave_track ? std::span<const u8>(cave) : std::span<const u8>(saharr);
        CHECK(m.ram.map_page(probe, command_page, rw, prefix, 0, u32(prefix.size())) == ok);
        CHECK(GuestHeap::reserve_new_storage(m.ram, probe, 0x40, root) == ok);
        CHECK(GuestHeap::reserve_new_storage(m.ram, probe, 0x20, fs) == ok);
        CHECK(GuestHeap::allocate(m.ram, probe, 2 * page, buffer) == ok);
        src = buffer + page - 11;
        for (u32 i = 0; i < sizeof(path); ++i) put8(src + i, u8(path[i]));
        for (u32 base : {exception_list_address, 0x8a7000u, 0xa53000u, 0xa67000u})
            CHECK(m.ram.map_page(probe, base, rw) == ok);
        put(exception_list_address, out + 36);
        put(0x8a7e78, 0x419df0);
        put(0xa53f10, root);
        put(root + 12, fs);
        put(fs, 0x8a7e74);
        std::array<u8, 2 * page> stack;
        stack.fill(0xad);
        const auto word = [&](u32 where, u32 value) {
            for (u32 i = 0; i < 4; ++i) stack[where - lo + i] = u8(value >> (8 * i));
        };
        word(p, src); word(p + 4, 0); word(p + 8, out); word(p + 0x10, root);
        word(p + 0x78, caller + 0xd0); word(p + 0x80, 2); word(p + 0x84, 0x404373);
        word(caller, caller + 0x94); word(caller + 4, 0); word(caller + 0xa8, sizeof(path) - 1);
        word(caller + 0xd8, 5); word(caller + 0xdc, 0x404885);
        CHECK(m.ram.map_page(probe, lo, lower, std::span(stack).first(page)) == ok);
        CHECK(m.ram.map_page(probe, split, upper, std::span(stack).last(page)) == ok);
        reg(esp, p); reg(0, src); reg(12, fs + 4); reg(20, 0); reg(24, 0xa67bb0); reg(28, caller + 0x94);
        // Synthetic policy receipts, not a virtual transfer or guest CALL.
        const auto receipt = [&](unsigned i, u32 pointer) {
            const auto& e = edges.at(i);
            CHECK(m.policy.call(CallKind::direct, e.site, e.target, e.resume, pointer).status == CallStatus::ok);
        };
        receipt(0, caller + 0xe0 + parent_delta);
        if (inner) receipt(inner, caller);
        m.callers[0] = 0x4046d0; m.callers[1] = 0x404190;
    }
    void reg(unsigned off, u32 value) {
        for (u32 i = 0; i < 4; ++i) m.regs.gpr[off + i] = u8(value >> (8 * i));
    }
    void put(u32 a, u32 value) { CHECK(m.ram.store(probe, a, value) == ok); }
    void put8(u32 a, u8 value) { CHECK(m.ram.store(probe, a, value) == ok); }
    void point(u32 a) { put(p, a); reg(0, a); }

    template<Profile Build = Profile::saharr_test_2>
    void check(Expect expected = Expect::blocked, Site site = probe) {
        std::array<u8, 0x188> before;
        for (u32 i = 0; i < before.size(); ++i) before[i] = byte(m.ram, p - 4 + i);
        const auto old = m.regs.gpr;
        const auto budget = m.remaining;
        const auto depth = m.policy.depth();
        Frame frame(m, m.environment, site);
        try {
            module_attributes::query<Build, payload>(frame, m);
            CHECK(expected == Expect::success && frame.result() == 1);
        } catch (const Blocked& e) {
            CHECK(expected == Expect::blocked && e.site == site.va);
        } catch (const Fault& e) {
            CHECK(e.reason == Stop::memory && e.pc == site.va);
            CHECK((expected == Expect::denied && e.memory == Ram::denied) ||
                  (expected == Expect::undefined && e.memory == Ram::uninitialized));
        }
        CHECK(frame.has_result() == (expected == Expect::success));
        CHECK(m.regs.gpr == old && m.remaining == budget && m.policy.depth() == depth);
        for (u32 i = 0; i < before.size(); ++i) {
            const u32 a = p - 4 + i;
            if (expected == Expect::success && a >= out && a < out + 36) {
                if (a < out + 4) CHECK(byte(m.ram, a) == (a == out));
                else unknown(m.ram, a, a);
            } else CHECK(byte(m.ram, a) == before[i]);
        }
    }
};

void admission() {
    Fixture{}.check(Expect::success);
    Fixture{split - 4, Profile::cave_track}.check<Profile::cave_track>(Expect::success);
    Fixture{split - 36}.check(Expect::success);
    Fixture{split - 17}.check(); // matching but misaligned caller receipts
    Fixture{split - 32, Profile::saharr_test_2, Rights::read}.check(Expect::denied);
    Fixture{split + 0x54, Profile::saharr_test_2, rw, 1, 0, Rights::read}.check(Expect::denied);
    Fixture{split - 4, Profile::saharr_test_2, rw, 0}.check();
    Fixture{split - 4, Profile::saharr_test_2, rw, 2}.check();
    Fixture{split - 4, Profile::saharr_test_2, rw, 1, 4}.check();
    Fixture{}.check<Profile::cave_track>();
    Fixture{}.check(Expect::blocked, {probe.va + 1, 6, Site::whole_instruction});
    Fixture{}.check(Expect::blocked, {probe.va, 5, Site::whole_instruction});
    Fixture{}.check(Expect::blocked, {probe.va, 6, 0});
    { Fixture f; f.m.environment.path_profile.reset(); f.check(); }
    { Fixture f; f.m.environment.command_line_address++; f.check(); }
    { Fixture f; auto copy = payload; f.m.module_paths = copy; f.check(); }
    { Fixture f; f.m.module_paths = std::span(payload).first(280); f.check(); }
    { Fixture f; f.m.module_paths = {}; f.check(); }
    for (u32 a : {command_page, command_page + 0x64, command_page + 0x8d, command_page + 170}) {
        Fixture f; f.put8(a, 0xff); f.check();
    }
    for (unsigned r : {0u, 12u, esp, 20u, 24u, 28u}) { Fixture f; f.reg(r, 0x1234); f.check(); }
    for (unsigned d : {0u, 1u}) { Fixture f; f.m.callers[d] = 0x419df0; f.check(); }
    { Fixture f; f.m.stack.end = f.caller + 0xfb; f.check(); }
    { Fixture f; f.m.stack.begin = f.p - 3; f.check(); }
    { Fixture f; f.put(0x8a7e78, 0x41a010); f.check(); }
    { Fixture f; f.put(0xa53f10, f.fs); f.check(); }
    { Fixture f; f.put(f.root + 12, f.root); f.check(); }
    { Fixture f; f.put(f.fs, 0x8a7e78); f.check(); }
    { Fixture f; f.put8(0xa67ba8, 1); f.check(); }
    { Fixture f; f.put(exception_list_address, f.out); f.check(); }
    for (u32 off : {4u, 8u, 0x10u, 0x78u, 0x80u, 0x84u, 0x88u, 0x8cu, 0x130u, 0x160u, 0x164u}) {
        Fixture f; f.put(f.p + off, off == 0x130 ? 0 : 0x12345678u); f.check();
    }
    for (u32 offset : {0u, 4u, 0x50u, 0x58u, 0x78u, 0x84u, 0x8cu}) {
        Fixture f; f.put(f.p + 8, f.p + offset); f.check();
    }
    { Fixture f; f.put(f.p + 8, f.p - 4); f.check(); }
    { Fixture f; f.put(f.p + 8, f.src); f.check(); }
    { Fixture f; f.put(f.p + 0x8c, f.out); f.check(); }
    { Fixture f; f.point(f.out); f.check(); }
    { Fixture f; f.point(UINT32_MAX - 1); f.check(); }
    { Fixture f; f.point(f.buffer + 2 * page - sizeof(path) + 1); f.check(); }
    { Fixture f; f.point(f.buffer); f.check(Expect::undefined); }
    { Fixture f; CHECK(GuestHeap::release(f.m.ram, probe, f.buffer) == ok); f.check(); }
    for (u32 i = 0; i < sizeof(path); ++i) {
        Fixture f; f.put8(f.src + i, u8(path[i] ^ 0x20)); f.check();
    }
    { Fixture f; f.put8(f.src + 2, '\\'); f.check(); }
    { Fixture f; f.put8(f.src + 5, 0); f.check(); }
    { Fixture f; f.point(f.src + sizeof(path) - sizeof("paths.xml")); f.check(); }
}
} // namespace

int main() {
    partial_records();
    heap_records();
    admission();
}
