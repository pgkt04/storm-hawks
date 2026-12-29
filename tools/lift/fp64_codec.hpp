#pragma once

#include "fp_codec.hpp"

namespace pcode {

// Raw binary64 encoding. No host floating-point type is ever used.
struct F64 { std::uint64_t bits; };
static_assert(sizeof(F64) == 8);

namespace fp64_codec_detail {

inline constexpr std::uint64_t min_normal = std::uint64_t{1} << 52;
inline constexpr std::uint64_t infinity = std::uint64_t{0x7ff} << 52;
inline constexpr std::uint64_t sign_bit = std::uint64_t{1} << 63;

[[nodiscard]] constexpr Status widen(F64 src, F80& dst, FpCodecFacts* facts) noexcept {
    const u32 exp = static_cast<u32>(src.bits >> 52) & 0x7ffu;
    const std::uint64_t fraction = src.bits & (min_normal - 1);
    if (exp == 0x7ffu) return fp_codec_detail::nonfinite;

    const bool subnormal = exp == 0 && fraction != 0;
    u32 exp80 = 0;
    std::uint64_t sig = 0;
    if (exp != 0) {
        exp80 = exp + (16383 - 1023);
        sig = (min_normal | fraction) << 11;
    } else if (subnormal) {
        // fraction * 2^-1074, with its most significant 1 at bit top.
        const int top = 63 - std::countl_zero(fraction);
        exp80 = static_cast<u32>(16383 - 1074 + top);
        sig = fraction << (63 - top);
    }
    for (unsigned i = 0; i < 8; ++i) dst.bytes[i] = static_cast<u8>(sig >> (8 * i));
    dst.bytes[8] = static_cast<u8>(exp80);
    dst.bytes[9] = static_cast<u8>((exp80 >> 8) | (static_cast<u32>(src.bits >> 56) & 0x80u));
    if (facts) *facts = {subnormal, false, false, false, false, false};
    return Status::ok;
}

[[nodiscard]] constexpr Status narrow(F80 src, F64& dst, FpCodecFacts* facts) noexcept {
    const u32 exp = static_cast<u32>(src.bytes[8]) | ((src.bytes[9] & 0x7fu) << 8);
    const bool int_bit = (src.bytes[7] & 0x80u) != 0;
    if (int_bit != (exp != 0)) return fp_codec_detail::noncanonical;
    if (exp == 0x7fffu) return fp_codec_detail::nonfinite;

    std::uint64_t sig = 0;
    for (unsigned i = 0; i < 8; ++i) sig |= static_cast<std::uint64_t>(src.bytes[i]) << (8 * i);
    const int e = exp == 0 ? -16382 : static_cast<int>(exp) - 16383;
    std::uint64_t mag = 0;
    bool inexact = false;
    bool increment = false;
    if (e < -1075) {
        // Even the largest magnitude here is below half a binary64 ulp at zero.
        inexact = sig != 0;
    } else if (e > 1023) {
        mag = infinity;
        inexact = increment = true;
    } else {
        // Normal binary64: discard 11 of 64 significand bits. Subnormal
        // units are 2^-1074, so sig * 2^(e-63) uses shift = -e-1011.
        const unsigned shift = e >= -1022 ? 11u : static_cast<unsigned>(-e - 1011);
        const auto half = std::uint64_t{1} << (shift - 1);
        // At e = -1075, shift == 64: all bits are discarded. Never shift by 64.
        const std::uint64_t floor = shift == 64 ? 0u : sig >> shift;
        const auto tail = shift == 64 ? sig : sig & ((std::uint64_t{1} << shift) - 1);
        inexact = tail != 0;
        increment = tail > half || (tail == half && (floor & 1u) != 0);
        const std::uint64_t rounded = floor + static_cast<std::uint64_t>(increment);
        // For normals, floor already contains the hidden bit: add (Ebiased-1)
        // rather than Ebiased. Carries naturally reach min-normal or infinity.
        mag = e >= -1022 ? (static_cast<std::uint64_t>(e + 1022) << 52) + rounded : rounded;
    }
    dst.bits = ((src.bytes[9] & 0x80u) != 0 ? sign_bit : 0u) | mag;
    if (facts) *facts = {exp == 0 && sig != 0, inexact, increment,
                         sig != 0 && e < -1022, sig != 0 && mag < min_normal,
                         mag == infinity};
    return Status::ok;
}

}  // namespace fp64_codec_detail

// Same contract as the F32 overloads in fp_codec.hpp: canonical finite inputs
// only, nearest-even, refusal leaves dst and any facts unchanged. The caller
// must qualify its control/status policy. As there, tiny_after describes the
// delivered encoding; it is not the x87 (unbounded exponent) underflow test.
[[nodiscard]] constexpr Status fp_widen(F64 src, F80& dst) noexcept {
    return fp64_codec_detail::widen(src, dst, nullptr);
}
[[nodiscard]] constexpr Status fp_narrow(F80 src, F64& dst) noexcept {
    return fp64_codec_detail::narrow(src, dst, nullptr);
}
[[nodiscard]] constexpr Status fp_widen_observed(F64 src, F80& dst, FpCodecFacts& facts) noexcept {
    return fp64_codec_detail::widen(src, dst, &facts);
}
[[nodiscard]] constexpr Status fp_narrow_observed(F80 src, F64& dst, FpCodecFacts& facts) noexcept {
    return fp64_codec_detail::narrow(src, dst, &facts);
}

}  // namespace pcode
