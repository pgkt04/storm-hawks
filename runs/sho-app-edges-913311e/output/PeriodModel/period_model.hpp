#pragma once

#include "clock_units.hpp"

#include <cstdint>
#include <limits>

namespace whole::period_services { struct Boundary; }

namespace whole::period_model {

// LocalInput is declared after this header in program.hpp. The original
// uptime sample supplies the epoch; the steady counter only measures elapsed
// intervals. A zero uptime is legitimate in a sampled record, not a default.
inline constexpr std::uint64_t counts_per_ms = clock_units::counter_frequency / 1000;
static_assert(counts_per_ms && counts_per_ms * 1000 == clock_units::counter_frequency);

template<class Input>
[[nodiscard]] constexpr bool valid_sample(const Input& in) noexcept {
    constexpr auto limit = std::uint64_t{std::numeric_limits<std::int64_t>::max()};
    return in.frequency == clock_units::counter_frequency && in.counter <= limit &&
           (in.ticks_ms || (in.filetime && in.filetime <= limit));
}

namespace detail {
// One private guest domain. No platform-wide setting or guessed device caps.
// Limit is a representation bound, parameterized to exercise exhaustion.
template<std::uint32_t Limit>
class Ledger {
    static_assert(Limit != 0);
    friend struct whole::period_services::Boundary;
    std::uint64_t ticks_{}, counter_{};
    std::uint32_t count_{};

    // Only Boundary can add a receipt. The first begin records the call-policy
    // budget; the nested begin replaces it with the immediately following
    // instruction budget and stack pointer. Raw model requests mint neither.
    struct Receipt { std::uint64_t budget; std::uint32_t tick_sp; } receipt_{};

public:
    [[nodiscard]] constexpr bool active() const noexcept { return count_ != 0; }
    [[nodiscard]] constexpr std::uint32_t count() const noexcept { return count_; }
    [[nodiscard]] constexpr std::uint64_t anchor_ticks_ms() const noexcept { return ticks_; }
    [[nodiscard]] constexpr std::uint64_t anchor_counter() const noexcept { return counter_; }

    [[nodiscard]] constexpr bool follows_config_begin(std::uint64_t budget, std::uint32_t sp) const noexcept {
        return sp && receipt_.tick_sp == sp && receipt_.budget == budget;
    }

    // Only the observed one-millisecond request is modelled. Repeated begins
    // must not restart the elapsed interval or discard fractional progress.
    template<class Input>
    [[nodiscard]] constexpr bool begin(std::uint32_t ms, const Input& in) noexcept {
        if (ms != 1 || count_ == Limit || !valid_sample(in)) return false;
        if (!active()) {
            ticks_ = in.ticks_ms;
            counter_ = in.counter;
        } else if (in.ticks_ms < ticks_ || in.counter < counter_) {
            return false;
        }
        ++count_;
        receipt_ = {};
        return true;
    }

    [[nodiscard]] constexpr bool end(std::uint32_t ms) noexcept {
        if (ms != 1 || !active()) return false;
        if (--count_ == 0) ticks_ = counter_ = 0;
        receipt_ = {};
        return true;
    }
};
} // namespace detail

using State = detail::Ledger<std::numeric_limits<std::uint32_t>::max()>;

} // namespace whole::period_model
