// Synthetic labels and register bytes only. Never dispatch the returned Transfer.
#include "table_branch.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <utility>

namespace {
using namespace pcode;
using namespace pcode::integer;
#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "CaseTargets:%d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

constexpr u32 owner = 0xb3214000, pc = 0xb3214813, scratch = 0x32000;
constexpr Site setup{0x113, 0, Site::whole_instruction};
constexpr CallEdge edge{owner - 73, owner, owner - 68};
constexpr std::array<u32, 5> expected{owner + 0x9ab, owner + 7, owner + 7, owner + 0x503, owner + 0x190};

Transfer choose(Machine& m, unsigned reg) {
    return whole::table_branch<0xb32149ab, 0xb3214007, 0xb3214007, 0xb3214503, 0xb3214190>(m, pc, owner, reg);
}

// At the largest permitted arity, also exercise selectors past the signed-byte midpoint.
template<std::size_t... I>
Transfer largest(Machine& m, std::index_sequence<I...>) {
    return whole::table_branch<(owner + 0x300u - 3u * static_cast<u32>(I))...>(m, pc, owner, 28);
}

void selector(Machine& m, unsigned reg, u32 value) {
    for (unsigned b = 0; b < 4; ++b) m.regs.gpr[reg + b] = static_cast<u8>(value >> (8 * b));
    m.regs.gpr_known = u32{15} << reg; // Every unrelated register, even ESP, is undefined.
}

struct Fixture {
    Machine m{{&edge, 1}, owner - 0x100, owner + 0x2000, scratch, scratch + 4096, 80};
    CallPolicy<shadow_depth>::ReturnHold receipt;

    Fixture() {
        const auto call = m.policy.call(CallKind::direct, edge.site, edge.target, edge.resume, scratch + 4096);
        CHECK(call.status == CallStatus::ok && call.esp == scratch + 4092);
        receipt = m.policy.hold_return();
        CHECK(m.policy.balanced_hold(receipt));
        CHECK(m.ram.map_page(setup, scratch, GuestMemory::Rights::read_write) == Status::ok);
        CHECK(m.ram.store(setup, scratch + 4092, static_cast<u32>(edge.resume)) == Status::ok);
        CHECK(m.ram.store(setup, scratch, u32{0xabad1234}) == Status::ok);
        m.callers.fill(0x89abcdef);
        m.regs.gpr.fill(0x59);
        m.regs.flags.fill(1);
        m.regs.known.define(0x207); // Neither of the guard's flag inputs is defined here.
        m.regs.known.define(0x20b);
        m.mxcsr = 0x1f80;
        for (auto& x : m.xmm) x = {{0x24, 0x700, 0x87654, 0xfedcba98}, 5};
    }

    void preserved(const Registers& before, Word budget) {
        CHECK(m.remaining == budget);
        CHECK(m.regs.gpr == before.gpr && m.regs.gpr_known == before.gpr_known);
        CHECK(m.regs.flags == before.flags);
        for (unsigned f = flags_base; f != flags_end; ++f)
            CHECK(m.regs.known.defined(f) == before.known.defined(f));
        CHECK(m.mxcsr == 0x1f80u);
        constexpr std::array<u32, 4> lanes{0x24, 0x700, 0x87654, 0xfedcba98};
        for (const auto& x : m.xmm) CHECK(x.known == 5 && x.lanes == lanes);
        for (auto saved : m.callers) CHECK(saved == 0x89abcdef);
        CHECK(m.policy.remaining() == 79 && m.policy.depth() == 1 && m.policy.balanced_hold(receipt));
        CHECK(!m.ram.last_fault());
        u32 word{};
        CHECK(m.ram.load(setup, scratch, word) == Status::ok && word == 0xabad1234);
        CHECK(m.ram.load(setup, scratch + 4092, word) == Status::ok && word == edge.resume);
    }

    template<class Operation>
    void reject(Stop why, Operation op) {
        const auto before = m.regs;
        const auto budget = m.remaining;
        const auto tag = m.opaque_owner();
        try {
            (void)op();
        } catch (const Fault& fault) {
            CHECK(fault.reason == why && fault.pc == pc);
            CHECK(fault.call == CallStatus::unknown && fault.memory == Status::ok);
            CHECK(m.opaque_owner() == tag);
            preserved(before, budget);
            return;
        }
        CHECK(false);
    }
};

void exact_order_and_width() {
    Fixture f;
    Machine& m = f.m;
    for (const unsigned reg : {28u, 0u, 24u, 4u, 20u, 8u, 12u}) {
        for (u32 index : {4u, 0u, 3u, 1u, 2u}) {
            selector(m, reg, index);
            const auto before = m.regs;
            const auto budget = m.remaining;
            const auto result = choose(m, reg);
            CHECK(result.owner == owner && result.pc == expected[index]);
            f.preserved(before, budget - 1);
        }
        for (u32 index : {5u, 0x10002u, 0x40000001u, 0xfffffffeu}) {
            selector(m, reg, index);
            f.reject(Stop::unsupported, [&] { return choose(m, reg); });
        }
        for (unsigned byte = 0; byte < 4; ++byte) {
            selector(m, reg, 1);
            m.regs.gpr_known &= ~(u32{1} << (reg + byte));
            f.reject(Stop::undefined_gpr, [&] { return choose(m, reg); });
        }
    }
    m.regs.gpr.fill(0);
    m.regs.gpr_known = UINT32_MAX;
    for (const unsigned bad : {esp, 3u, 13u, 25u, 29u, 32u, 0xfffffffcu})
        f.reject(Stop::unsupported, [&] { return choose(m, bad); });
}

void opaque_and_final_step() {
    Fixture f;
    Machine& m = f.m;
    selector(m, 4, 1);
    constexpr ImportDefinition token{owner, owner + 0x70, 0x3a040, 20};
    Step(m, token.load_pc, 6).retire_import(token);
    f.reject(Stop::unsupported, [&] { return choose(m, token.reg_offset); });
    const auto before = m.regs;
    const auto budget = m.remaining;
    const auto chosen = whole::table_branch<0xb3214017, 0xb32146ef>(m, pc, owner, 4);
    CHECK(chosen.owner == owner && chosen.pc == 0xb32146ef);
    f.preserved(before, budget - 1);
    CHECK(Step(m, pc, 7).holds_import(token));
    m.remaining = 1;
    f.reject(Stop::unsupported, [&] { return choose(m, token.reg_offset); });
    const auto last = choose(m, 4);
    CHECK(last.owner == owner && last.pc == expected[1]);
    f.preserved(before, 0);
    CHECK(m.opaque_owner() == owner);
    f.reject(Stop::exhausted, [&] { return choose(m, 4); });
    f.reject(Stop::exhausted, [&] { return choose(m, token.reg_offset); });
}

void upper_limit() {
    Fixture f;
    Machine& m = f.m;
    const auto jump = [&] { return largest(m, std::make_index_sequence<128>{}); };
    selector(m, 28, 128);
    f.reject(Stop::unsupported, jump);
    selector(m, 28, 127);
    const auto before = m.regs;
    const auto chosen = jump();
    CHECK(chosen.owner == owner && chosen.pc == owner + 0x183);
    f.preserved(before, 79);
}
} // namespace

int main() {
    exact_order_and_width();
    opaque_and_final_step();
    upper_limit();
}
