#pragma once

#include "integer/machine.hpp"

#include <array>
#include <optional>

namespace whole {

// PUSHFD (9c) and POPFD (9d) for one CPL3, 32-bit protected-mode guest thread.
//
// The raw P-Code only identifies the instruction. It omits EFLAGS bit 1 and IOPL, and it lets
// POPFD write IF and clear VIF/VIP at any privilege. The architectural CPL3 rule is used here.
namespace eflags {
using pcode::u32;
inline constexpr u32 cf = 1u << 0, always_one = 1u << 1, pf = 1u << 2, af = 1u << 4, zf = 1u << 6, sf = 1u << 7,
                     tf = 1u << 8, interrupt = 1u << 9, df = 1u << 10, of = 1u << 11, iopl_shift = 12,
                     iopl = 3u << iopl_shift, nt = 1u << 14, ac = 1u << 18, vif = 1u << 19, vip = 1u << 20,
                     id = 1u << 21;
inline constexpr u32 status = cf | pf | af | zf | sf | of;

struct Bit {
    u32 mask;
    unsigned reg;
};
inline constexpr std::array<Bit, 14> bits{{{cf, 0x200}, {pf, 0x202}, {af, 0x204}, {zf, 0x206}, {sf, 0x207},
                                           {tf, 0x208}, {interrupt, 0x209}, {df, 0x20a}, {of, 0x20b}, {nt, 0x20d},
                                           {ac, 0x211}, {vif, 0x212}, {vip, 0x213}, {id, 0x214}}};
}  // namespace eflags

// An explicit CPL3 virtual-counter capability. The ordinary user-mode
// profile does not opt in, even when CPUID is available.
enum class CounterProfile : pcode::u8 { absent, virtual_10mhz };

// Guest choices, never host observations. An absent profile stops both instructions.
struct FlagProfile {
    bool id_writable;  // must agree with the guest CPUID profile
    pcode::u32 iopl;   // 0..3; not represented in Registers
    CounterProfile counter = CounterProfile::absent;
};

// Trusted setup from an explicit initial EFLAGS word. Status flags have no meaningful initial value
// and stay unknown, so the word may not claim them. False leaves regs alone.
[[nodiscard]] inline bool define_system_flags(pcode::integer::Registers& regs, FlagProfile profile,
                                              pcode::u32 image) noexcept {
    using namespace eflags;
    // TF and AC need trap and alignment-check delivery. VIF/VIP are never live for a Win32 thread.
    constexpr u32 allowed = always_one | interrupt | df | iopl | nt | id;
    if (profile.iopl > 3 || (image & ~allowed) || !(image & always_one) ||
        (image & iopl) >> iopl_shift != profile.iopl)
        return false;
    for (const auto [mask, reg] : bits) {
        if (mask & status) continue;
        regs.known.define(reg);
        regs.flags[reg - pcode::integer::flags_base] = (image & mask) != 0;
    }
    return true;
}

namespace flag_pair_detail {
inline const FlagProfile& require(const std::optional<FlagProfile>& profile, pcode::u32 unproved, pcode::u32 pc) {
    if (!profile || profile->iopl > 3 || (unproved & ~eflags::status))
        throw pcode::integer::Fault{pcode::integer::Stop::unsupported, pc};
    return *profile;
}
}  // namespace flag_pair_detail

// unobserved: status bits which flag_pair.py proved cannot influence any later branch, address,
// surviving store or call. The proof fixes such a bit to 0, so 0 is stored and the flag stays
// unknown; a flag that is known after all contradicts the proof and stops. Every other unknown
// flag stops too. Pass 0 without a proof.
inline void push_flags(pcode::integer::Machine& m, pcode::u32 pc, const std::optional<FlagProfile>& profile,
                       pcode::u32 unobserved) {
    using namespace pcode::integer;
    Step s(m, pc, 1);
    const FlagProfile& guest = flag_pair_detail::require(profile, unobserved, pc);
    pcode::u32 image = eflags::always_one | (guest.iopl << eflags::iopl_shift);
    for (const auto [mask, reg] : eflags::bits) {
        if (mask & unobserved) {
            if (m.regs.known.defined(reg)) throw Fault{Stop::unsupported, pc};
        } else if (s.flag(reg)) {
            image |= mask;
        }
    }
    const Word top = sub(s.reg(esp, 4), 4, 32);
    s.store(top, 4, image);
    s.put(esp, 4, top);
    s.retire();
}

// unknown: status bits of the popped word which the same proof traced to an unknown flag. They
// come back unknown, not as the stored placeholder.
inline void pop_flags(pcode::integer::Machine& m, pcode::u32 pc, const std::optional<FlagProfile>& profile,
                      pcode::u32 unknown) {
    using namespace pcode::integer;
    Step s(m, pc, 1);
    const FlagProfile& guest = flag_pair_detail::require(profile, unknown, pc);
    const Word top = s.reg(esp, 4);
    const Word image = s.load(top, 4);
    // Single-step and alignment-check exceptions are not modelled.
    if (image & (eflags::tf | eflags::ac)) throw Fault{Stop::unsupported, pc};
    // CPL3: IOPL, VM, VIF, VIP and reserved bits are ignored; IF needs IOPL 3.
    const pcode::u32 fixed = eflags::vif | eflags::vip | (guest.iopl == 3 ? 0 : eflags::interrupt) |
                             (guest.id_writable ? 0 : eflags::id);
    for (const auto [mask, reg] : eflags::bits) {
        if (mask & fixed) continue;
        if (mask & unknown) s.invalidate(reg);
        else s.set_flag(reg, (image & mask) != 0);
    }
    s.put(esp, 4, add(top, 4, 32));
    s.retire();
}

// Generated statements. Client supplies std::optional<FlagProfile> flag_profile.
template<class Client>
void pushfd(Client& m, pcode::u32 pc, pcode::u32 unobserved) { push_flags(m, pc, m.flag_profile, unobserved); }

template<class Client>
void popfd(Client& m, pcode::u32 pc, pcode::u32 unknown) { pop_flags(m, pc, m.flag_profile, unknown); }

}  // namespace whole
