#pragma once

#include "fp_arith.hpp"
#include "fp_status.hpp"
#include <concepts>

namespace pcode {
namespace fp_arith_detail {

// w.hi = floor(|x|), w.lo = fractional half-bit and sticky tail.
// C1 reports an increment of the magnitude, not the signed ordering.
[[nodiscard]] constexpr Status integer_round_up(Wide w, bool negative, FpStatus::Rounding rc,
                                               bool& up) noexcept {
    switch (rc) {
    case FpStatus::Rounding::nearest_even: up = w.lo > unit || (w.lo == unit && (w.hi & 1u)); break;
    case FpStatus::Rounding::down:        up = w.lo && negative; break;
    case FpStatus::Rounding::up:          up = w.lo && !negative; break;
    case FpStatus::Rounding::toward_zero: up = false; break;
    default: return unsupported;
    }
    return Status::ok;
}

}  // namespace fp_arith_detail

// FISTP rounds the full extended value directly to an integer, independent
// of PC. The sign is applied only after testing the rounded magnitude. An
// overflow return means out of signed range, not an x87 #O response.
template<class UInt>
    requires (std::same_as<UInt, u32> || std::same_as<UInt, std::uint64_t>)
[[nodiscard]] inline Status fp_integer_store(const F80& source, FpStatus::Rounding rc,
                                            UInt& bits, bool& inexact, bool& incremented) noexcept {
    using namespace fp_arith_detail;
    const Value x = unpack(source);
    if (!x.accepted()) return unsupported;
    if (x.exp > bias + 63) return overflow;

    // hi = floor(|x|); lo carries the fractional half-bit and a sticky
    // tail, even for tiny normals. align_right requires a nonzero input.
    const Wide w = x.sig ? align_right(x.sig, bias + 63 - x.exp) : Wide{};
    bool up;
    if (auto s = integer_round_up(w, x.negative, rc, up); s != Status::ok) return s;
    // Only gap zero can set bit 63 of hi; in that case lo is zero.
    const Word magnitude = w.hi + up;
    constexpr Word sign = Word{1} << (8 * sizeof(UInt) - 1);
    if (magnitude > sign - !x.negative) return overflow;
    bits = static_cast<UInt>(x.negative ? Word{0} - magnitude : magnitude);
    inexact = w.lo != 0;
    incremented = up;  // C1 tracks increased magnitude, including for negatives.
    return Status::ok;
}

}  // namespace pcode
