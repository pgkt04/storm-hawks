#pragma once

#include <cstdint>

namespace pcode::integer {
using Word = std::uint64_t;

namespace shift_detail {
// The caller supplies one of 8, 16, 32, or 64 bits.
constexpr Word low_mask(unsigned bits) noexcept {
    return ~Word{0} >> (64u - bits);
}
} // namespace shift_detail

// P-code consumes the entire unsigned count; any ISA-specific masking is
// represented by separate operations in the IR.
constexpr Word shl(Word a, Word amount, unsigned bits) noexcept {
    return amount >= bits ? 0 : (a << amount) & shift_detail::low_mask(bits);
}

constexpr Word shr(Word a, Word amount, unsigned bits) noexcept {
    return amount >= bits ? 0 : (a & shift_detail::low_mask(bits)) >> amount;
}

constexpr Word sar(Word a, Word amount, unsigned bits) noexcept {
    const Word mask = shift_detail::low_mask(bits);
    const Word sign = Word{1} << (bits - 1u);
    const Word fill = (a & sign) ? mask : 0;
    if (amount >= bits) return fill;
    // For a negative value, shift the complemented field and complement back:
    // the incoming zero bits become ones without shifting a signed value.
    return (((a & mask) ^ fill) >> amount) ^ fill;
}
} // namespace pcode::integer
