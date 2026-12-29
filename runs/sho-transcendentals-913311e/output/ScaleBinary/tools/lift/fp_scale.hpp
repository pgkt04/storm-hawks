#pragma once

#include "fp_arith.hpp"

namespace pcode {

// Exact binary80 scaling by 2^trunc(power). Only canonical finite normals
// and signed zeros are supported; refusal never delivers a rounded result.
[[nodiscard]] inline Status fp_scale(const F80& x, const F80& power, F80& out) noexcept {
    using namespace fp_arith_detail;
    Value v = unpack(x);
    const Value p = unpack(power);
    if (!v.accepted() || !p.accepted()) return unsupported;

    const int e = p.exp - bias;
    if (v.sig == 0 || e < 0) {  // Includes power = +/-0 and both signs of |power| < 1.
        out = x;
        return Status::ok;
    }
    // The maximum distance between two normal biased exponents is 32765.
    // When |power| >= 2^15, no nonzero input can remain normal.
    if (e >= 15) return p.negative ? tiny : overflow;
    const int magnitude = static_cast<int>(p.sig >> (63 - e));
    v.exp += p.negative ? -magnitude : magnitude;
    if (v.exp <= 0) return tiny;
    if (v.exp >= special) return overflow;
    pack(v, out);  // Unchanged significand, so no precision-control rounding.
    return Status::ok;
}

}  // namespace pcode
