#pragma once

#include "integer/machine.hpp"

namespace whole {

// REPE CMPSB (f3 a6), flat 32-bit segments. One call is one comparison and costs one
// budget unit; true means the instruction repeats at the same pc.
//
// A refusal leaves that iteration uncommitted: ECX, ESI and EDI describe the last
// completed comparison. Flags are published only by the final one, so a refused or
// unfinished instruction still has its original flags and can be re-entered at pc.
inline bool compare_string_byte(pcode::integer::Machine& m, pcode::u32 pc) {
    using namespace pcode::integer;
    constexpr unsigned ecx = 4, esi = 24, edi = 28;
    constexpr unsigned cf = 0x200, pf = 0x202, af = 0x204, zf = 0x206, sf = 0x207, df = 0x20a, of = 0x20b;

    Step s(m, pc, 2);
    const Word count = s.reg(ecx, 4);
    if (count == 0) {
        // No memory, DF or flag access.
        s.retire();
        return false;
    }
    const Word advance = s.flag(df) != 0 ? UINT32_MAX : 1u;
    const Word right_at = s.reg(edi, 4), left_at = s.reg(esi, 4);
    const Word right = s.load(right_at, 1);
    const Word left = s.load(left_at, 1);
    s.put(ecx, 4, count - 1);
    s.put(edi, 4, right_at + advance);
    s.put(esi, 4, left_at + advance);

    const bool repeat = left == right && count != 1;
    if (!repeat) {
        const Word difference = sub(left, right, 8);
        s.set_flag(cf, less(left, right, 8));
        s.set_flag(pf, (popcount(difference, 8) & 1) == 0);
        s.set_flag(af, ((left ^ right ^ difference) >> 4) & 1);
        s.set_flag(zf, difference == 0);
        s.set_flag(sf, difference >> 7);
        s.set_flag(of, sborrow(left, right, 8));
    }
    s.retire();
    return repeat;
}

}  // namespace whole
