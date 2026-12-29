#pragma once

#include <chrono>
#include <cstdint>
#include <limits>
#include <ratio>

namespace whole::clock_units {

// FILETIME and the guest performance counter share one unit.
using hundred_ns = std::chrono::duration<std::int64_t, std::ratio<1, 10'000'000>>;

inline constexpr std::uint64_t counter_frequency = hundred_ns::period::den;

// The guest keeps only the low 32 bits of a counter delta and treats a negative
// one as zero (0x77fc12, 0x7807e7). The unit must leave room for ordinary gaps.
static_assert(counter_frequency * 60 <= std::uint64_t(std::numeric_limits<std::int32_t>::max()));

template<class Rep, class Period>
constexpr std::uint64_t counter(std::chrono::duration<Rep, Period> steady) {
    return static_cast<std::uint64_t>(std::chrono::duration_cast<hundred_ns>(steady).count());
}

template<class Rep, class Period>
constexpr std::uint64_t filetime(std::chrono::duration<Rep, Period> since_unix_epoch) {
    using namespace std::chrono;
    constexpr hundred_ns epoch = sys_days{year{1601}/January/1}.time_since_epoch();
    return static_cast<std::uint64_t>((duration_cast<hundred_ns>(since_unix_epoch) - epoch).count());
}

}  // namespace whole::clock_units
