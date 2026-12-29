#pragma once

#include "integer/machine.hpp"

namespace whole {

// SHLD and SHRD on 32 bit registers. The caller owns the Step, its decoded length and
// its retirement; until that succeeds nothing here is visible. There is deliberately no
// 16 bit form (its result is undefined for counts above 16) and no memory destination.

enum class DoubleShift { left, right };

struct DoubleShiftResult {
    pcode::integer::Word value;
    bool cf, pf, zf, sf;
    bool of;  // sign change; architecturally defined only for a count of one
};

// 1 <= count <= 31. Bits of dst and src above the operand width are ignored.
template<DoubleShift op>
[[nodiscard]] constexpr DoubleShiftResult double_shift_result(pcode::integer::Word dst, pcode::integer::Word src,
                                                              unsigned count) {
    using namespace pcode::integer;
    dst = trunc_word(dst, 32);
    src = trunc_word(src, 32);
    // The bits that enter the destination sit next to it in one 64 bit word.
    const Word value = op == DoubleShift::left ? trunc_word(((dst << 32) | src) >> (32 - count), 32)
                                               : trunc_word(((src << 32) | dst) >> count, 32);
    const Word last_out = dst >> (op == DoubleShift::left ? 32 - count : count - 1);
    return {value,
            (last_out & 1) != 0,
            (popcount(value, 8) & 1) == 0,
            value == 0,
            (value >> 31) != 0,
            ((dst ^ value) >> 31) != 0};
}

// dst and src are byte offsets in the register file and may be equal. count is the
// unmasked count byte. A masked count of zero changes no register and no flag, and an
// unknown flag stays unknown. Otherwise CF, PF, ZF and SF are defined, AF is undefined,
// and OF is defined only for a masked count of one.
template<DoubleShift op>
void double_shift_reg(pcode::integer::Step& s, unsigned dst, unsigned src, pcode::integer::Word count) {
    constexpr unsigned cf = 0x200, pf = 0x202, af = 0x204, zf = 0x206, sf = 0x207, of = 0x20b;
    const auto a = s.reg(dst, 4), b = s.reg(src, 4);
    const unsigned n = unsigned(count & 31);
    if (!n) return;
    const auto result = double_shift_result<op>(a, b, n);
    s.put(dst, 4, result.value);
    s.set_flag(cf, result.cf);
    s.set_flag(pf, result.pf);
    s.set_flag(zf, result.zf);
    s.set_flag(sf, result.sf);
    s.invalidate(af);
    if (n == 1) s.set_flag(of, result.of);
    else s.invalidate(of);
}

}  // namespace whole
