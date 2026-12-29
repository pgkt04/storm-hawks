#pragma once

#include "integer/machine.hpp"

#include <bit>
#include <type_traits>

namespace whole {

enum class Rotate { left, right };

namespace rotate_detail {

// No incoming flag participates in ROL/ROR. The destination passed here is
// already checked; operand size controls the bit permutation, not the count mask.
template<Rotate dir, unsigned size>
[[nodiscard]] pcode::integer::Word apply(pcode::integer::Step& s, pcode::integer::Word value,
                                         pcode::integer::Word count) {
    using namespace pcode;
    static_assert(dir == Rotate::left || dir == Rotate::right);
    static_assert(size == 1 || size == 2 || size == 4);
    using T = std::conditional_t<size == 1, u8, std::conditional_t<size == 2, u16, u32>>;
    constexpr unsigned bits = 8 * size, cf = 0x200, of = 0x20b;
    const int masked = static_cast<int>(count & 31u);
    if (!masked) return static_cast<T>(value);  // flags and their availability both survive

    const integer::Word result = dir == Rotate::left ? std::rotl(static_cast<T>(value), masked)
                                                     : std::rotr(static_cast<T>(value), masked);
    const auto msb = result >> (bits - 1);
    // A nonzero count can make a full turn in a byte or word. Even then,
    // the last bit to cross the boundary is the new low (ROL) or high (ROR) bit.
    const auto carry = dir == Rotate::left ? result & 1u : msb;
    s.set_flag(cf, carry);
    if (masked == 1) {
        const auto other = dir == Rotate::left ? carry : ((result >> (bits - 2)) & 1u);
        s.set_flag(of, msb ^ other);
    } else {
        s.invalidate(of);
    }
    return result;
}

}  // namespace rotate_detail

// Only the witnessed r32,imm8 / r32,1 shapes have a leaf. There is no memory
// or LOCK entry point. Even a masked-zero count must not bypass a sealed
// register read. The caller owns the Step and its retirement.
template<Rotate dir, unsigned size>
    requires(size == 4)
void rotate_reg(pcode::integer::Step& s, unsigned dst, pcode::integer::Word count) {
    s.put(dst, size, rotate_detail::apply<dir, size>(s, s.reg(dst, size), count));
}

}  // namespace whole
