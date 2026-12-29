// Invented constants only. No generated code, guest inputs or guest decoding.
#include "table_branch.hpp"
#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
#define CHECK(e) do { if (!(e)) { std::fprintf(stderr, "JumpTargets:%d: %s\n", __LINE__, #e); std::abort(); } } while (false)

constexpr u32 owner = 0x7200, pc = 0x7220;
constexpr std::array<u32, 4> ordered{0x7235, 0x720c, 0x7235, 0x7253};
Transfer jump(Machine& m, unsigned reg) {
    return whole::table_branch<0x7235, 0x720c, 0x7235, 0x7253>(m, pc, owner, reg);
}
void put(Machine& m, unsigned reg, u32 value) {
    Step s(m, 0x7204, 1);
    s.put(reg, 4, value);
    s.retire();
}
void unchanged_regs(const Registers& before, const Registers& after) {
    CHECK(after.gpr == before.gpr && after.gpr_known == before.gpr_known);
    CHECK(after.flags == before.flags);
    for (unsigned f = flags_base; f < flags_end; ++f)
        CHECK(after.known.defined(f) == before.known.defined(f));
}
void rejects(Machine& m, unsigned reg, Stop why) {
    auto budget = m.remaining, policy_budget = m.policy.remaining();
    auto regs = m.regs;
    auto tag_owner = m.opaque_owner();
    try { (void)jump(m, reg); }
    catch (Fault f) {
        CHECK(f.pc == pc && f.reason == why);
        CHECK(m.remaining == budget && m.policy.remaining() == policy_budget);
        CHECK(m.opaque_owner() == tag_owner);
        unchanged_regs(regs, m.regs);
        return;
    }
    std::abort();
}
}

int main() {
    // No RAM mapped; every selection must use the template list, including a
    // backwards edge and a repeated destination. A live shadow receipt survives.
    constexpr CallEdge edge{0x7102, owner, 0x7107};
    Machine m({&edge, 1}, 0x7000, 0x7800, 0xa000, 0xb000, 200);
    CHECK(m.policy.call(CallKind::direct, edge.site, edge.target, edge.resume, 0xafe0).status == CallStatus::ok);
    auto hold = m.policy.hold_return();
    m.regs.gpr.fill(0x63);
    m.regs.flags.fill(1);
    m.regs.known.define(0x200);
    for (unsigned reg : {0u, 4u, 8u, 12u, 20u, 24u, 28u}) {
        for (u32 i = 0; i < ordered.size(); ++i) {
            put(m, reg, i);
            const auto budget = m.remaining, policy_budget = m.policy.remaining();
            const auto before = m.regs;
            const auto chosen = jump(m, reg);
            CHECK(chosen.owner == owner && chosen.pc == ordered[i]);
            CHECK(m.remaining == budget - 1 && m.policy.remaining() == policy_budget);
            CHECK(m.policy.balanced_hold(hold));
            unchanged_regs(before, m.regs);
        }
    }
    for (u32 i : {4u, 0x100u, 0x80000000u, 0xffffffffu}) {
        put(m, 8, i);
        rejects(m, 8, Stop::unsupported);
    }
    // All illegal byte offsets would otherwise see zero, a valid index.
    m.regs.gpr.fill(0);
    for (unsigned bad : {1u, 2u, 15u, esp, 31u, 32u, 0xffffffffu}) rejects(m, bad, Stop::unsupported);
    for (unsigned byte = 0; byte < 4; ++byte) {
        m.regs.gpr_known = ~(u32{1} << (8 + byte));
        rejects(m, 8, Stop::undefined_gpr);
    }
    m.regs.gpr_known = UINT32_MAX;
    // An opaque register's zero backing is not a numeric index. A disjoint
    // readable register can select without destroying that identity.
    constexpr ImportDefinition token{owner, 0x7208, 0xd210, 24};
    Step(m, token.load_pc, 6).retire_import(token);
    rejects(m, token.reg_offset, Stop::unsupported);
    put(m, 8, 1);
    CHECK(jump(m, 8).pc == ordered[1]);
    CHECK(Step(m, pc, 1).holds_import(token));
    CHECK(m.policy.balanced_hold(hold));
    m.remaining = 0;
    rejects(m, 8, Stop::exhausted);
}
