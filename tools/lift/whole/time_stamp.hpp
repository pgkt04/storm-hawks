#pragma once

#include "clock_boundary.hpp"
#include "clock_units.hpp"
#include "cpu_view.hpp"

namespace whole {

// A single guest counter domain, in 100 ns units. Its high-water mark is
// committed only after the observing instruction or local service retires.
// Zero and repeated readings are genuine samples; never advance a stalled clock.
static_assert(clock_units::counter_frequency == 10'000'000);
[[nodiscard]] inline bool valid_counter(const Client& m, const LocalInput& sample) noexcept {
    return sample.frequency == clock_units::counter_frequency && sample.counter <= clock_boundary::signed_limit &&
           sample.counter >= m.counter_high_water;
}

// The generated Step has already checked the budget. No EFLAGS or GPR is
// an input. This is not a host cycle count or a claim about processor speed.
inline void guest_rdtsc(Client& m, Step& s, u32 pc) {
    if (!cpu_view::timestamp_feature(m.flag_profile, pc)) throw Fault{Stop::unsupported, pc};
    const auto sample = sample_input();
    if (!valid_counter(m, sample)) throw Fault{Stop::unsupported, pc};
    s.put(8, 4, sample.counter >> 32);
    s.put(0, 4, u32(sample.counter));
    s.retire();
    m.counter_high_water = sample.counter;
}

} // namespace whole
