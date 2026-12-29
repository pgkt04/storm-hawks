#pragma once

#include <bit>
#include <cstdint>
#include <stdexcept>

namespace pcode::integer {

using Word = std::uint64_t;

constexpr Word mask(unsigned bits) {
    if (bits != 8 && bits != 16 && bits != 32 && bits != 64) {
        throw std::invalid_argument("unsupported p-code word width");
    }
    return ~Word{0} >> (64u - bits);
}

constexpr Word trunc_word(Word v, unsigned bits) {
    return v & mask(bits);
}

// Unsigned wrap followed by truncation preserves the low bits even when
// operands arrive with unrelated bits above the operation width.
constexpr Word add(Word a, Word b, unsigned bits) {
    return trunc_word(a + b, bits);
}

constexpr Word sub(Word a, Word b, unsigned bits) {
    return trunc_word(a - b, bits);
}

constexpr Word mul(Word a, Word b, unsigned bits) {
    return trunc_word(a * b, bits);
}

constexpr Word bit_and(Word a, Word b, unsigned bits) {
    return trunc_word(a & b, bits);
}

constexpr Word bit_or(Word a, Word b, unsigned bits) {
    return trunc_word(a | b, bits);
}

constexpr Word bit_xor(Word a, Word b, unsigned bits) {
    return trunc_word(a ^ b, bits);
}

constexpr Word negate(Word v, unsigned bits) {  // INT_2COMP
    return trunc_word(Word{0} - v, bits);
}

constexpr Word invert(Word v, unsigned bits) {  // INT_NEGATE
    return trunc_word(~v, bits);
}

constexpr Word sext(Word v, unsigned src_bits, unsigned dst_bits) {
    const Word low = trunc_word(v, src_bits);
    const Word sign = Word{1} << (src_bits - 1u);
    // Bias by the sign bit, then unbias in unsigned modular arithmetic.
    return trunc_word((low ^ sign) - sign, dst_bits);
}

constexpr Word zext(Word v, unsigned src_bits, unsigned dst_bits) {
    return trunc_word(trunc_word(v, src_bits), dst_bits);
}

constexpr Word subpiece(Word v, unsigned byte_offset, unsigned dst_bits) {
    // Discard bytes from the least significant end, not host memory order.
    const Word shifted = byte_offset >= 8u ? Word{0} : v >> (8u * byte_offset);
    return trunc_word(shifted, dst_bits);
}

constexpr Word popcount(Word v, unsigned bits) {
    return static_cast<Word>(std::popcount(trunc_word(v, bits)));
}

}  // namespace pcode::integer
