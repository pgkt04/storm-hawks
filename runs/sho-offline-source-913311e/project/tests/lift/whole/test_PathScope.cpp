// Guest RAM and policy records only; link with whole/service.cpp, no loader or guest binary.
#include "getenv_res_path.hpp"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <span>
#include <string_view>

namespace whole {
LocalInput sample_input() { std::abort(); } // a guest environment query may never sample the host
}

namespace {
using namespace whole;
using Rights = GuestMemory::Rights;
using Profile = command_guard::Profile;
constexpr Site site{0x404204, 6, Site::whole_instruction};
constexpr CallEdge parent{0x404880, 0x404190, 0x404885};
constexpr std::array edges{parent, CallEdge{0x404880, 0x404191, 0x404885},
                           CallEdge{0x404881, 0x404190, 0x404885}, CallEdge{0x404882, 0x404190, 0x404887}};
constexpr u32 sp = 0x3700, slot = sp + 0xd8, key = 0x8a6cb4, out_env = 0xa6b0d8;
constexpr u32 env = command_guard::expected.envp;
constexpr char module[] = R"(C:\Storm Hawks Sky Race\dev\game\sho.exe)";
constexpr char name[] = "BW_RES_PATH";
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "PathScope line %d: %s\n", __LINE__, #x); std::abort(); } } while (false)

template<std::size_t N>
constexpr auto prefix(const char (&cwd)[N]) {
    std::array<u8, 16 + 3 * sizeof(module) + 2 + N> bytes{0x10, 0, 0x30, 0, 0x3b, 0, 0x30};
    std::size_t i = 16;
    bytes[i++] = '"';
    for (char c : std::string_view(module)) bytes[i++] = u8(c);
    bytes[i++] = '"';
    bytes[i++] = 0;
    for (char c : module) bytes[i++] = u8(c);
    for (char c : module) bytes[i++] = u8(c);
    for (char c : cwd) bytes[i++] = u8(c);
    return bytes;
}
constexpr auto cave = prefix(R"(C:\runs\offline\cave_track)");
constexpr auto saharr = prefix(R"(C:\runs\offline\saharr_test_2)");
static_assert(command_guard::accepts(Profile::cave_track, command_guard::expected, cave));
static_assert(command_guard::accepts(Profile::saharr_test_2, command_guard::expected, saharr));

enum class Damage { none, key_nul, vector, prefix_end, unpublished };
enum class Outcome { absent, blocked, denied, unmapped };

struct Fixture {
    Client m{edges, 0x400000, 0x500000, 0x3000, 0x4000, 42};

    void put(u32 address, u32 value) { CHECK(m.ram.store(site, address, value) == Status::ok); }
    u32 get(u32 address) {
        u32 val{};
        CHECK(m.ram.load(site, address, val) == Status::ok);
        return val;
    }
    void byte(u32 address, u8 value) { CHECK(m.ram.store(site, address, value) == Status::ok); }
    explicit Fixture(Profile profile = Profile::cave_track, Damage damage = Damage::none,
                     unsigned edge = 0, u32 actual_slot = slot, u32 bad_char = sizeof(name)) {
        m.stack = {0x3000, 0x4000};
        CHECK(m.ram.map_page(site, 0x3000, Rights::read_write) == Status::ok);
        if (edge < edges.size()) {
            const auto& e = edges[edge];
            CHECK(m.policy.call(CallKind::direct, e.site, e.target, e.resume, actual_slot + 4).status == CallStatus::ok);
        }
        m.callers[0] = 0x4046d0;
        put(sp - 4, 0xccbbccbb);
        put(sp, key);
        put(slot, 0x404885);
        m.regs.gpr[0] = 0x55;
        for (unsigned i = 0; i < 4; ++i) m.regs.gpr[esp + i] = u8(sp >> (8 * i));
        std::array<u8, GuestMemory::page_size> data{};
        constexpr u32 start = key - 0x8a6000;
        for (u32 i = 0; i < sizeof(name); ++i) data[start + i] = u8(name[i]) ^ u8(i == bad_char);
        const u32 end = start + sizeof(name) - (damage == Damage::key_nul);
        CHECK(m.ram.map_page(site, 0x8a6000, Rights::read, data, start, end) == Status::ok);
        const auto bytes = profile == Profile::cave_track ? std::span<const u8>(cave) : std::span<const u8>(saharr);
        const u32 limit = damage == Damage::vector ? env + 3 - command_page : u32(bytes.size()) - (damage == Damage::prefix_end);
        CHECK(m.ram.map_page(site, command_page, Rights::read_write, bytes, 0, limit) == Status::ok);
        m.environment.command_line_address = command_guard::expected.command_line_address;
        m.environment.path_profile = profile;
        if (damage != Damage::unpublished) {
            CHECK(m.ram.map_page(site, 0xa6b000, Rights::read_write) == Status::ok);
            put(out_env, env);
        }
    }

    void invoke(Outcome expected = Outcome::blocked, u32 pc = site.va) {
        const auto budget = m.remaining, shadow = m.policy.remaining();
        const auto depth = m.policy.depth();
        auto regs = m.regs.gpr;
        const auto arg = get(sp), resume = get(slot), pending = get(sp - 4);
        try {
            local_call(m, pc, Service::resource_environment);
            CHECK(expected == Outcome::absent);
        } catch (const Blocked& b) {
            CHECK(expected == Outcome::blocked && b.site == pc);
        } catch (const Fault& f) {
            CHECK(f.pc == pc && f.reason == Stop::memory);
            CHECK((expected == Outcome::unmapped && f.memory == GuestMemory::unmapped) ||
                  (expected == Outcome::denied && f.memory == GuestMemory::denied));
        }
        const bool success = expected == Outcome::absent;
        if (success) {
            for (unsigned i = 0; i < 4; ++i) regs[i] = 0;
            CHECK(get(out_env) == env && get(env) == 0);
        }
        CHECK(m.regs.gpr == regs && m.remaining == budget - success); // cdecl: ESP unchanged
        CHECK(get(sp - 4) == (success ? pc + 6 : pending) && get(sp) == arg && get(slot) == resume);
        CHECK(m.policy.remaining() == shadow && m.policy.depth() == depth);
    }
};

void empty_and_corrupt() {
    for (auto profile : {Profile::cave_track, Profile::saharr_test_2}) {
        Fixture f(profile);
        const auto bytes = profile == Profile::cave_track ? std::span<const u8>(cave) : std::span<const u8>(saharr);
        for (u32 i = 0; i < bytes.size(); ++i) {
            f.byte(command_page + i, bytes[i] ^ 1);
            f.invoke();
            f.byte(command_page + i, bytes[i]);
        }
        f.m.environment.path_profile.reset(); f.invoke();
        f.m.environment.path_profile = static_cast<Profile>(42); f.invoke();
        f.m.environment.path_profile = profile;
        ++f.m.environment.command_line_address; f.invoke(); --f.m.environment.command_line_address;
        for (u32 at : {0u, env - 4, env + 4, sp, key, UINT32_MAX}) { f.put(out_env, at); f.invoke(); }
        f.put(out_env, env);
        f.put(env, key); f.invoke(); f.put(env, 0);
        f.invoke(Outcome::absent);
    }
    for (u32 i = 0; i < sizeof(name); ++i) Fixture(Profile::cave_track, Damage::none, 0, slot, i).invoke();
    for (auto damage : {Damage::key_nul, Damage::vector, Damage::prefix_end})
        Fixture(Profile::cave_track, damage).invoke(Outcome::denied);
    Fixture(Profile::cave_track, Damage::unpublished).invoke(Outcome::unmapped);
}

void caller_and_key() {
    Fixture f;
    for (u32 at : {0u, key - 1, key + 1, sp - 4, sp, slot, env, out_env, UINT32_MAX}) { f.put(sp, at); f.invoke(); }
    f.put(sp, key);
    for (u32 pc : {0x402796u, 0x404205u, 0x404827u, 0x6e7d86u, 0x6e9377u, 0x78ee47u, 0x7b37b4u})
        f.invoke(Outcome::blocked, pc);
    f.m.regs.gpr[20] = 1; f.invoke(); f.m.regs.gpr[20] = 0;
    f.put(slot, 0x404886); f.invoke(); f.put(slot, 0x404885);
    ++f.m.callers[0]; f.invoke(); --f.m.callers[0];
    for (auto bad : {Site{site.va, 5, Site::whole_instruction}, Site{site.va, 6, 0}}) {
        Frame frame(f.m, f.m.environment, bad);
        try { getenv_res_path(frame, f.m); CHECK(false); }
        catch (const Blocked& b) { CHECK(b.site == site.va && !frame.has_result()); }
    }
    Fixture other;
    Frame wrong_env(f.m, other.m.environment, site), wrong_ram(other.m, f.m.environment, site);
    for (auto* bad : {&wrong_env, &wrong_ram}) {
        try { getenv_res_path(*bad, f.m); CHECK(false); }
        catch (const Blocked& b) { CHECK(b.site == site.va && !bad->has_result()); }
    }
    // Guest return and caller bookkeeping are plausible even on the wrong
    // shadow edge, wrong slot or no frame at all. Do not accept any of them.
    for (unsigned i = 1; i <= edges.size(); ++i) Fixture(Profile::cave_track, Damage::none, i).invoke();
    for (auto actual : {slot - 4, slot + 4}) Fixture(Profile::cave_track, Damage::none, 0, actual).invoke();
    auto& policy = f.m.policy;
    auto hold = policy.hold_return();
    CHECK(policy.balanced_hold(hold));
    f.invoke();
    CHECK(policy.balanced_hold(hold));
    CHECK(policy.call(CallKind::direct, parent.site, parent.target, parent.resume, sp).status == CallStatus::ok);
    CHECK(policy.direct_frame(parent.site, parent.target, parent.resume, sp - 4));
    CHECK(!policy.direct_frame(parent.site, parent.target, parent.resume, slot));
    CHECK(policy.ret(parent.resume, sp - 4).status == CallStatus::ok);
    CHECK(policy.balanced_hold(hold));
    CHECK(policy.ret(parent.resume, slot, 0, 0, hold).status == CallStatus::ok);
    CHECK(!policy.direct_frame(parent.site, parent.target, parent.resume, slot));
}
} // namespace

int main() {
    empty_and_corrupt();
    caller_and_key();
}
