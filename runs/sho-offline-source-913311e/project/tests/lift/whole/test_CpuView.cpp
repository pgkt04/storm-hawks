// Synthetic register effects, no image, CPUID intrinsic or external services.
#include "cpu_view.hpp"

#include <cstdio>

using namespace pcode;
using namespace pcode::integer;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed check on line %d\n", __LINE__); return 1; } } while (0)

namespace {
constexpr u32 pc = 0x1210;
constexpr unsigned id = 0x214, af = 0x204;

void seed(Machine& m, u32 leaf, u32 ecx, bool id_known = true) {
    Step s(m, pc - 1, 1);
    s.put(0, 4, leaf);
    s.put(4, 4, ecx);
    s.put(8, 4, 0x98765432);
    s.put(12, 4, 0x33221100);
    s.put(16, 4, 0x4000);
    s.put(20, 4, 0x4010);
    s.put(24, 4, 0x11223344);
    s.put(28, 4, 0x55667788);
    s.set_flag(0x200, 1);
    s.set_flag(0x206, 0);
    s.set_flag(0x20a, 1);
    s.set_flag(af, 1);
    s.invalidate(af);
    if (id_known) s.set_flag(id, ecx & 1);
    s.retire();
    m.xmm[1] = {{0x5566, 0x7788, 0x99aa, 0xbbcc}, 0x5};
}

bool preserved(const Machine& m, const Registers& before) {
    for (unsigned i = esp; i < before.gpr.size(); ++i)
        if (m.regs.gpr[i] != before.gpr[i]) return false;
    for (unsigned i = flags_base; i < flags_end; ++i)
        if (m.regs.known.defined(i) != before.known.defined(i)) return false;
    return m.regs.flags == before.flags && m.xmm[1].known == 0x5 && m.xmm[1].lanes[0] == 0x5566
        && m.xmm[1].lanes[3] == 0xbbcc && !m.ram.last_fault() && m.policy.depth() == 0;
}

bool refused(Machine& m, Stop expected, bool id_writable = true) {
    const auto before = m.regs;
    const auto budget = m.remaining;
    try {
        whole::guest_cpuid(m, pc, whole::FlagProfile{id_writable, 0});
    } catch (const Fault& fault) {
        return fault.reason == expected && fault.pc == pc && fault.memory == Status::ok
            && m.remaining == budget && m.regs.gpr == before.gpr && preserved(m, before);
    }
    return false;
}
}  // namespace

int main() {
    for (u32 ecx : {0u, 2u, 0xffffffffu}) {
        for (u32 leaf : {0u, 1u}) {
            Machine m({}, 0x1000, 0x2000, 0x3000, 0x5000, 3);
            seed(m, leaf, ecx);
            const auto before = m.regs;
            whole::guest_cpuid(m, pc, whole::FlagProfile{true, 0});
            CHECK(m.remaining == 1 && preserved(m, before));
            Step view(m, pc + 2, 1);
            CHECK(view.reg(0, 4) == (leaf == 0 ? 1u : 0u));
            CHECK(view.reg(12, 4) == 0 && view.reg(4, 4) == 0);
            CHECK(view.reg(8, 4) == (leaf == 1 ? 0x06000001u : 0u));
            // Last budget unit succeeds, with the previous EAX as the new leaf.
            whole::guest_cpuid(m, pc + 2, whole::FlagProfile{true, 0});
            CHECK(m.remaining == 0 && m.regs.gpr[0] == leaf && preserved(m, before));
            CHECK(refused(m, Stop::exhausted));
        }
    }
    for (u32 leaf : {0u, 1u}) {
        Machine m({}, 0x1000, 0x2000, 0x3000, 0x5000, 3);
        seed(m, leaf, 1, false);
        CHECK(refused(m, Stop::undefined_flag));
        seed(m, leaf, 1);
        CHECK(refused(m, Stop::unsupported, false));
    }
    for (u32 leaf : {2u, 7u, 0x10001u, 0x40000000u, 0x80000000u, 0x80000002u, 0xffffffffu}) {
        Machine m({}, 0x1000, 0x2000, 0x3000, 0x5000, 2);
        seed(m, leaf, 0x87654321);
        CHECK(refused(m, Stop::unsupported));
    }
    return 0;
}
