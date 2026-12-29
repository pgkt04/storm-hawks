#pragma once

#include "period_services.hpp"
#include "tick_source.hpp"

namespace whole::tick_source {

// Call before obtaining any scalar input. The common service preflight has
// already checked the zero-argument pending return slot; no argument is read.
// require_config also authenticates the live parent and the previous Begin's
// guest return word, neither of which by itself proves that Begin retired.
inline void require_call(Client& m, const Frame& f) {
    if (f.site.va != 0x42b3cb || !m.period.active() ||
        !m.period.follows_config_begin(m.remaining, f.stack_pointer()))
        f.reject("timeGetTime requires the immediately retired config timeBeginPeriod");
    period_services::require_config(m, f);
    if (!period_model::valid_sample(f.environment.input))
        f.reject("timeGetTime preceding period request has no committed scalar sample");
}

} // namespace whole::tick_source
