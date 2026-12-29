#pragma once

#include "integer/machine.hpp"

namespace whole {

namespace string_detail {

// Flat 32-bit MOVS. Snapshot the entire source before the staged store, even
// on overlap. The dword puts wrap the indices, not the memory accesses.
template<unsigned size>
    requires(size == 1 || size == 2 || size == 4)
void move_element(pcode::integer::Step& s, pcode::integer::Word to, pcode::integer::Word direction) {
    using namespace pcode::integer;
    constexpr unsigned esi = 24, edi = 28;
    const Word advance = direction != 0 ? Word{0} - size : Word{size};
    const Word from = s.reg(esi, 4);
    s.store(to, size, s.load(from, size));
    s.put(edi, 4, to + advance);
    s.put(esi, 4, from + advance);
}

}  // namespace string_detail

// a4, 66 a5: ECX is not an input or output. The caller retires the Step.
template<unsigned size>
    requires(size == 1 || size == 2)
void single_move_string(pcode::integer::Step& s) {
    // The non-REP graph captures EDI before the first DF read, then ESI.
    constexpr unsigned edi = 28, df = 0x20a;
    const auto to = s.reg(edi, 4);
    string_detail::move_element<size>(s, to, s.flag(df));
}

// REP MOVS and REP STOS, flat 32-bit segments. One call moves one element and costs one
// budget unit; true means the instruction repeats at the same pc. A zero count costs one
// unit and touches neither memory nor DF. No status flag is read or written.
//
// Elements are committed strictly in order, so an overlapping run sees its own earlier
// stores. A refusal leaves that element uncommitted: ECX, ESI, EDI and RAM describe the
// last completed one and the instruction can be re-entered at pc. An element crossing
// 2^32 is refused; the pointers themselves wrap.

// f3 a4 (size 1), f3 a5 (size 4)
template<unsigned size>
    requires(size == 1 || size == 4)
bool move_string(pcode::integer::Machine& m, pcode::u32 pc) {
    using namespace pcode::integer;
    constexpr unsigned ecx = 4, edi = 28, df = 0x20a;

    Step s(m, pc, 2);
    const Word count = s.reg(ecx, 4);
    if (count == 0) {
        s.retire();
        return false;
    }
    const Word direction = s.flag(df);
    string_detail::move_element<size>(s, s.reg(edi, 4), direction);
    s.put(ecx, 4, count - 1);
    s.retire();
    return count != 1;
}

// 66 f3 ab (size 2), f3 ab (size 4)
template<unsigned size>
    requires(size == 2 || size == 4)
bool store_string(pcode::integer::Machine& m, pcode::u32 pc) {
    using namespace pcode::integer;
    constexpr unsigned eax = 0, ecx = 4, edi = 28, df = 0x20a;

    Step s(m, pc, size == 2 ? 3 : 2);
    const Word count = s.reg(ecx, 4);
    if (count == 0) {
        s.retire();
        return false;
    }
    const Word advance = s.flag(df) != 0 ? Word{0} - size : Word{size};
    const Word to = s.reg(edi, 4);
    s.store(to, size, s.reg(eax, size));
    s.put(ecx, 4, count - 1);
    s.put(edi, 4, to + advance);
    s.retire();
    return count != 1;
}

}  // namespace whole
