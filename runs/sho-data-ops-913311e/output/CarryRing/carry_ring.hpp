#pragma once

#include "integer/machine.hpp"

namespace whole {
namespace rcr_detail {

// 'value' is the checked, zero-extended r/m operand. Only CF enters the ring.
// Rotate (CF:operand) right by its reduced distance; the masked instruction
// count, not the distance, determines whether OF is defined.
template<unsigned size>
[[nodiscard]] pcode::integer::Word apply(pcode::integer::Step& s, pcode::integer::Word value,
                                         pcode::integer::Word count) {
    using namespace pcode::integer;
    static_assert(size == 1 || size == 2 || size == 4);
    constexpr unsigned bits = size * 8, cf = 0x200, of = 0x20b;
    const unsigned masked = static_cast<unsigned>(count & 31u);
    if (!masked) return value; // both flag values and their validity survive

    const unsigned distance = masked % (bits + 1);
    if (!distance) {
        // Whole 9- or 17-bit turns: CF returns to itself, even when unknown.
        // The nonzero masked count is not a single-bit instruction.
        s.invalidate(of);
        return value;
    }

    const Word carry = s.flag(cf); // an unknown bit cannot become numeric destination data
    const Word ring = (carry << bits) | value;
    const Word result = trunc_word((ring >> distance) | (ring << (bits + 1 - distance)), bits);
    s.set_flag(cf, (value >> (distance - 1)) & 1u);
    if (masked == 1) s.set_flag(of, carry ^ (value >> (bits - 1)));
    else s.invalidate(of);
    return result;
}

} // namespace rcr_detail

// The matcher binds the destination and count before calling; the caller
// retires its own Step. Check the r/m operand even for an identity permutation.
template<unsigned size>
    requires(size == 1 || size == 2 || size == 4)
void rcr_reg(pcode::integer::Step& s, unsigned dst, pcode::integer::Word count) {
    const auto value = s.reg(dst, size);
    s.put(dst, size, rcr_detail::apply<size>(s, value, count));
}

template<unsigned size>
    requires(size == 1 || size == 2 || size == 4)
void rcr_mem(pcode::integer::Step& s, pcode::integer::Word ea, pcode::integer::Word count) {
    const auto value = s.load(ea, size);
    s.store(ea, size, rcr_detail::apply<size>(s, value, count));
}

} // namespace whole
