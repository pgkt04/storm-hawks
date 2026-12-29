#pragma once

#include <cstdint>

namespace whole::tick_source {

// Per Client, never process-global. Zero is the bottom of both unsigned
// monotonic domains, not a magic missing-input marker.
struct History {
    std::uint64_t anchor_ms{}, anchor_counter{};
    std::uint64_t observed_ms{}, observed_counter{}, published_ms{};
};

} // namespace whole::tick_source
