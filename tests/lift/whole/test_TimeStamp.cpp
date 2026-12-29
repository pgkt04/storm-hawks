// Synthetic states and scalar observations only. Link service.cpp and program.cpp,
// never local_input.cpp or a generated client.
#include "period_fixture.hpp"
#include "time_stamp.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
whole::LocalInput next_sample{};
unsigned samples{};
}

namespace whole {
LocalInput sample_input() {
    ++samples;
    return next_sample;
}
}

namespace {
using namespace whole;
constexpr u32 pc = 0x1770, stack_lo = 0x3000, sp = stack_lo + 0x800, output = stack_lo + 0x100;
constexpr unsigned id = 0x214;
constexpr FlagProfile enabled{true, 0, CounterProfile::virtual_10mhz};
constexpr Site setup{pc, 1, Site::whole_instruction};
constexpr Word rate = 10'000'000;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "TimeStamp:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

struct Fixture : Client {
    explicit Fixture(std::optional<FlagProfile> profile = enabled)
        : Client({}, 0x1000, 0x2000, stack_lo, stack_lo + 0x1000, 100) {
        flag_profile = profile; // trusted setup only, before any observation
    }
};

LocalInput reading(Word count, Word frequency = rate) {
    return {1, 100, count, frequency, 11, 22};
}

void stamp(Client& m) {
    Step s(m, pc, 2);
    guest_rdtsc(m, s, pc);
}

void same_flags(const Registers& before, const Registers& after) {
    CHECK(before.flags == after.flags);
    for (unsigned off = flags_base; off < flags_end; ++off)
        CHECK(before.known.defined(off) == after.known.defined(off));
}

void same_input(const LocalInput& a, const LocalInput& b) {
    CHECK(a.counter == b.counter && a.frequency == b.frequency && a.ticks_ms == b.ticks_ms &&
          a.filetime == b.filetime && a.thread_id == b.thread_id && a.process_id == b.process_id);
}

template<class Action>
void refused(Client& m, unsigned reads, Action attempt, Stop reason = Stop::unsupported) {
    const auto before = m.regs;
    const auto old = m.environment.input;
    const auto budget = m.remaining, floor = m.counter_high_water, policy = m.policy.remaining();
    const auto depth = m.policy.depth();
    const auto owner = m.opaque_owner();
    const auto n = samples;
    try { attempt(); CHECK(false); }
    catch (const Fault& f) { CHECK(f.pc == pc && f.reason == reason); }
    CHECK(samples == n + reads && m.remaining == budget && m.counter_high_water == floor);
    CHECK(m.opaque_owner() == owner && m.policy.depth() == depth && m.policy.remaining() == policy);
    CHECK(before.gpr == m.regs.gpr && before.gpr_known == m.regs.gpr_known);
    same_flags(before, m.regs);
    same_input(old, m.environment.input);
}

void profile_and_leaf() {
    for (const auto profile : {FlagProfile{true, 0}, FlagProfile{true, 1}, FlagProfile{true, 2},
                               FlagProfile{true, 3}, enabled}) {
        const bool available = profile.counter == CounterProfile::virtual_10mhz;
        for (u32 bit : {0u, 1u}) {
            Fixture m(profile);
            Step seed(m, pc, 1);
            seed.put(0, 4, 1);
            seed.set_flag(id, bit);
            seed.retire();
            const auto n = samples;
            guest_cpuid(m, pc, m.flag_profile);
            CHECK(samples == n && Step(m, pc, 2).reg(8, 4) == (available ? 0x06000011u : 0x06000001u));
            if (!available) {
                refused(m, 0, [&] { stamp(m); });
            } else {
                next_sample = reading(31);
                stamp(m);
                CHECK(samples == n + 1 && Step(m, pc, 2).flag(id) == bit);
            }
        }
    }
    constexpr std::array<std::optional<FlagProfile>, 5> bad{
        std::nullopt, FlagProfile{false, 0, enabled.counter}, FlagProfile{true, 1, enabled.counter},
        FlagProfile{true, 4, enabled.counter}, FlagProfile{true, 0, static_cast<CounterProfile>(7)}};
    for (const auto& profile : bad) {
        Fixture m(profile);
        Step seed(m, pc, 1);
        seed.put(0, 4, 1);
        seed.set_flag(id, 1);
        seed.retire();
        refused(m, 0, [&] { guest_cpuid(m, pc, m.flag_profile); });
        refused(m, 0, [&] { stamp(m); });
    }
}

void exact_results() {
    Fixture m;
    Step seed(m, pc, 1);
    seed.put(0, 4, 0xdeadbeef);
    seed.put(8, 4, 0xcafebabe);
    seed.invalidate_volatile();
    seed.put(5, 1, 0x73); // only one byte of ECX is known
    seed.set_flag(0x200, 1);
    seed.set_flag(0x206, 0);
    seed.set_flag(0x20a, 1);
    seed.retire(); // ID and all other flags remain unknown
    constexpr ImportDefinition tag{0x1100, 0x1180, 0x4200, 12};
    Step(m, tag.load_pc, 6).retire_import(tag);
    m.xmm[1] = {{13, 14, 15, 16}, 5};
    m.mxcsr = 0x1f81;
    m.environment.input = reading(0);
    const auto old = m.environment.input;
    const auto before = m.regs;
    struct Expected { Word count; u32 low, high; };
    constexpr Expected cases[] = {
        {0, 0, 0}, {0, 0, 0}, {0xffffffff, 0xffffffff, 0}, {0x100000000, 0, 1},
        {0x123456789abcdef1, 0x9abcdef1, 0x12345678}, {0x123456789abcdef1, 0x9abcdef1, 0x12345678},
        {INT64_MAX, 0xffffffff, 0x7fffffff}};
    for (const auto& value : cases) {
        next_sample = {0, 0, value.count, rate, 0, 0}; // no uptime, wall clock or IDs needed
        const auto n = samples;
        const auto left = m.remaining;
        stamp(m);
        const Step view(m, pc, 2);
        CHECK(samples == n + 1 && m.remaining == left - 1 && m.counter_high_water == value.count);
        CHECK(view.reg(0, 4) == value.low && view.reg(8, 4) == value.high && view.holds_import(tag));
        CHECK(m.regs.gpr_known == (before.gpr_known | 0x0f0fu));
        for (unsigned i = 0; i < before.gpr.size(); ++i)
            if ((i >= 4 && i < 8) || i >= 12) CHECK(m.regs.gpr[i] == before.gpr[i]);
        same_flags(before, m.regs);
        same_input(old, m.environment.input);
        CHECK(!m.ram.last_fault() && m.policy.depth() == 0 && m.xmm[1].known == 5 &&
              m.xmm[1].lanes[2] == 15 && m.mxcsr == 0x1f81u);
    }
    next_sample = reading(INT64_MAX - 1);
    refused(m, 1, [&] { stamp(m); });
    CHECK(Step(m, pc, 2).holds_import(tag));
}

void invalid_and_exhausted() {
    Fixture m; // independent of every other Client's high-water mark
    next_sample = reading(0x100000001);
    stamp(m);
    for (const auto& invalid : {reading(0x100000002, 0), reading(0x100000002, rate + 1),
                               reading(0x100000002, rate + (Word{1} << 32)), reading(Word{1} << 63),
                               reading(UINT64_MAX), reading(1), reading(0xffffffff)}) {
        next_sample = invalid;
        refused(m, 1, [&] { stamp(m); });
    }
    next_sample = reading(0x100000002);
    // Inject a late retirement failure into an isolated Step, not a generated operation.
    refused(m, 1, [&] {
        Step s(m, pc, 2);
        s.store(stack_lo, 4, 0); // unmapped
        guest_rdtsc(m, s, pc);
    }, Stop::memory);
    m.remaining = 1;
    stamp(m);
    CHECK(m.remaining == 0 && m.counter_high_water == 0x100000002);
    refused(m, 0, [&] { stamp(m); }, Stop::exhausted);
}

template<class T>
T load(Client& m, u32 where) {
    T value{};
    CHECK(m.ram.load(setup, where, value) == Status::ok);
    return value;
}

void rejected_service(Client& m, u32 site, Service service) {
    const auto n = samples;
    const auto old = m.environment.input;
    const auto floor = m.counter_high_water, budget = m.remaining;
    const auto before = m.regs;
    const auto slot = u32(Step(m, site, 6).reg(esp, 4)) - 4;
    const auto saved = load<u32>(m, slot);
    try { local_call(m, site, service); CHECK(false); }
    catch (const Blocked& b) { CHECK(b.site == site); }
    CHECK(samples == n + 1 && m.counter_high_water == floor && m.remaining == budget);
    CHECK(load<u32>(m, slot) == saved && before.gpr == m.regs.gpr && before.gpr_known == m.regs.gpr_known);
    same_flags(before, m.regs);
    same_input(old, m.environment.input);
}

void position(Client& m, u32 target) {
    Step s(m, pc, 1);
    s.put(esp, 4, sp);
    s.store(sp, 4, target);
    s.retire();
}

void performance_domain() {
    constexpr Service qpc = Service::performance_counter, qpf = Service::performance_frequency;
    Fixture m;
    CHECK(m.ram.map_page(setup, stack_lo, GuestMemory::Rights::read_write) == Status::ok);
    position(m, output);
    next_sample = reading(80);
    local_call(m, pc, qpc);
    CHECK(m.counter_high_water == 80 && load<Word>(m, output) == 80);
    next_sample = reading(79);
    refused(m, 1, [&] { stamp(m); });
    next_sample = reading(100);
    stamp(m);
    position(m, output);
    next_sample = reading(99);
    rejected_service(m, pc, qpc);
    next_sample = reading(101, rate + (Word{1} << 32));
    rejected_service(m, pc, qpc);
    rejected_service(m, pc, qpf);
    CHECK(load<Word>(m, output) == 80);
    next_sample = reading(111);
    position(m, sp - 4); // valid sample, forbidden destination aliases pending return slot
    rejected_service(m, pc, qpc);
    position(m, output);
    local_call(m, pc, qpf);
    CHECK(load<Word>(m, output) == rate && m.counter_high_water == 100); // frequency is not a count
    next_sample = reading(100);
    position(m, output);
    local_call(m, pc, qpc);
    CHECK(load<Word>(m, output) == 100 && m.environment.input.counter == 100);

    Fixture malformed(FlagProfile{false, 0, enabled.counter});
    CHECK(malformed.ram.map_page(setup, stack_lo, GuestMemory::Rights::read_write) == Status::ok);
    position(malformed, output);
    refused(malformed, 0, [&] { local_call(malformed, pc, qpc); });
    Fixture old(FlagProfile{true, 0});
    CHECK(old.ram.map_page(setup, stack_lo, GuestMemory::Rights::read_write) == Status::ok);
    position(old, output);
    next_sample = reading(4, rate + (Word{1} << 32));
    local_call(old, pc, qpf);
    CHECK(load<Word>(old, output) == next_sample.frequency && old.counter_high_water == 0);
}

void period_domain() {
    using namespace period_fixture;
    period_fixture::Fixture m;
    m.flag_profile = enabled;
    next_sample = reading(100);
    stamp(m);
    m.enter_outer();
    next_sample = reading(99);
    rejected_service(m, outer_site.va, Service::period_begin);
    CHECK(!m.period.active());
    next_sample = reading(110);
    local_call(m, outer_site.va, Service::period_begin);
    CHECK(m.period.count() == 1 && m.counter_high_water == 110);
    next_sample = reading(109);
    refused(m, 1, [&] { stamp(m); });
    m.enter_config();
    next_sample = reading(120);
    local_call(m, config_site.va, Service::period_begin);
    CHECK(m.counter_high_water == 120 && m.period.count() == 2);
    next_sample = reading(119);
    rejected_service(m, tick_site.va, Service::time_get);
    CHECK(m.tick.observed_counter == 0);
    next_sample = reading(140);
    local_call(m, tick_site.va, Service::time_get);
    CHECK(m.counter_high_water == 140 && m.tick.observed_counter == 140);
    next_sample = reading(139);
    refused(m, 1, [&] { stamp(m); });
    next_sample = reading(140);
    stamp(m);
    CHECK(m.counter_high_water == 140 && m.policy.depth() == 2);
}
} // namespace

int main() {
    profile_and_leaf();
    exact_results();
    invalid_and_exhausted();
    performance_domain();
    period_domain();
}
