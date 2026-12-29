// Pure synthetic states and RAM. Exercise the real consumers, not raw register storage.
#include "cpu_view.hpp"
#include "float_convert.hpp"
#include "lahf.hpp"
#include "repe_cmpsb.hpp"
#include "string_step.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
constexpr u32 pc = 0x1150, page = 0x3000, dest = page + 16;
constexpr Site setup{0, 0, Site::whole_instruction};
constexpr unsigned eax = 0, ecx = 4, edx = 8, ebx = 12, esi = 24, edi = 28;
constexpr unsigned df = 0x20a, id = 0x214;

#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "GprAudit line %d: %s\n", __LINE__, #c); std::abort(); } } while (false)

template<class Action>
void needs_definition(Machine& m, Action action) {
    const auto budget = m.remaining;
    try {
        action();
    } catch (const Fault& f) {
        CHECK(f.pc == pc && f.reason == Stop::undefined_gpr && f.memory == Status::ok);
        CHECK(m.remaining == budget && !m.ram.last_fault());
        return;
    }
    CHECK(false);
}

void count_before_memory() {
    for (u32 stale : {0u, 1u}) {
        Machine m({}, 0x1000, 0x2000, page, page + 0x1000, 12);
        Step seed(m, pc, 1);
        seed.put(esi, 4, page);
        seed.put(edi, 4, dest);
        seed.put(ecx, 4, stale);
        seed.invalidate_volatile();
        seed.put(ecx, 2, stale); // CX alone proves neither skip nor iteration.
        seed.retire();
        // DF is unknown and RAM unmapped: neither may be consulted before the count.
        needs_definition(m, [&] { whole::move_string<1>(m, pc); });
        needs_definition(m, [&] { whole::store_string<4>(m, pc); });
        needs_definition(m, [&] { whole::compare_string_byte(m, pc); });
        Step skip(m, pc, 1);
        skip.put(ecx, 4, 0);
        skip.retire();
        const auto left = m.remaining;
        CHECK(!whole::move_string<1>(m, pc));
        CHECK(!whole::store_string<4>(m, pc)); // EAX need not exist for zero count.
        CHECK(!whole::compare_string_byte(m, pc));
        const Step view(m, pc, 1);
        CHECK(m.remaining == left - 3 && !m.ram.last_fault());
        CHECK(view.reg(esi, 4) == page && view.reg(edi, 4) == dest && view.reg(ecx, 4) == 0);
    }
}

void partial_accumulator_store() {
    Machine m({}, 0x1000, 0x2000, page, page + 0x1000, 12);
    CHECK(m.ram.map_page(setup, page, GuestMemory::Rights::read_write) == Status::ok);
    CHECK(m.ram.store(setup, dest, u32{0xa5a5a5a5}) == Status::ok);
    Step seed(m, pc, 1);
    seed.put(eax, 4, 0xdeadbeef);
    seed.invalidate_volatile();
    seed.put(ecx, 4, 1);
    seed.put(edi, 4, dest);
    seed.set_flag(df, 0);
    for (const auto [mask, off] : whole::eflags::bits)
        if (mask <= 0xffu) seed.set_flag(off, (mask & 0xc1u) != 0);
    seed.retire();

    Step flags(m, pc, 1);
    whole::lahf(flags); // Only AH is now an independent definition.
    CHECK(Step(m, pc, 1).reg(eax + 1, 1) == 0xc3);
    needs_definition(m, [&] { whole::store_string<2>(m, pc); });
    Step low(m, pc, 1);
    low.put(eax, 1, 0x7b);
    low.retire();
    needs_definition(m, [&] { whole::store_string<4>(m, pc); });
    Step before(m, pc, 1);
    CHECK(before.reg(ecx, 4) == 1 && before.reg(edi, 4) == dest && before.load(dest, 4) == 0xa5a5a5a5);
    CHECK(!whole::store_string<2>(m, pc));
    Step after(m, pc, 1);
    CHECK(after.reg(ecx, 4) == 0 && after.reg(edi, 4) == dest + 2 && after.load(dest, 4) == 0xa5a5c37b);
}

void leaf_requires_full_eax() {
    Machine m({}, 0x1000, 0x2000, page, page + 0x1000, 12);
    Step seed(m, pc, 1);
    seed.put(eax, 4, 1); // There is a plausible but stale leaf in backing storage.
    seed.put(ebx, 4, 0xbadc0de);
    seed.set_flag(id, 0);
    seed.invalidate_volatile();
    seed.put(eax, 2, 1);
    seed.retire();
    needs_definition(m, [&] { whole::guest_cpuid(m, pc, whole::FlagProfile{true, 0}); });
    Step leaf(m, pc, 1);
    CHECK(leaf.reg(ebx, 4) == 0xbadc0de);
    leaf.put(eax, 4, 1);
    leaf.retire();
    whole::guest_cpuid(m, pc, whole::FlagProfile{true, 0}); // This leaf has no ECX input.
    const Step view(m, pc, 1);
    CHECK(view.reg(eax, 4) == 0 && view.reg(ebx, 4) == 0);
    CHECK(view.reg(ecx, 4) == 0 && view.reg(edx, 4) == 0x06000001u);
}

void mixed_register_files() {
    Machine m({}, 0x1000, 0x2000, page, page + 0x1000, 12);
    m.mxcsr = 0x1f80u;
    m.xmm[2] = {{0x12345678, 9, 10, 11}, 0xa};
    Step seed(m, pc, 1);
    seed.put(edx, 4, 0x01000001); // stale conversion would also set precision
    seed.invalidate_volatile();
    seed.put(edx, 2, 1);
    seed.retire();
    needs_definition(m, [&] {
        Step read(m, pc, 4);
        whole::sse32::cvtsi2ss_reg(m, read, pc, 2, edx);
    });
    CHECK(m.mxcsr == 0x1f80u && m.xmm[2].lanes[0] == 0x12345678 && m.xmm[2].known == 0xa);
    m.xmm[1] = xmm_load_scalar(0x3fc00000); // +1.5
    Step define(m, pc, 4);
    whole::sse32::cvttss2si_reg(m, define, pc, edx, 1);
    Step read(m, pc, 4);
    CHECK(read.reg(edx, 4) == 1 && m.mxcsr == 0x1fa0u);
    whole::sse32::cvtsi2ss_reg(m, read, pc, 2, edx);
    CHECK(m.xmm[2].lanes[0] == 0x3f800000u && m.xmm[2].known == 0xb);
    CHECK(m.xmm[2].lanes[1] == 9 && m.xmm[2].lanes[3] == 11);
}
} // namespace

int main() {
    count_before_memory();
    partial_accumulator_store();
    leaf_requires_full_eax();
    mixed_register_files();
}
