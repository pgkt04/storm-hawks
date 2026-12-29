#pragma once

#include "service.hpp"

#include <bit>
#include <cstdint>

namespace whole {

// MSVCR80 x86 ldiv(long, long). The guest long is a signed dword even on
// LP64 hosts. The two-word ldiv_t is returned in registers, not through RAM.
inline void long_divide(Frame& frame) {
    if (frame.site.length != 6) frame.reject("ldiv requires a direct import call");
    const auto numerator = std::bit_cast<std::int32_t>(frame.arg(0));
    const auto denominator = std::bit_cast<std::int32_t>(frame.arg(1));
    if (denominator == 0) frame.reject("ldiv by zero");
    if (numerator == INT32_MIN && denominator == -1) frame.reject("ldiv quotient overflow");

    // Both signed operations are defined only after the two checks above.
    // C++ truncates toward zero; a nonzero remainder has the dividend's sign.
    frame.set_result_pair(static_cast<u32>(numerator / denominator),
                          static_cast<u32>(numerator % denominator));
}

}  // namespace whole
