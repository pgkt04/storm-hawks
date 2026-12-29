#pragma once

#include "integer/machine.hpp"

namespace whole {

enum class Wide { mul, div, idiv };

// One-operand F7 /4, /6 and /7, r/m32 only. The caller captures the source
// with Step::reg/load before either destination changes and owns retirement.
template<Wide op>
    requires(op == Wide::mul || op == Wide::div || op == Wide::idiv)
void wide_integer(pcode::integer::Step& s, pcode::integer::Word src, pcode::u32 pc) {
    using namespace pcode::integer;
    constexpr unsigned eax = 0, edx = 8;
    constexpr unsigned cf = 0x200, pf = 0x202, af = 0x204, zf = 0x206, sf = 0x207, of = 0x20b;
    const Word low = s.reg(eax, 4), rhs = trunc_word(src, 32);
    if constexpr (op == Wide::mul) {
        // EDX is output-only unless the source itself used EDX.
        const Word product = low * rhs;
        const Word high = product >> 32;
        s.put(eax, 4, product);
        s.put(edx, 4, high);
        s.set_flag(cf, high != 0);
        s.set_flag(of, high != 0);
    } else {
        const Word dividend = (s.reg(edx, 4) << 32) | low;
        // #DE delivery isn't modeled. Refuse both causes before staging a write.
        if (!rhs) throw Fault{Stop::unsupported, pc};

        // Unsigned magnitudes represent even |INT64_MIN| and |INT32_MIN|.
        // INT64_MIN / -1 therefore fails the ordinary quotient bound without
        // ever performing an overflowing signed operation on the host.
        const bool neg_n = op == Wide::idiv && (dividend >> 63) != 0;
        const bool neg_d = op == Wide::idiv && (rhs >> 31) != 0;
        const bool neg_q = neg_n != neg_d;
        const Word n = neg_n ? Word{0} - dividend : dividend;
        const Word d = neg_d ? negate(rhs, 32) : rhs;
        const Word q = n / d;
        const Word limit = op == Wide::div ? UINT32_MAX : (neg_q ? 0x80000000u : 0x7fffffffu);
        if (q > limit) throw Fault{Stop::unsupported, pc};
        const Word r = n % d;
        s.put(eax, 4, neg_q ? negate(q, 32) : q);
        s.put(edx, 4, neg_n ? negate(r, 32) : r);
        s.invalidate(cf);
        s.invalidate(of);
    }
    s.invalidate(pf);
    s.invalidate(af);
    s.invalidate(zf);
    s.invalidate(sf);
}

}  // namespace whole
