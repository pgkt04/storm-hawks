// Synthetic scalar readings only. Link whole/service.cpp and whole/program.cpp,
// NOT local_input.cpp, a generated program, or any host sampler.
#include "period_fixture.hpp"
#include "tick_service.hpp"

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
using Count = std::uint64_t;
constexpr Site site{0x1234, 6, Site::whole_instruction};
constexpr Count per_ms = 10'000; // independent check of the frozen 100-ns counter unit
static_assert(clock_units::counter_frequency == 10'000'000);
#define TICK_CHECK(x) do { if (!(x)) { std::fprintf(stderr, "TickSource:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

LocalInput sample(Count ticks, Count count, Count wall = 1) {
    LocalInput in{};
    in.ticks_ms = ticks;
    in.counter = count;
    in.frequency = clock_units::counter_frequency;
    in.filetime = wall;
    return in;
}

struct Clock {
    Machine machine{{}, 0x1000, 0x2000, 0x3000, 0x4000, 1};
    Environment env{};
    period_model::State period{};
    tick_source::History history{};

    Clock() {
        // No guest RAM is mapped: a zero-argument clock body must not read an
        // argument or write through a guest pointer. ESP itself must be known.
        constexpr u32 pointer = 0x3f00;
        for (unsigned i = 0; i < 4; ++i) machine.regs.gpr[esp + i] = u8(pointer >> (8 * i));
        machine.regs.gpr_known |= u32{15} << esp;
    }

    bool begin(const LocalInput& in) {
        if (!period.begin(1, in)) return false;
        env.input = in;
        return true;
    }
    u32 read(const LocalInput& in, bool commit = true) {
        Frame f(machine, env, site);
        const auto next = tick_source::prepare(f, period, history, in);
        TICK_CHECK(f.has_result() && !f.has_high_result());
        if (commit) {
            history = next;
            env.input = in;
        }
        return f.result();
    }
    void reject(const LocalInput& in) {
        Frame f(machine, env, site);
        try { (void)tick_source::prepare(f, period, history, in); std::abort(); }
        catch (const Blocked& why) { TICK_CHECK(why.site == site.va && !f.has_result() && !f.has_high_result()); }
    }
};

void epoch_and_precision() {
    // Unrelated origins; counter beyond exact double precision. Joining absolute
    // timestamps, or rounding each polling interval separately, is observable.
    constexpr Count q = (Count{1} << 54) + 19;
    Clock w;
    w.reject(sample(37, q));
    TICK_CHECK(w.begin(sample(37, q)));
    TICK_CHECK(w.read(sample(37, q + 3'001, 900)) == 37);
    TICK_CHECK(w.begin(sample(37, q + 6'001)));
    w.reject(sample(37, q + 5'999)); // after outer anchor, before nested Begin sample
    TICK_CHECK(w.read(sample(37, q + 9'999, 700)) == 37);
    TICK_CHECK(w.read(sample(37, q + 10'000, 600)) == 38);
    TICK_CHECK(w.period.end(1)); // the outer request and its original anchor survive
    for (unsigned i = 0; i < 5; ++i) TICK_CHECK(w.read(sample(37, q + 19'999, 500-i)) == 38);
    TICK_CHECK(w.read(sample(37, q + 20'000)) == 39);
    TICK_CHECK(w.read(sample(44, q + 21'000)) == 44); // real coarse progress is not thrown away
    TICK_CHECK(w.read(sample(44, q + 22'000)) == 44);
    TICK_CHECK(w.read(sample(44, q + 80'000)) == 45);
    TICK_CHECK(w.period.end(1));
    w.reject(sample(44, q + 80'000)); // no invented default timer resolution or result
}

void wrap_and_zero() {
    Clock w;
    constexpr Count near = 0x1'ffff'fffeULL, base = INT64_MAX - 2 * per_ms;
    TICK_CHECK(w.begin(sample(near, base)));
    const u32 a = w.read(sample(near, base + per_ms));
    const u32 b = w.read(sample(near, base + 2 * per_ms));
    TICK_CHECK(a == UINT32_MAX && b == 0 && b - a == 1);
    // Same low dword as the last raw ticks is not evidence that high words agree.
    w.reject(sample(near - (Count{1} << 32), base + 2 * per_ms));

    Clock boot;
    TICK_CHECK(boot.begin(sample(0, 0)));
    TICK_CHECK(boot.read(sample(0, 0)) == 0);
    boot.reject(sample(0, 0, 0)); // preserve the frozen GetTickCount missing-sample boundary
    TICK_CHECK(boot.read(sample(0, per_ms)) == 1);
}

void restart_and_refusal() {
    Clock w;
    TICK_CHECK(w.begin(sample(100, 0)));
    TICK_CHECK(w.read(sample(100, 8 * per_ms)) == 108);
    TICK_CHECK(w.period.end(1));
    TICK_CHECK(w.begin(sample(101, 8 * per_ms)));
    TICK_CHECK(w.read(sample(101, 8 * per_ms)) == 108); // not a backwards DWORD jump
    TICK_CHECK(w.read(sample(101, 14 * per_ms)) == 108);
    TICK_CHECK(w.read(sample(101, 16 * per_ms)) == 109);
    // Isolate rollback checks: both bad readings still follow this period's anchor.
    TICK_CHECK(w.read(sample(105, 17 * per_ms)) == 110);
    w.reject(sample(104, 18 * per_ms));
    w.reject(sample(106, 16 * per_ms));
    auto wrong = sample(105, 17 * per_ms);
    ++wrong.frequency;
    w.reject(wrong);
    wrong.frequency = 0;
    w.reject(wrong);
    w.reject(sample(105, Count{INT64_MAX} + 1));
    TICK_CHECK(w.read(sample(105, 17 * per_ms)) == 110);

    Clock fresh;
    TICK_CHECK(fresh.begin(sample(500, 12 * per_ms)));
    fresh.reject(sample(499, 13 * per_ms));
    fresh.reject(sample(500, 12 * per_ms - 1));
    TICK_CHECK(fresh.read(sample(500, 13 * per_ms)) == 501);
    // A real later Begin cannot carry a replacement anchor older than the last
    // accepted observation, even when its next sample looks nondecreasing.
    TICK_CHECK(fresh.period.end(1));
    TICK_CHECK(fresh.begin(sample(500, 11 * per_ms)));
    fresh.reject(sample(500, 13 * per_ms));
}

void staging_and_limits() {
    Clock w;
    TICK_CHECK(w.begin(sample(UINT64_MAX-1, 0)));
    TICK_CHECK(w.read(sample(UINT64_MAX-1, 0)) == UINT32_MAX-1);
    w.reject(sample(UINT64_MAX-1, 2 * per_ms)); // anchor+elapsed, not DWORD narrowing, overflowed
    TICK_CHECK(w.read(sample(UINT64_MAX, per_ms)) == UINT32_MAX);

    Clock other;
    TICK_CHECK(other.begin(sample(10, 700)));
    TICK_CHECK(other.read(sample(9000, 1700), false) == 9000); // prepared but not retired
    TICK_CHECK(other.read(sample(10, 700)) == 10); // pending result didn't move either high-water mark
}

void admission() {
    period_fixture::Fixture m;
    m.enter_outer();
    (void)m.begin(sample(500, 1'000));
    m.enter_config();
    const auto nested = sample(504, 41'000);
    (void)m.begin(nested);
    constexpr Site at = period_fixture::tick_site;
    constexpr u32 sp = period_fixture::tick_sp;
    const auto denied = [&](u32 pc, unsigned should_sample) {
        const auto budget = m.remaining;
        const auto saved = m.word(sp - 4);
        const auto regs = m.regs.gpr;
        const auto known = m.regs.gpr_known;
        const auto before = samples;
        const auto old = m.environment.input;
        try { local_call(m, pc, Service::time_get); std::abort(); }
        catch (const Blocked& why) { TICK_CHECK(why.site == pc); }
        TICK_CHECK(samples - before == should_sample && m.remaining == budget && m.word(sp - 4) == saved);
        TICK_CHECK(m.regs.gpr == regs && m.regs.gpr_known == known && m.environment.input.counter == old.counter &&
              m.environment.input.ticks_ms == old.ticks_ms);
    };
    denied(0x420518, 0);
    denied(0x42f327, 0);
    const auto before = samples;
    next_sample = sample(504, 40'999); // after outer Begin, before the nested Begin
    denied(at.va, 1);
    next_sample = sample(504, 51'000);
    const auto budget = m.remaining;
    local_call(m, at.va, Service::time_get);
    const Step observe(m, at.va, at.length);
    TICK_CHECK(samples == before + 2 && m.remaining == budget - 1 && m.word(sp - 4) == at.va + at.length);
    TICK_CHECK(observe.reg(0, 4) == 505 && observe.reg(esp, 4) == sp && (m.regs.gpr_known & 0xfff) == 0xf);
    TICK_CHECK(m.environment.input.counter == 51'000 && m.tick.published_ms == 505);
    // Same active period, actual shadow and numeric Begin return; but the
    // successful tick consumed that adjacent retirement. Don't resample.
    denied(at.va, 0);
}
} // namespace

int main() {
    epoch_and_precision();
    wrap_and_zero();
    restart_and_refusal();
    staging_and_limits();
    admission();
}
