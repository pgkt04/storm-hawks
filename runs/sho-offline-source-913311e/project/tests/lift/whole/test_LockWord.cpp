// Synthetic register files and private, single-owner RAM only.
#include "locked_word.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
using namespace pcode;
using namespace pcode::integer;
using Rights = GuestMemory::Rights;
using Access = GuestMemory::Access;
using whole::locked_add32;
using whole::locked_cmpxchg32;
using whole::locked_xadd32;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "LockWord:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr unsigned eax = 0, ecx = 4, edx = 8, ebx = 12;
constexpr u32 pc = 0x1210, page = 0x6000, target = page + 0x40;
constexpr Site setup{0, 0, Site::whole_instruction};
constexpr ImportDefinition tag{0x1100, 0x1120, 0x3000, ebx};
constexpr unsigned cf = 1, pf = 4, af = 16, zf = 64, sf = 128, of = 2048;
enum class Op { add, xadd, cmp };

template<unsigned src>
concept Exchange = requires(Step& s) { locked_xadd32<src>(s, pc, target); };
template<unsigned src>
concept Compare = requires(Step& s) { locked_cmpxchg32<src>(s, pc, target); };
static_assert(Exchange<28> && !Exchange<1> && !Exchange<32>);
static_assert(Compare<28> && !Compare<2> && !Compare<32>);

Machine fresh(u32 accumulator, u32 replacement) {
    Machine m({}, 0x1000, 0x2000, 0x8000, 0xa000, 8);
    Step seed(m, pc, 1);
    seed.put(eax, 4, accumulator);
    seed.put(ecx, 4, target - 12);
    seed.put(edx, 4, replacement);
    seed.set_flag(0x20a, 1); // known DF, unknown IF
    seed.retire();
    Step(m, tag.load_pc, 6).retire_import(tag);
    m.regs.gpr_known &= ~(u32{1} << 30);
    m.callers[0] = 0x1100;
    return m;
}

void map(Machine& m, Rights rights = Rights::read_write, u32 base = page) {
    CHECK(m.ram.map_page(setup, base, rights) == Status::ok);
}

u32 read32(Machine& m, u32 address = target) {
    u32 value{};
    CHECK(m.ram.load(setup, address, value) == Status::ok);
    return value;
}

bool same(const Registers& a, const Registers& b) {
    if (a.gpr != b.gpr || a.gpr_known != b.gpr_known || a.flags != b.flags) return false;
    for (unsigned f = flags_base; f < flags_end; ++f)
        if (a.known.defined(f) != b.known.defined(f)) return false;
    return true;
}

void issue(Step& s, Op op, Word immediate = 0x21) {
    const auto ea = u32(s.reg(ecx, 4) + 12);
    switch (op) {
    case Op::add: locked_add32(s, pc, ea, immediate); break;
    case Op::xadd: locked_xadd32<eax>(s, pc, ea); break;
    case Op::cmp: locked_cmpxchg32<edx>(s, pc, ea); break;
    }
}

void outcomes() {
    struct Case {
        Op op;
        u32 old, accumulator, operand, memory, result_eax;
        unsigned flags;
    };
    // Hand-specified EFLAGS masks: parity of the low byte only, bit-4
    // carry/borrow independent of the full carry, EAX minus old on compare.
    constexpr Case cases[]{
        {Op::add, 0x7fffffff, 7, 1, 0x80000000, 7, pf | af | sf | of},
        {Op::add, 0xffffffff, 9, 1, 0, 9, cf | pf | af | zf},
        {Op::add, 0x100, 3, 0xffffffff, 0xff, 3, cf | pf},
        {Op::add, 0x100, 3, 1, 0x101, 3, 0},
        {Op::xadd, 0x80000000, 0x80000001, 3, 1, 0x80000000, cf | of},
        {Op::xadd, 0x12f9, 0xff07, 5, 0x11200, 0x12f9, pf | af},
        {Op::xadd, 0x80000010, 0x7ffffff0, 6, 0, 0x80000010, cf | pf | zf},
        {Op::cmp, 0x81112233, 0x81112233, 0xdecafbad, 0xdecafbad, 0x81112233, pf | zf},
        {Op::cmp, 1, 0x80000000, 6, 1, 1, pf | af | of},
        {Op::cmp, 0x80000000, 1, 6, 0x80000000, 0x80000000, cf | sf | of},
        {Op::cmp, 0x11, 0, 6, 0x11, 0x11, cf | af | sf},
    };
    for (const auto& v : cases) for (bool prior_known : {false, true}) {
        auto m = fresh(v.accumulator, v.operand);
        map(m);
        CHECK(m.ram.store(setup, target - 4, u32{0x76543210}) == Status::ok);
        CHECK(m.ram.store(setup, target, v.old) == Status::ok);
        CHECK(m.ram.store(setup, target + 4, u32{0x89abcdef}) == Status::ok);
        if (v.op == Op::add) m.regs.gpr_known &= ~u32{0xf}; // not an input
        for (unsigned f : {0x200u, 0x202u, 0x204u, 0x206u, 0x207u, 0x20bu}) {
            m.regs.flags[f - flags_base] = 1;
            if (prior_known) m.regs.known.define(f);
        }
        const auto before = m.regs;
        const auto budget = m.remaining;
        const auto calls = m.policy.remaining();
        Step s(m, pc, 5);
        issue(s, v.op, v.operand);
        CHECK(same(m.regs, before) && m.remaining == budget && read32(m) == v.old);
        CHECK(s.load(target, 4) == v.memory);
        s.retire();
        auto expected = before;
        for (unsigned i = 0; i < 4; ++i) expected.gpr[eax + i] = u8(v.result_eax >> (i * 8));
        for (unsigned bit : {0u, 2u, 4u, 6u, 7u, 11u}) {
            expected.known.define(flags_base + bit);
            expected.flags[bit] = u8((v.flags >> bit) & 1u);
        }
        CHECK(same(m.regs, expected) && m.remaining == budget - 1 && read32(m) == v.memory);
        CHECK(read32(m, target - 4) == 0x76543210 && read32(m, target + 4) == 0x89abcdef);
        CHECK(Step(m, pc, 1).holds_import(tag) && !m.ram.last_fault());
        CHECK(m.policy.depth() == 0 && m.policy.remaining() == calls && m.callers[0] == 0x1100);
    }
}

template<class F>
void refused(Machine& m, Stop reason, F action, Status status = Status::ok) {
    const auto before = m.regs;
    const auto budget = m.remaining;
    const auto calls = m.policy.remaining();
    try {
        Step s(m, pc, 5);
        action(s);
        s.retire();
    } catch (const Fault& f) {
        CHECK(f.pc == pc && f.reason == reason && f.memory == status);
        CHECK(same(m.regs, before) && m.remaining == budget && m.opaque_owner() == tag.owner);
        CHECK(m.policy.depth() == 0 && m.policy.remaining() == calls && m.callers[0] == 0x1100);
        return;
    }
    CHECK(false);
}

void memory_fault(const Machine& m, Access access, Status status, u32 failed_at = target) {
    const auto f = m.ram.last_fault();
    CHECK(f && f->status == status && f->access == access);
    CHECK(f->site.va == pc && f->site.length == 5 && f->site.op == Site::whole_instruction);
    CHECK(f->address == target && f->size == 4 && f->failed_at == failed_at);
}

void permissions() {
    for (auto op : {Op::add, Op::xadd, Op::cmp}) {
        const auto run = [op](Step& s) { issue(s, op); };
        // Both compare outcomes must reach write permission validation. The
        // second comparator differs only in bit 31 from the read-only zero.
        for (u32 accumulator : {0u, 0x80000000u}) {
            auto ro = fresh(accumulator, 0x55);
            map(ro, Rights::read);
            refused(ro, Stop::memory, run, GuestMemory::denied);
            memory_fault(ro, Access::store, GuestMemory::denied);
            CHECK(read32(ro) == 0 && Step(ro, pc, 1).holds_import(tag));
        }
        auto wo = fresh(1, 0x55);
        map(wo, Rights::write);
        refused(wo, Stop::memory, run, GuestMemory::denied);
        memory_fault(wo, Access::load, GuestMemory::denied);

        auto m = fresh(1, 0x55);
        refused(m, Stop::memory, run, GuestMemory::unmapped);
        memory_fault(m, Access::load, GuestMemory::unmapped);
        map(m);
        constexpr std::array<u8, 3> prefix{1, 0, 0};
        CHECK(m.ram.store_partial(setup, target, prefix, 4) == Status::ok);
        refused(m, Stop::memory, run, GuestMemory::uninitialized);
        memory_fault(m, Access::load, GuestMemory::uninitialized, target + 3);
        u32 word{};
        CHECK(m.ram.load(setup, target, word) == GuestMemory::uninitialized);
        m.remaining = 0;
        refused(m, Stop::exhausted, run);
    }
}

void inputs() {
    for (unsigned byte = 0; byte < 4; ++byte) {
        auto m = fresh(0, 0x22);
        map(m);
        const auto known = m.regs.gpr_known;
        for (auto op : {Op::add, Op::xadd, Op::cmp}) {
            m.regs.gpr_known = known & ~(u32{1} << (ecx + byte));
            refused(m, Stop::undefined_gpr, [op](Step& s) { issue(s, op); });
            if (op != Op::add) {
                m.regs.gpr_known = known & ~(u32{1} << (eax + byte));
                refused(m, Stop::undefined_gpr, [op](Step& s) { issue(s, op); });
            }
        }
        m.regs.gpr_known = known & ~(u32{1} << (edx + byte));
        refused(m, Stop::undefined_gpr, [](Step& s) { issue(s, Op::cmp); });
        CHECK(read32(m) == 0);
        // Mismatch does not consume, overwrite or repair the replacement.
        CHECK(m.ram.store(setup, target, u32{3}) == Status::ok);
        const auto partial = m.regs.gpr_known;
        Step s(m, pc, 5);
        issue(s, Op::cmp);
        s.retire();
        CHECK(Step(m, pc, 1).reg(eax, 4) == 3 && m.regs.gpr_known == partial && read32(m) == 3);
    }
    auto m = fresh(0, 0x44);
    map(m);
    for (u8 backing : {u8{0}, u8{0x7f}}) {
        m.regs.gpr[ebx] = backing; // A stale backing byte cannot make a tag numeric.
        refused(m, Stop::unsupported, [](Step& s) { locked_xadd32<ebx>(s, pc, target); });
        refused(m, Stop::unsupported, [](Step& s) { locked_cmpxchg32<ebx>(s, pc, target); });
        refused(m, Stop::unsupported, [](Step& s) { locked_add32(s, pc, s.reg(ebx, 4), 1); });
        CHECK(Step(m, pc, 1).holds_import(tag) == (backing == 0));
        CHECK(read32(m) == 0 && !m.ram.last_fault());
    }
}

void boundaries() {
    auto m = fresh(0xfffffffc, 7);
    map(m);
    for (unsigned displacement : {1u, 2u, 3u}) {
        refused(m, Stop::memory, [=](Step& s) { locked_add32(s, pc, target + displacement, 1); },
                GuestMemory::bad_alignment);
    }
    constexpr Word high = Word{1} << 32;
    refused(m, Stop::memory, [](Step& s) { locked_xadd32<eax>(s, pc, high + target); }, GuestMemory::wrap);
    refused(m, Stop::unsupported, [](Step& s) { locked_add32(s, pc, target, high + 1); });
    CHECK(read32(m) == 0 && !m.ram.last_fault());
    map(m, Rights::read_write, 0);
    map(m, Rights::read_write, 0xfffff000);
    Step wrap(m, pc, 5);
    locked_add32(wrap, pc, u32(wrap.reg(eax, 4) + 4), 3);
    wrap.retire();
    CHECK(read32(m, 0) == 3);
    // EA and source alias at the last legal dword. The store still uses the
    // captured address even though the source register now receives zero.
    Step alias(m, pc, 5);
    locked_xadd32<eax>(alias, pc, alias.reg(eax, 4));
    alias.retire();
    CHECK(read32(m, 0xfffffffc) == 0xfffffffc && Step(m, pc, 1).reg(eax, 4) == 0);
    CHECK(read32(m, 0) == 3);
}
} // namespace

int main() {
    outcomes();
    permissions();
    inputs();
    boundaries();
}
