#pragma once

#include "fp_integer_store.hpp"

namespace pcode {

// FRNDINT rounds at unit spacing, not at the control word's arithmetic PC.
// Admit canonical normals, signed zeros, and the specified unchanged infinity.
// No denormal exception, NaN propagation/quieting, or pseudo-format response.
[[nodiscard]] inline Status fp_round_integral(const F80& source, FpStatus::Rounding rc,
                                             F80& out, bool& inexact, bool& incremented) noexcept {
    using namespace fp_arith_detail;
    const Value x = unpack(source);
    if (!x.accepted() && !(x.exp == special && x.sig == unit)) return unsupported;

    // At exponent >= 63, even the last significand bit denotes an integer.
    // Such values need no integer conversion (and need not fit any host word).
    const Wide w = x.sig && x.exp < bias + 63 ? align_right(x.sig, bias + 63 - x.exp) : Wide{};
    bool up;
    if (auto s = integer_round_up(w, x.negative, rc, up); s != Status::ok) return s;
    if (!w.lo) {
        out = source;
    } else {
        // Here |x| < 2^63, so floor(|x|)+1 fits, including the carry to 2^63.
        const Word magnitude = w.hi + up;
        if (magnitude) {
            const int shift = std::countl_zero(magnitude);
            pack({magnitude << shift, bias + 63 - shift, x.negative}, out);
        } else {
            pack({0, 0, x.negative}, out);
        }
    }
    inexact = w.lo != 0;
    incremented = up;
    return Status::ok;
}

}  // namespace pcode
