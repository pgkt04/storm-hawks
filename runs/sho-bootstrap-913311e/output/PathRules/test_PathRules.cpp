// Synthetic RAM, policies and call frames; no guest image, code or host paths.
#include "path_rules.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <span>
#include <string>
#include <string_view>

namespace whole {
LocalInput sample_input() { std::abort(); } // a path operation must never sample the host
}

namespace {
using namespace whole;
using Profile = command_guard::Profile;
using Rights = GuestMemory::Rights;
constexpr Site call{0x403739, 6, Site::whole_instruction};
constexpr std::array edges{CallEdge{0x404085, 0x403570, 0x40408a},
                           CallEdge{0x404e56, 0x403570, 0x404e5b}};
constexpr u32 stack_lo = 0x3000, stack_hi = 0x5000, page = GuestMemory::page_size;
constexpr char module[] = R"(C:\Storm Hawks Sky Race\dev\game\sho.exe)";
constexpr std::string_view cave_in = R"(C:\Storm Hawks Sky Race\dev\game\..\res)";
constexpr std::string_view cave_out = R"(C:\Storm Hawks Sky Race\dev\res)";
constexpr std::string_view packed_in = R"(C:\Storm Hawks Sky Race\dev\game\..\big_res_packed)";
constexpr std::string_view packed_out = R"(C:\Storm Hawks Sky Race\dev\big_res_packed)";
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"PathRules line %d: %s\n", __LINE__, #x); std::abort(); } } while (false)

template<std::size_t N>
constexpr auto prefix(const char (&cwd)[N]) {
    std::array<u8, 16 + 3 * sizeof(module) + 2 + N> a{0x10, 0, 0x30, 0, 0x3b, 0, 0x30};
    std::size_t n = 16;
    a[n++] = '"';
    for (char c : std::string_view(module)) a[n++] = u8(c);
    a[n++] = '"'; a[n++] = 0;
    for (char c : module) a[n++] = u8(c);
    for (char c : module) a[n++] = u8(c);
    for (char c : cwd) a[n++] = u8(c);
    return a;
}
constexpr auto cave = prefix(R"(C:\runs\offline\cave_track)");
constexpr auto saharr = prefix(R"(C:\runs\offline\saharr_test_2)");
static_assert(command_guard::accepts(Profile::cave_track, command_guard::expected, cave));
static_assert(command_guard::accepts(Profile::saharr_test_2, command_guard::expected, saharr));

enum class Expect { ok, blocked, fault };

struct Fixture {
    Client m{edges, 0x400000, 0x500000, stack_lo, stack_hi, 40};
    const u32 dest, p, entry, object;
    u32 block{};
    static constexpr u32 offset = page - 13;

    Fixture(unsigned parent = 0, Profile profile = Profile::cave_track, bool readonly_tail = false,
            int frame_delta = 0, bool has_caller = true)
        : dest(readonly_tail ? 0x3f80 : 0x3ff0), p(dest - 0x74), entry(p + 0x188),
          object(entry + (parent ? 0x3c : 0x50)) {
        m.stack = {stack_lo, stack_hi};
        const auto& edge = edges.at(parent);
        std::array<u8, 2 * page> initial;
        initial.fill(0xa5);
        const auto word = [&](u32 where, u32 value) {
            for (int i = 0; i < 4; ++i) initial[where - stack_lo + i] = u8(value >> (i * 8));
        };
        word(p, dest);
        word(entry, u32(edge.resume));
        word(entry + 4, object);
        CHECK(m.ram.map_page(call, stack_lo, Rights::read_write, std::span(initial).first(page)) == Status::ok);
        CHECK(m.ram.map_page(call, stack_lo + page, readonly_tail ? Rights::read : Rights::read_write,
                             std::span(initial).last(page)) == Status::ok);
        if (has_caller) {
            CHECK(m.policy.call(CallKind::direct, edge.site, edge.target, edge.resume,
                                u32(int(entry) + frame_delta + 4)).status == CallStatus::ok);
            m.callers[0] = parent ? 0x404e00 : 0x403f70;
        }
        const std::span<const u8> selected = profile == Profile::cave_track
            ? std::span<const u8>(cave) : std::span<const u8>(saharr);
        CHECK(m.ram.map_page(call, command_page, Rights::read_write, selected, 0, u32(selected.size())) == Status::ok);
        m.environment.path_profile = profile;
        m.environment.command_line_address = command_guard::expected.command_line_address;
        reg(esp, p); reg(4, dest); reg(24, object);
        CHECK(GuestHeap::allocate(m.ram, call, 2 * page, block) == Status::ok);
        point(block + offset); // one initialized buffer can straddle two pages of the same allocation
    }

    void reg(unsigned off, u32 word) {
        for (unsigned i = 0; i < 4; ++i) m.regs.gpr[off + i] = u8(word >> (8 * i));
    }
    void put(u32 where, u32 word) { CHECK(m.ram.store(call, where, word) == Status::ok); }
    void put8(u32 where, u8 byte) { CHECK(m.ram.store(call, where, byte) == Status::ok); }
    u8 get(u32 where) {
        u8 b{}; CHECK(m.ram.load(call, where, b) == Status::ok); return b;
    }
    void point(u32 src) { put(p + 4, src); reg(0, src); }
    void text(u32 address, std::string_view path, bool nul = true) {
        const auto bytes = std::span(reinterpret_cast<const u8*>(path.data()), path.size());
        CHECK(m.ram.store_bytes(call, address, bytes) == Status::ok);
        if (nul) put8(address + u32(path.size()), 0);
    }
    void input(std::string_view path) { text(block + offset, path); }

    // Verify every byte from the pending return through the parent's result
    // object, not just a canary. A refusal must publish no architectural change.
    void invoke(Expect expected = Expect::blocked, std::string_view output = {}, Status fault = Status::ok,
                u32 pc = call.va) {
        std::array<u8, 0x204> before;
        for (u32 i = 0; i < before.size(); ++i) before[i] = get(p - 4 + i);
        auto registers = m.regs.gpr;
        const auto budget = m.remaining;
        const auto depth = m.policy.depth();
        try {
            local_call(m, pc, Service::path_canonicalize);
            CHECK(expected == Expect::ok);
        } catch (const Blocked& e) {
            CHECK(expected == Expect::blocked && e.site == pc);
        } catch (const Fault& e) {
            CHECK(expected == Expect::fault && e.reason == Stop::memory && e.pc == pc && e.memory == fault);
        }
        for (u32 i = 0; i < before.size(); ++i) {
            const auto addr = p - 4 + i;
            if (expected == Expect::ok) {
                if (i < 4) before[i] = u8((pc + 6) >> (8 * i));
                if (addr >= dest && addr - dest <= output.size())
                    before[i] = addr - dest == output.size() ? 0 : u8(output[addr - dest]);
            }
            CHECK(get(addr) == before[i]);
        }
        if (expected == Expect::ok) {
            for (unsigned i = 0; i < 4; ++i) {
                registers[i] = u8(1u >> (8 * i));
                registers[esp + i] = u8((p + 8) >> (8 * i));
            }
        }
        CHECK(m.regs.gpr == registers && m.policy.depth() == depth && m.remaining == budget - (expected == Expect::ok));
    }
};

void positive() {
    for (const auto profile : {Profile::cave_track, Profile::saharr_test_2}) {
        for (unsigned parent : {0u, 1u}) {
            for (bool packed : {false, true}) {
                Fixture f(parent, profile);
                const auto in = packed ? packed_in : cave_in;
                f.input(in);
                f.invoke(Expect::ok, packed ? packed_out : cave_out);
                for (u32 i = 0; i < in.size(); ++i) CHECK(f.get(f.block + Fixture::offset + i) == u8(in[i]));
                CHECK(f.get(f.block + Fixture::offset + u32(in.size())) == 0);
            }
        }
    }
}

void spelling() {
    Fixture f;
    for (std::string_view path : {"", ".", "..", "../res", "..\\res", "res", "C:..\\res", "C:\\res",
             R"(c:\Storm Hawks Sky Race\dev\game\..\res)", R"(D:\Storm Hawks Sky Race\dev\game\..\res)",
             R"(C:\Storm Hawks Sky Race\dev\Game\..\res)", R"(C:/Storm Hawks Sky Race/dev/game/../res)",
             R"(C:\runs\offline\cave_track\..\res)", R"(\\server\share\res)", R"(\\?\C:\res)",
             R"(\\.\CON)", R"(\??\C:\res)", R"(C:\Storm Hawks Sky Race\dev\res)",
             R"(C:\Storm Hawks Sky Race\dev\game\..\RES)", R"(C:\Storm Hawks Sky Race\dev\game\..\re?)",
             R"(C:\Storm Hawks Sky Race\dev\game\..\*)", R"(C:\Storm Hawks Sky Race\dev\game\..\CON)",
             R"(C:\Storm Hawks Sky Race\dev\game\..\res:stream)", R"(C:\Storm Hawks Sky Race\dev\game\..\res.)",
             R"(C:\Storm Hawks Sky Race\dev\game\..\res )", R"(C:\Storm Hawks Sky Race\dev\game\..\\res)",
             R"(C:\Storm Hawks Sky Race\dev\game\.\..\res)", R"(C:\Storm Hawks Sky Race\dev\game\..\res\)",
             R"(C:\Storm Hawks Sky Race\dev\game\..\res\resources.xml)", R"(C:\Storm Hawks Sky Race\dev\game\..\..\res)"}) {
        f.input(path); f.invoke();
    }
    std::string non_ascii(cave_in);
    non_ascii[4] = char(0x80);
    f.input(non_ascii); f.invoke();
    f.input(std::string(260, 'x')); f.invoke(); // NUL exists, but outside MAX_PATH
}

void aliases_and_frames() {
    Fixture f;
    f.input(cave_in);
    const u32 src = f.block + Fixture::offset;
    for (u32 dest : {0u, f.p - 4, f.p, f.p + 4, f.dest - 1, f.dest + 1, src, src + 1,
                     src - 1, f.entry, f.object, command_page, UINT32_MAX}) {
        f.put(f.p, dest); f.reg(4, dest); f.invoke();
    }
    f.put(f.p, f.dest); f.reg(4, f.dest);
    for (u32 addr : {0u, f.p - 4, f.p - 3, f.p, f.p + 4, f.dest - 1, f.dest, f.dest + 1,
                     f.dest + 259, f.entry, f.object, command_guard::expected.module_name, UINT32_MAX}) {
        f.point(addr); f.invoke();
    }
    f.point(src);
    f.reg(0, src + 1); f.invoke(); f.reg(0, src);
    f.reg(4, f.dest - 1); f.invoke(); f.reg(4, f.dest);
    f.reg(24, f.object + 4); f.invoke(); f.reg(24, f.object);
    f.put(f.entry + 4, f.object + 4); f.invoke(); f.put(f.entry + 4, f.object);
    f.put(f.entry, 0x404e5b); f.invoke(); f.put(f.entry, 0x40408a);
    ++f.m.callers[0]; f.invoke(); --f.m.callers[0];
    for (u32 pc : {0x40372du, 0x40373au, 0x40374eu, 0x4037b7u, 0x7234fcu, 0x79f91cu})
        f.invoke(Expect::blocked, {}, Status::ok, pc);
    for (auto site : {Site{call.va, 5, Site::whole_instruction}, Site{call.va, 6, 0}}) {
        Frame frame(f.m, f.m.environment, site);
        try { path_rules::canonicalize(frame, f.m); CHECK(false); }
        catch (const Blocked& e) { CHECK(e.site == call.va && !frame.has_result()); }
    }
    for (int adjustment : {-4, 4}) { Fixture g(0, Profile::cave_track, false, adjustment); g.input(cave_in); g.invoke(); }
    Fixture none(0, Profile::cave_track, false, 0, false); none.input(cave_in); none.invoke();
    Fixture impersonated;
    impersonated.input(cave_in);
    impersonated.m.callers[0] = 0x404e00;
    impersonated.put(impersonated.entry, 0x404e5b);
    impersonated.put(impersonated.entry + 4, impersonated.entry + 0x3c);
    impersonated.reg(24, impersonated.entry + 0x3c);
    impersonated.invoke(); // guest slot and bookkeeping agree, shadow edge still belongs to the other parent
    Fixture held;
    held.input(cave_in);
    const auto hold = held.m.policy.hold_return();
    CHECK(held.m.policy.holds(hold));
    held.invoke();
    Fixture other(1);
    Frame wrong_env(f.m, other.m.environment, call);
    Frame wrong_ram(other.m, f.m.environment, call);
    for (auto* frame : {&wrong_env, &wrong_ram}) {
        try { path_rules::canonicalize(*frame, f.m); CHECK(false); }
        catch (const Blocked& e) { CHECK(e.site == call.va && !frame->has_result()); }
    }
}

void allocations_and_faults() {
    Fixture f;
    const auto len = u32(cave_in.size());
    // Adjacent live guest allocations. Even a NUL immediately following the
    // first allocation does not terminate its argument. No origin splicing.
    u32 next{};
    CHECK(GuestHeap::allocate(f.m.ram, call, 8, next) == Status::ok && next == f.block + 2 * page);
    f.text(next - len, cave_in, false); f.put8(next, 0); f.point(next - len); f.invoke();
    f.point(next + 8); f.invoke(); // mapped page padding is not a live byte
    f.point(next + 6); f.put8(next + 6, 'C'); f.invoke(Expect::fault, {}, GuestMemory::uninitialized);
    f.input(cave_in); f.point(f.block + Fixture::offset);
    CHECK(GuestHeap::release(f.m.ram, call, f.block) == Status::ok); f.invoke();
    // A trusted setup page in the heap VA window isn't an allocation either.
    constexpr u32 foreign = GuestHeap::base + GuestHeap::arena_bytes - page;
    CHECK(f.m.ram.map_page(call, foreign, Rights::read_write) == Status::ok);
    f.text(foreign, cave_in); f.point(foreign); f.invoke();
    Fixture shrunk;
    shrunk.input(cave_in);
    u32 result{};
    CHECK(GuestHeap::resize(shrunk.m.ram, call, shrunk.block, Fixture::offset + len, result) == Status::ok);
    CHECK(result == shrunk.block);
    shrunk.invoke(); // removed NUL cannot be obtained from the old suffix
    Fixture ro(0, Profile::cave_track, true);
    ro.input(cave_in); ro.invoke(Expect::fault, {}, GuestMemory::denied); // even untouched MAX_PATH tail must fit
}

void profiles() {
    Fixture f;
    f.input(packed_in);
    f.m.environment.path_profile.reset(); f.invoke();
    f.m.environment.path_profile = static_cast<Profile>(91); f.invoke();
    f.m.environment.path_profile = Profile::cave_track;
    ++f.m.environment.command_line_address; f.invoke(); --f.m.environment.command_line_address;
    for (u32 i = 0; i < cave.size(); ++i) {
        f.put8(command_page + i, u8(cave[i] ^ 1)); f.invoke(); f.put8(command_page + i, cave[i]);
    }
    Fixture g(1, Profile::saharr_test_2);
    g.input(packed_in); g.m.environment.path_profile = Profile::cave_track; g.invoke();
}
} // namespace

int main() {
    positive(); spelling(); aliases_and_frames(); allocations_and_faults(); profiles();
}
