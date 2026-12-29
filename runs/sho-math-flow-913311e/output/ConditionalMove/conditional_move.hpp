#pragma once

#include "integer/machine.hpp"

namespace whole {

enum class Cmov { a, c, g, ge, l, le, nz, z };

namespace cmov_detail {

// Read every flag in the predicate, even when a single bit would decide it.
template<Cmov op>
[[nodiscard]] bool taken(const pcode::integer::Step& s) {
    constexpr unsigned cf = 0x200, zf = 0x206, sf = 0x207, of = 0x20b;
    if constexpr (op == Cmov::c) {
        return s.flag(cf) != 0;
    } else if constexpr (op == Cmov::a) {
        return (s.flag(cf) | s.flag(zf)) == 0;
    } else if constexpr (op == Cmov::z || op == Cmov::nz) {
        return (s.flag(zf) != 0) == (op == Cmov::z);
    } else {
        const bool less = s.flag(sf) != s.flag(of);
        if constexpr (op == Cmov::l || op == Cmov::ge) {
            return op == Cmov::l ? less : !less;
        } else {
            static_assert(op == Cmov::le || op == Cmov::g);
            const bool zero = s.flag(zf) != 0;
            return op == Cmov::le ? zero || less : !zero && !less;
        }
    }
}

} // namespace cmov_detail

// The witnessed register forms snapshot a distinct source before the skip.
// Reject aliases at the boundary: never read the old destination. Only a
// checked, independent dword definition can displace an opaque tag.
template<Cmov op, unsigned dst, unsigned src>
    requires(dst < 32 && dst % 4 == 0 && src < 32 && src % 4 == 0 && dst != src)
void cmov_reg(pcode::integer::Step& s) {
    const auto value = s.reg(src, 4);
    if (cmov_detail::taken<op>(s)) s.put(dst, 4, value);
}

// Only CMOVZ has witnessed memory forms. The address is already wrapped;
// the read can fault even on the not-taken path. The caller retires the Step.
template<unsigned dst>
    requires(dst < 32 && dst % 4 == 0)
void cmov_mem_z(pcode::integer::Step& s, pcode::integer::Word ea) {
    const auto value = s.load(ea, 4);
    if (cmov_detail::taken<Cmov::z>(s)) s.put(dst, 4, value);
}

} // namespace whole
