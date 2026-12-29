#pragma once

#include "pcode_runtime.hpp"

namespace pcode {

// Numerical facts, not x87 status bits. Tiny predicates apply to a nonzero
// exact input relative to the *destination* format. A rounded zero can be
// tiny_after. magnitude_up means |result| > |input| (including infinity).
struct FpCodecFacts {
    bool input_subnormal;
    bool inexact;
    bool magnitude_up;
    bool tiny_before;
    bool tiny_after;
    bool overflow;
};

namespace fp_codec_detail {

inline constexpr Status nonfinite = static_cast<Status>(0x201);
inline constexpr Status noncanonical = static_cast<Status>(0x202);

[[nodiscard]] constexpr Status widen(F32 src, F80& dst, FpCodecFacts* facts) noexcept {
    const u32 exp = (src.bits >> 23) & 0xffu;
    const u32 fraction = src.bits & 0x7fffffu;
    if (exp == 0xffu) return nonfinite;

    const bool subnormal = exp == 0 && fraction != 0;
    u32 exp80 = 0;
    std::uint64_t sig = 0;
    if (exp != 0) {
        exp80 = exp + (16383 - 127);
        sig = static_cast<std::uint64_t>(0x800000u | fraction) << 40;
    } else if (subnormal) {
        // fraction * 2^-149, with its most significant 1 at bit top.
        const int top = 31 - std::countl_zero(fraction);
        exp80 = static_cast<u32>(16383 - 149 + top);
        sig = static_cast<std::uint64_t>(fraction) << (63 - top);
    }
    for (unsigned i = 0; i < 8; ++i) dst.bytes[i] = static_cast<u8>(sig >> (8 * i));
    dst.bytes[8] = static_cast<u8>(exp80);
    dst.bytes[9] = static_cast<u8>((exp80 >> 8) | ((src.bits >> 24) & 0x80u));
    if (facts) *facts = {subnormal, false, false, false, false, false};
    return Status::ok;
}

[[nodiscard]] constexpr Status narrow(F80 src, F32& dst, FpCodecFacts* facts) noexcept {
    const u32 exp = static_cast<u32>(src.bytes[8]) | ((src.bytes[9] & 0x7fu) << 8);
    const bool int_bit = (src.bytes[7] & 0x80u) != 0;
    if (int_bit != (exp != 0)) return noncanonical;
    if (exp == 0x7fffu) return nonfinite;

    std::uint64_t sig = 0;
    for (unsigned i = 0; i < 8; ++i) sig |= static_cast<std::uint64_t>(src.bytes[i]) << (8 * i);
    const int e = exp == 0 ? -16382 : static_cast<int>(exp) - 16383;
    constexpr u32 infinity = 0x7f800000u;
    u32 mag = 0;
    bool inexact = false;
    bool increment = false;
    if (e < -150) {
        // Even the largest magnitude here is below half a binary32 ulp at zero.
        inexact = sig != 0;
    } else if (e > 127) {
        mag = infinity;
        inexact = increment = true;
    } else {
        // Normal binary32: discard 40 of 64 significand bits. Subnormal
        // units are 2^-149, so sig * 2^(e-63) uses shift = -e-86.
        const unsigned shift = e >= -126 ? 40u : static_cast<unsigned>(-e - 86);
        const auto half = std::uint64_t{1} << (shift - 1);
        // At e = -150, shift == 64: all bits are discarded. Never shift by 64.
        const u32 floor = shift == 64 ? 0u : static_cast<u32>(sig >> shift);
        const auto tail = shift == 64 ? sig : sig & ((std::uint64_t{1} << shift) - 1);
        inexact = tail != 0;
        increment = tail > half || (tail == half && (floor & 1u) != 0);
        const u32 rounded = floor + static_cast<u32>(increment);
        // For normals, floor already contains the hidden bit: add (Ebiased-1)
        // rather than Ebiased. Carries naturally reach min-normal or infinity.
        mag = e >= -126 ? (static_cast<u32>(e + 126) << 23) + rounded : rounded;
    }
    dst.bits = ((static_cast<u32>(src.bytes[9]) & 0x80u) << 24) | mag;
    if (facts) *facts = {exp == 0 && sig != 0, inexact, increment,
                         sig != 0 && e < -126, sig != 0 && mag < 0x00800000u,
                         mag == infinity};
    return Status::ok;
}

}  // namespace fp_codec_detail

// Value operations only: the caller must qualify its control/status policy.
// Only canonical finite inputs. Refusal leaves dst and any facts unchanged.
[[nodiscard]] constexpr Status fp_widen(F32 src, F80& dst) noexcept {
    return fp_codec_detail::widen(src, dst, nullptr);
}
[[nodiscard]] constexpr Status fp_narrow(F80 src, F32& dst) noexcept {
    return fp_codec_detail::narrow(src, dst, nullptr);
}
[[nodiscard]] constexpr Status fp_widen_observed(F32 src, F80& dst, FpCodecFacts& facts) noexcept {
    return fp_codec_detail::widen(src, dst, &facts);
}
[[nodiscard]] constexpr Status fp_narrow_observed(F80 src, F32& dst, FpCodecFacts& facts) noexcept {
    return fp_codec_detail::narrow(src, dst, &facts);
}

}  // namespace pcode
