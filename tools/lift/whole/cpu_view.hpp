#pragma once

#include "flag_pair.hpp"

namespace whole {
namespace cpu_view {

// The same explicit CPU model controls CPUID.1:EDX.TSC and user-mode RDTSC.
// Check the profile metadata here, not the current value of any guest flag.
[[nodiscard]] inline pcode::u32 timestamp_feature(const std::optional<FlagProfile>& profile, pcode::u32 pc) {
    using namespace pcode::integer;
    if (!profile || !profile->id_writable || profile->iopl > 3) throw Fault{Stop::unsupported, pc};
    switch (profile->counter) {
    case CounterProfile::absent: return 0;
    case CounterProfile::virtual_10mhz:
        if (profile->iopl == 0) return 1u << 4;
        break;
    }
    throw Fault{Stop::unsupported, pc};
}

} // namespace cpu_view

// Anonymous 32-bit guest, not a physical processor model. EFLAGS.ID is
// writable, not an enable bit. Neither accepted leaf has an ECX subleaf.
inline void guest_cpuid(pcode::integer::Machine& m, pcode::u32 pc,
                        const std::optional<FlagProfile>& profile) {
    using namespace pcode::integer;
    constexpr unsigned eax = 0, ecx = 4, edx = 8, ebx = 12, id = 0x214;
    constexpr pcode::u32 max_basic = 1;
    // Guest x87 and XMM facilities. This selects the SSE2 probe, not a grant
    // to execute arbitrary instructions: each operation still needs lowering.
    constexpr pcode::u32 fpu = 1u << 0, sse = 1u << 25, sse2 = 1u << 26;

    Step s(m, pc, 2);
    const auto tsc = cpu_view::timestamp_feature(profile, pc);
    // Require initialized guest system flags. Both ID=0 and ID=1 are valid.
    (void)s.flag(id);
    const auto leaf = s.reg(eax, 4);
    if (leaf > max_basic) throw Fault{Stop::unsupported, pc};

    // Leaf 0: max basic leaf and no vendor string. Leaf 1: no signature,
    // topology or additional ECX features. No host input or guest RAM access.
    s.put(eax, 4, leaf == 0 ? max_basic : 0u);
    s.put(ebx, 4, 0);
    s.put(edx, 4, leaf == 1 ? fpu | sse | sse2 | tsc : 0u);
    s.put(ecx, 4, 0);
    s.retire();
}

}  // namespace whole
