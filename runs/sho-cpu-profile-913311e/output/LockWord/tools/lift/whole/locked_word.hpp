#pragma once

#include "carry_ops.hpp"

namespace whole {

// Only single-owner GuestMemory: no interleaving, external backing or observable
// reads. A locked dword is one checked read and one staged write. The caller
// forms the wrapped EA before any register output and retires the Step once.
namespace locked_detail {

[[nodiscard]] inline pcode::integer::Word load32(pcode::integer::Step& s, pcode::u32 pc,
                                                pcode::integer::Word ea) {
    using namespace pcode::integer;
    // As for the interlocked ABI, split / unaligned locked operands are outside
    // the supported profile. Do not silently narrow an invalid address here.
    if (ea > UINT32_MAX) throw Fault{Stop::memory, pc, pcode::GuestMemory::wrap};
    if (ea % 4) throw Fault{Stop::memory, pc, pcode::GuestMemory::bad_alignment};
    return s.load(ea, 4);
}

inline void stage(pcode::integer::Step& s, pcode::integer::Word ea,
                  pcode::integer::Word value, const CarryResult& flags) {
    s.store(ea, 4, value);
    s.set_flag(0x200, flags.cf);
    s.set_flag(0x202, flags.pf);
    s.set_flag(0x204, flags.af); // Defined by the arithmetic, absent from the listing.
    s.set_flag(0x206, flags.zf);
    s.set_flag(0x207, flags.sf);
    s.set_flag(0x20b, flags.of);
}

} // namespace locked_detail

// The decoder supplies a sign-extended immediate as an unsigned dword. None
// of these instructions consumes a prior flag, including CF.
inline void locked_add32(pcode::integer::Step& s, pcode::u32 pc,
                         pcode::integer::Word ea, pcode::integer::Word imm) {
    using namespace pcode::integer;
    if (imm > UINT32_MAX) throw Fault{Stop::unsupported, pc};
    const auto old = locked_detail::load32(s, pc, ea);
    const auto sum = carry_result<Carry::add, 4>(old, imm, false);
    locked_detail::stage(s, ea, sum.value, sum);
}

// src is a byte offset. The source must be readable even though XADD
// subsequently supplies a full replacement definition for that register.
template<unsigned src>
    requires(src < 32 && src % 4 == 0)
void locked_xadd32(pcode::integer::Step& s, pcode::u32 pc, pcode::integer::Word ea) {
    const auto old = locked_detail::load32(s, pc, ea);
    const auto sum = carry_result<Carry::add, 4>(old, s.reg(src, 4), false);
    locked_detail::stage(s, ea, sum.value, sum);
    s.put(src, 4, old);
}

template<unsigned src>
    requires(src < 32 && src % 4 == 0)
void locked_cmpxchg32(pcode::integer::Step& s, pcode::u32 pc, pcode::integer::Word ea) {
    constexpr unsigned eax = 0;
    const auto old = locked_detail::load32(s, pc, ea);
    const auto diff = carry_result<Carry::subtract, 4>(s.reg(eax, 4), old, false);
    // Only equality consumes the replacement. Even on mismatch the locked
    // operand requires write access: re-store the fully known original dword.
    locked_detail::stage(s, ea, diff.zf ? s.reg(src, 4) : old, diff);
    if (!diff.zf) s.put(eax, 4, old);
}

} // namespace whole
