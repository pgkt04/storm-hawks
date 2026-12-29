// Synthetic scalar and shadow records only. Link whole/service.cpp and
// whole/program.cpp, never local_input.cpp or a generated client.
#include "period_fixture.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
whole::LocalInput supplied{};
unsigned samples{};
}

namespace whole {
LocalInput sample_input() {
    ++samples;
    return supplied;
}
}

namespace {
using namespace period_fixture;
constexpr LocalInput first{.filetime = 1, .ticks_ms = 0x1'0000'0004ULL,
                           .counter = 17, .frequency = 10'000'000};
constexpr LocalInput later{.filetime = 2, .ticks_ms = 0x1'0000'0005ULL,
                           .counter = 15'017, .frequency = 10'000'000};
#define CHECK(e) do { if (!(e)) { std::fprintf(stderr, "PeriodModel:%d: %s\n", __LINE__, #e); std::abort(); } } while (false)

void domain() {
    // Exhaust the same ledger algorithm with a small representation bound.
    period_model::detail::Ledger<2> state;
    CHECK(!state.end(1) && !state.begin(1, LocalInput{}));
    for (auto ms : {0u, 2u, 0x10001u, UINT32_MAX}) CHECK(!state.begin(ms, first));
    auto invalid = first;
    ++invalid.frequency;
    CHECK(!state.begin(1, invalid));
    invalid = first;
    invalid.counter = std::uint64_t{INT64_MAX} + 1;
    CHECK(!state.begin(1, invalid));
    invalid = first;
    invalid.filetime = invalid.ticks_ms = 0;
    CHECK(!state.begin(1, invalid));
    CHECK(state.begin(1, first));
    invalid = later;
    invalid.counter = first.counter - 1;
    CHECK(!state.begin(1, invalid));
    invalid = later;
    invalid.ticks_ms = first.ticks_ms - 1;
    CHECK(!state.begin(1, invalid));
    CHECK(state.begin(1, later));
    CHECK(!state.begin(1, later) && !state.end(2));
    CHECK(state.count() == 2 && state.anchor_ticks_ms() == first.ticks_ms && state.anchor_counter() == 17);
    CHECK(state.end(1) && state.active() && state.anchor_counter() == 17);
    CHECK(state.end(1) && !state.active() && !state.end(1));
    CHECK(state.begin(1, later) && state.anchor_ticks_ms() == later.ticks_ms && state.anchor_counter() == later.counter);
    CHECK(!state.follows_config_begin(0, tick_sp));
    period_model::State independent;
    CHECK(!independent.active() && !independent.end(1));
    CHECK(independent.begin(1, LocalInput{.filetime = 1, .frequency = 10'000'000}));
    CHECK(independent.anchor_ticks_ms() == 0 && independent.anchor_counter() == 0);
}

void refuse(Fixture& m, Site site, Service service, unsigned reads = 0) {
    const auto before = samples;
    const auto regs = m.regs.gpr;
    const auto known = m.regs.gpr_known;
    const auto budget = m.remaining;
    const auto count = m.period.count();
    const auto input = m.environment.input;
    const auto p = u32(Step(m, site.va, 6).reg(esp, 4));
    const auto slot = m.word(p - 4);
    try { local_call(m, site.va, service); std::abort(); }
    catch (const Blocked& why) { CHECK(why.site == site.va); }
    CHECK(samples == before + reads && m.remaining == budget && m.period.count() == count);
    CHECK(m.regs.gpr == regs && m.regs.gpr_known == known && m.word(p - 4) == slot);
    CHECK(m.environment.input.counter == input.counter && m.environment.input.ticks_ms == input.ticks_ms);
}

void denied() {
    supplied = first;
    { Fixture m; m.enter_outer(true); refuse(m, outer_site, Service::period_begin); }
    { Fixture m; m.enter_outer(false, false); refuse(m, outer_site, Service::period_begin); }
    { Fixture m; m.enter_outer(); refuse(m, end_site, Service::period_end); }
    { Fixture m; m.enter_outer(); refuse(m, end_site, Service::period_begin); }
    { Fixture m; m.enter_outer(); m.word(outer_sp, 0x10001); refuse(m, outer_site, Service::period_begin); }
    { Fixture m; m.enter_outer(); m.enter_config(); refuse(m, config_site, Service::period_begin); }
    { Fixture m; m.enter_outer(); CHECK(m.period.begin(1, first)); m.enter_config();
      refuse(m, config_site, Service::period_begin); } // numeric model state is not an outer receipt
    { Fixture m; m.enter_outer(); m.begin(first); m.enter_config(false); refuse(m, config_site, Service::period_begin); }
    { Fixture m; m.enter_outer(); m.begin(first); m.enter_config(); m.word(config_slot, 0x401606);
      refuse(m, config_site, Service::period_begin); }
    { Fixture m; m.enter_outer(); m.begin(first); m.enter_config(); m.reg(24, base - 0x5a4);
      refuse(m, config_site, Service::period_begin); }
}

void fused() {
    Fixture m;
    m.enter_outer();
    supplied = {};
    refuse(m, outer_site, Service::period_begin, 1);
    const auto issue = [&](Site at, Service service, u32 p) {
        const auto budget = m.remaining;
        const auto before = samples;
        local_call(m, at.va, service);
        const Step after(m, at.va, at.length);
        CHECK(samples - before == (service == Service::period_begin ? 1u : 0u));
        CHECK(m.remaining == budget - 1 && m.word(p - 4) == at.va + at.length);
        CHECK(after.reg(esp, 4) == p + 4 && after.reg(0, 4) == 0 && (m.regs.gpr_known & 0xfff) == 0xf);
    };
    supplied = first;
    issue(outer_site, Service::period_begin, outer_sp);
    CHECK(m.period.count() == 1 && m.environment.input.counter == first.counter);
    m.enter_config();
    supplied = later;
    --supplied.frequency;
    refuse(m, config_site, Service::period_begin, 1);
    supplied = later;
    issue(config_site, Service::period_begin, config_sp);
    CHECK(m.period.count() == 2 && m.period.anchor_counter() == first.counter);
    CHECK(m.period.anchor_ticks_ms() == first.ticks_ms && m.environment.input.counter == later.counter);
    CHECK(m.period.follows_config_begin(m.remaining, tick_sp));
    CHECK(!m.period.follows_config_begin(m.remaining - 1, tick_sp));
    CHECK(!m.period.follows_config_begin(m.remaining, tick_sp + 4));
    m.leave_config();
    m.word(outer_sp, 2);
    refuse(m, end_site, Service::period_end);
    m.word(outer_sp, 1);
    issue(end_site, Service::period_end, outer_sp);
    CHECK(m.period.active() && m.period.count() == 1 && m.period.anchor_counter() == first.counter);
    CHECK(m.environment.input.counter == later.counter);
    m.reg(esp, outer_sp);
    refuse(m, end_site, Service::period_end); // no second End at this site
}
} // namespace

int main() {
    domain();
    denied();
    fused();
}
