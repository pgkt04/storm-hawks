#pragma once

#include "integer/machine.hpp"

namespace whole {

// Unprefixed ADC and SBB on 8, 16 and 32 bit operands. The caller owns the Step, its
// decoded length and its retirement; until that succeeds nothing here is visible.
//
// The incoming CF must be known, even for SBB r,r. All six status flags are defined on
// success. Operands are read before the destination or any flag is written, so the source
// and an address register may overlap the destination.

enum class Carry { add, subtract };

struct CarryResult {
    pcode::integer::Word value;
    bool cf, pf, af, zf, sf, of;
};

// Bits of a and b above the operand width are ignored.
template<Carry op, unsigned size>
    requires(size == 1 || size == 2 || size == 4)
[[nodiscard]] constexpr CarryResult carry_result(pcode::integer::Word a, pcode::integer::Word b, bool carry_in) {
    using namespace pcode::integer;
    constexpr unsigned bits = 8 * size;
    a = trunc_word(a, bits);
    b = trunc_word(b, bits);
    const Word in = carry_in ? 1 : 0;
    // One exact sum: the bit above the operand is the carry or the borrow, and the sign
    // rule covers all three terms. Neither needs the two-step overflow of the p-code.
    const Word wide = op == Carry::add ? a + b + in : a - b - in;
    const Word value = trunc_word(wide, bits);
    const Word overflow = op == Carry::add ? (a ^ value) & (b ^ value) : (a ^ b) & (a ^ value);
    return {value,
            ((wide >> bits) & 1) != 0,
            (popcount(value, 8) & 1) == 0,
            (((a ^ b ^ value) >> 4) & 1) != 0,
            value == 0,
            (value >> (bits - 1)) != 0,
            ((overflow >> (bits - 1)) & 1) != 0};
}

// Consumes CF, publishes the six flags to the Step and returns the truncated result.
template<Carry op, unsigned size>
[[nodiscard]] pcode::integer::Word with_carry(pcode::integer::Step& s, pcode::integer::Word a, pcode::integer::Word b) {
    constexpr unsigned cf = 0x200, pf = 0x202, af = 0x204, zf = 0x206, sf = 0x207, of = 0x20b;
    const auto result = carry_result<op, size>(a, b, s.flag(cf) != 0);
    s.set_flag(cf, result.cf);
    s.set_flag(pf, result.pf);
    s.set_flag(af, result.af);
    s.set_flag(zf, result.zf);
    s.set_flag(sf, result.sf);
    s.set_flag(of, result.of);
    return result.value;
}

// Register destination. dst is a byte offset in the register file (AH is 1). src is the
// value of the register, s.load(ea, size), or the immediate extended to the operand width.
template<Carry op, unsigned size>
void carry_reg(pcode::integer::Step& s, unsigned dst, pcode::integer::Word src) {
    s.put(dst, size, with_carry<op, size>(s, s.reg(dst, size), src));
}

// Memory destination: one load, and one store at retirement. ea is already wrapped to 32 bits.
template<Carry op, unsigned size>
void carry_mem(pcode::integer::Step& s, pcode::integer::Word ea, pcode::integer::Word src) {
    s.store(ea, size, with_carry<op, size>(s, s.load(ea, size), src));
}

}  // namespace whole
