// Synthetic register states and private guest RAM only.
#include "conditional_move.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
using whole::Cmov;
using whole::cmov_mem_z;
using whole::cmov_reg;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "ConditionalMove:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr unsigned eax = 0, edx = 8, ebx = 12, esi = 24;
constexpr unsigned cf = 0x200, zf = 0x206, sf = 0x207, of = 0x20b;
constexpr u32 pc = 0x1300, page = 0x7000;
constexpr Site setup{0, 0, Site::whole_instruction};

template<unsigned dst, unsigned src>
concept DistinctMove = requires(Step& s) { cmov_reg<Cmov::z, dst, src>(s); };
static_assert(!DistinctMove<ebx, ebx> && !DistinctMove<eax, eax + 1> && !DistinctMove<32, eax>);

Machine fresh() { return Machine({}, 0x1000, 0x2000, page, page + 0x2000, 20); }

bool same(const Registers& a, const Registers& b) {
    if (a.gpr != b.gpr || a.gpr_known != b.gpr_known || a.flags != b.flags) return false;
    for (unsigned f = flags_base; f < flags_end; ++f)
        if (a.known.defined(f) != b.known.defined(f)) return false;
    return true;
}

template<class F>
void refused(Machine& m, Stop reason, F action, Status status = Status::ok) {
    const auto before = m.regs;
    const auto budget = m.remaining;
    const auto owner = m.opaque_owner();
    try {
        action();
    } catch (const Fault& f) {
        CHECK(f.pc == pc && f.reason == reason && f.memory == status);
        CHECK(m.remaining == budget && same(m.regs, before) && m.opaque_owner() == owner);
        return;
    }
    CHECK(false);
}

template<Cmov op, unsigned dst, unsigned src>
void move(Machine& m) {
    Step s(m, pc, 3);
    cmov_reg<op, dst, src>(s);
    s.retire();
}

// Four-bit index, low to high: CF, ZF, SF, OF. A truth-table bit gives
// the selected source; required is independently the validity mask.
template<Cmov op>
void truth_table(unsigned selected, unsigned required) {
    constexpr std::array inputs{cf, zf, sf, of};
    for (unsigned bits = 0; bits < 16; ++bits) {
        for (unsigned known = 0; known < 16; ++known) {
            auto m = fresh();
            Step seed(m, pc, 1);
            seed.put(eax, 4, 0x01020304);
            seed.put(esi, 4, 0xfedcba98);
            seed.set_flag(0x202, 1); // unrelated defined PF, undefined AF
            for (unsigned i = 0; i < inputs.size(); ++i) {
                seed.set_flag(inputs[i], (bits >> i) & 1u);
                if (!(known & (1u << i))) seed.invalidate(inputs[i]);
            }
            seed.retire();
            if ((known & required) != required) {
                refused(m, Stop::undefined_flag, [&] { move<op, eax, esi>(m); });
                continue;
            }
            auto expected = m.regs;
            if (selected & (1u << bits))
                for (unsigned i = 0; i < 4; ++i) expected.gpr[eax + i] = expected.gpr[esi + i];
            const auto budget = m.remaining;
            move<op, eax, esi>(m);
            CHECK(same(m.regs, expected) && m.remaining == budget - 1 && !m.ram.last_fault());
        }
    }
}

void partial_registers() {
    auto m = fresh();
    Step seed(m, pc, 1);
    seed.invalidate_volatile();
    seed.put(eax + 1, 1, 0x9f);
    seed.put(edx, 2, 0x1234);
    seed.put(esi, 4, 0x80402010);
    seed.set_flag(zf, 0);
    seed.retire();
    const auto before = m.regs;
    move<Cmov::z, eax, esi>(m);  // keeping a partial destination does not consume it
    CHECK(same(m.regs, before));
    refused(m, Stop::undefined_flag, [&] { move<Cmov::c, eax, esi>(m); });
    refused(m, Stop::undefined_gpr, [&] { move<Cmov::z, eax, edx>(m); });
    refused(m, Stop::undefined_gpr, [&] { move<Cmov::nz, eax, edx>(m); });
    move<Cmov::nz, eax, esi>(m);
    CHECK(Step(m, pc, 1).reg(eax, 4) == 0x80402010);
    CHECK(m.regs.gpr_known == (before.gpr_known | 0xfu));
}

void opaque_registers() {
    auto m = fresh();
    constexpr ImportDefinition def{0x1100, 0x1140, 0x3000, ebx};
    Step seed(m, pc, 1);
    seed.set_flag(zf, 1);
    seed.put(esi, 4, 0x89abcdef);
    seed.retire();
    Step(m, def.load_pc, 6).retire_import(def);
    const auto before = m.regs;
    move<Cmov::nz, ebx, esi>(m);
    refused(m, Stop::unsupported, [&] { move<Cmov::nz, esi, ebx>(m); });
    refused(m, Stop::unsupported, [&] { move<Cmov::z, esi, ebx>(m); });
    CHECK(same(m.regs, before) && Step(m, pc, 1).holds_import(def));

    Step replace(m, pc, 3);
    cmov_reg<Cmov::z, ebx, esi>(replace);
    CHECK(!replace.holds_import(def) && replace.reg(ebx, 4) == 0x89abcdef);
    CHECK(Step(m, pc, 1).holds_import(def));
    replace.retire();
    CHECK(!m.opaque_owner() && Step(m, pc, 1).reg(ebx, 4) == 0x89abcdef);
}

void memory_source() {
    constexpr u32 ea = page + 3;
    constexpr std::array<u8, 3> prefix{0x78, 0x56, 0x34};
    for (const bool take : {false, true}) {
        auto m = fresh();
        CHECK(m.ram.map_page(setup, page, GuestMemory::Rights::read_write) == Status::ok);
        CHECK(m.ram.store_partial(setup, ea, prefix, 4) == Status::ok);
        const auto read = [&] {
            Step s(m, pc, 5);
            cmov_mem_z<eax>(s, ea);
            s.retire();
        };
        Step seed(m, pc, 1);
        seed.invalidate_volatile();
        seed.put(eax, 2, 0x1234);
        seed.set_flag(zf, take);
        seed.retire();
        // An inaccessible fourth byte faults even if ZF is clear.
        refused(m, Stop::memory, read, GuestMemory::uninitialized);
        const auto fault = m.ram.last_fault();
        CHECK(fault && fault->access == GuestMemory::Access::load && fault->address == ea);
        CHECK(fault->size == 4 && fault->failed_at == ea + 3 && fault->site.va == pc);
        CHECK(m.ram.store(setup, ea, u32{0xfedcba98}) == Status::ok);
        const auto before = m.regs;
        const auto budget = m.remaining;
        read();
        CHECK(m.remaining == budget - 1);
        if (take) CHECK(Step(m, pc, 1).reg(eax, 4) == 0xfedcba98);
        else CHECK(same(m.regs, before));
        u32 value{};
        CHECK(m.ram.load(setup, ea, value) == Status::ok && value == 0xfedcba98);
    }

    auto m = fresh();
    const auto direct = [&] {
        Step s(m, pc, 7);
        cmov_mem_z<ebx>(s, ea);
        s.retire();
    };
    // With no ZF definition, memory is still accessed first.
    refused(m, Stop::memory, direct, GuestMemory::unmapped);
    CHECK(m.ram.map_page(setup, page, GuestMemory::Rights::read) == Status::ok);
    refused(m, Stop::undefined_flag, direct);
}
} // namespace

int main() {
    truth_table<Cmov::c>(0xaaaa, 0x1);
    truth_table<Cmov::z>(0xcccc, 0x2);
    truth_table<Cmov::nz>(0x3333, 0x2);
    truth_table<Cmov::a>(0x1111, 0x3);
    truth_table<Cmov::l>(0x0ff0, 0xc);
    truth_table<Cmov::ge>(0xf00f, 0xc);
    truth_table<Cmov::le>(0xcffc, 0xe);
    truth_table<Cmov::g>(0x3003, 0xe);
    partial_registers();
    opaque_registers();
    memory_source();
}
