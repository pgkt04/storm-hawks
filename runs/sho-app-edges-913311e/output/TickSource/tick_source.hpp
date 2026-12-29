#pragma once

#include "period_model.hpp"
#include "service.hpp"
#include "tick_history.hpp"

#include <algorithm>
#include <cstdint>

namespace whole::tick_source {

// Pending result only. The checked config gate must precede this calculation;
// publish the returned history only after the fused call successfully retires.
[[nodiscard]] inline History prepare(Frame& f, const period_model::State& period, const History& last,
                                     const LocalInput& sample) {
    if (!period.active()) f.reject("timeGetTime requires an active one-millisecond request");
    if (!period_model::valid_sample(sample)) f.reject("timeGetTime needs a paired uptime/counter sample");

    // require_call validated the committed snapshot from the immediately
    // preceding Begin. For a nested request it may be later than the anchor.
    const auto& previous = f.environment.input;
    if (sample.ticks_ms < previous.ticks_ms || sample.counter < previous.counter)
        f.reject("timeGetTime sample precedes the preceding period request");
    const auto base_ms = period.anchor_ticks_ms();
    const auto base_count = period.anchor_counter();
    if (sample.ticks_ms < base_ms || sample.counter < base_count ||
        sample.ticks_ms < last.observed_ms || sample.counter < last.observed_counter)
        f.reject("timeGetTime sample precedes its anchor or previous sample");
    // An anchor can change only on a later first Begin, never on a nested
    // request. A stale new anchor must not manufacture time at a frozen sample.
    if ((base_ms != last.anchor_ms || base_count != last.anchor_counter) &&
        (base_ms < last.observed_ms || base_count < last.observed_counter))
        f.reject("timeGetTime replacement anchor precedes the last observation");

    // Uptime and QPC are NOT assumed to share an origin. Take only elapsed
    // whole milliseconds from the fixed counter; preserve the fractional part
    // across reads by always subtracting the original active-period anchor.
    const auto elapsed_ms = (sample.counter - base_count) / period_model::counts_per_ms;
    if (elapsed_ms > UINT64_MAX - base_ms) f.reject("timeGetTime uptime is not representable");
    // The absolute uptime sample may have advanced a coarse tick first. Do
    // not lose that observation, or roll time back after a period restart.
    const auto candidate = std::max(sample.ticks_ms, base_ms + elapsed_ms);
    const auto published = std::max(last.published_ms, candidate);
    f.set_result(static_cast<u32>(published)); // DWORD modulo 2^32, only here.
    return {base_ms, base_count, sample.ticks_ms, sample.counter, published};
}

} // namespace whole::tick_source
