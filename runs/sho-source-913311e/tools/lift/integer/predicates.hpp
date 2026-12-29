#pragma once

#include <cstdint>
#include <stdexcept>

// P-code integer comparison, carry/overflow and boolean operations.
//
// Operands are the low `bits` bits of each Word; higher bits are ignored.
// `bits` must be 8, 16, 32 or 64: anything else throws std::invalid_argument,
// which is a compile error in a constant expression.
// Boolean operands are true when any bit is set, so results are always 0 or 1.

namespace pcode::integer {

using Word = std::uint64_t;

namespace predicate_detail {

// Shift that moves an operand's sign bit to bit 63. Left-aligned operands keep
// their equality, order, carry-out and signed overflow at full Word width.
constexpr unsigned align_shift(unsigned bits) {
    if (bits != 8 && bits != 16 && bits != 32 && bits != 64) {
        throw std::invalid_argument("p-code predicate width must be 8, 16, 32 or 64 bits");
    }
    return 64U - bits;
}

constexpr std::int64_t as_signed(Word aligned) {
    return static_cast<std::int64_t>(aligned);
}

}  // namespace predicate_detail

// INT_EQUAL
constexpr bool equal(Word a, Word b, unsigned bits) {
    return ((a ^ b) << predicate_detail::align_shift(bits)) == 0;
}

// INT_NOTEQUAL
constexpr bool not_equal(Word a, Word b, unsigned bits) {
    return !equal(a, b, bits);
}

// INT_LESS
constexpr bool less(Word a, Word b, unsigned bits) {
    const unsigned shift = predicate_detail::align_shift(bits);
    return (a << shift) < (b << shift);
}

// INT_SLESS
constexpr bool sless(Word a, Word b, unsigned bits) {
    const unsigned shift = predicate_detail::align_shift(bits);
    return predicate_detail::as_signed(a << shift) < predicate_detail::as_signed(b << shift);
}

// INT_LESSEQUAL
constexpr bool less_equal(Word a, Word b, unsigned bits) {
    return !less(b, a, bits);
}

// INT_SLESSEQUAL
constexpr bool sless_equal(Word a, Word b, unsigned bits) {
    return !sless(b, a, bits);
}

// INT_CARRY: unsigned a + b does not fit in `bits`.
constexpr bool carry(Word a, Word b, unsigned bits) {
    const unsigned shift = predicate_detail::align_shift(bits);
    const Word x = a << shift;
    return x + (b << shift) < x;
}

// INT_SCARRY: signed a + b does not fit in `bits`.
constexpr bool scarry(Word a, Word b, unsigned bits) {
    const unsigned shift = predicate_detail::align_shift(bits);
    const Word x = a << shift;
    const Word y = b << shift;
    const Word sum = x + y;
    return (((x ^ sum) & (y ^ sum)) >> 63U) != 0;
}

// INT_SBORROW: signed a - b does not fit in `bits`.
constexpr bool sborrow(Word a, Word b, unsigned bits) {
    const unsigned shift = predicate_detail::align_shift(bits);
    const Word x = a << shift;
    const Word y = b << shift;
    const Word difference = x - y;
    return (((x ^ y) & (x ^ difference)) >> 63U) != 0;
}

// BOOL_AND
constexpr bool bool_and(Word a, Word b) {
    return a != 0 && b != 0;
}

// BOOL_OR
constexpr bool bool_or(Word a, Word b) {
    return (a | b) != 0;
}

// BOOL_XOR
constexpr bool bool_xor(Word a, Word b) {
    return (a != 0) != (b != 0);
}

// BOOL_NEGATE
constexpr bool bool_negate(Word v) {
    return v == 0;
}

}  // namespace pcode::integer
