#include "carry_ops.hpp"

#include <array>
#include <cstdio>
#include <optional>
#include <span>

using namespace pcode;
using namespace pcode::integer;
using whole::Carry;
using whole::carry_mem;
using whole::carry_reg;
using whole::carry_result;
using whole::CarryResult;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed check on line %d\n", __LINE__); return 1; } } while (0)

namespace {

using Rights = GuestMemory::Rights;
using Access = GuestMemory::Access;

constexpr u32 pc = 0x1000, page = 0x10000;
constexpr unsigned eax = 0, ax = 0, al = 0, ah = 1, ecx = 4, edx = 8, dl = 8, ebx = 12, edi = 28;
constexpr unsigned cf = 0x200, pf = 0x202, af = 0x204, zf = 0x206, sf = 0x207, df = 0x20a, of = 0x20b;
constexpr std::array<unsigned, 6> status{cf, pf, af, zf, sf, of};
constexpr Site setup{pc, 2, Site::whole_instruction};

constexpr bool same(const CarryResult& a, const CarryResult& b) {
    return a.value == b.value && a.cf == b.cf && a.pf == b.pf && a.af == b.af && a.zf == b.zf && a.sf == b.sf &&
           a.of == b.of;
}

// A ripple adder. Subtraction adds the complement with both the carry in and the carries
// out inverted. It shares no formula with the implementation.
template<Carry op, unsigned size>
constexpr CarryResult ripple(Word a, Word b, bool carry_in) {
    constexpr bool subtracting = op == Carry::subtract;
    CarryResult out{0, false, true, false, true, false, false};
    bool carry = carry_in != subtracting;
    for (unsigned i = 0; i < 8 * size; ++i) {
        const bool x = ((a >> i) & 1) != 0;
        const bool y = (((b >> i) & 1) != 0) != subtracting;
        const bool bit = (x != y) != carry;
        const bool next = x == y ? x : carry;
        if (bit) {
            out.value |= Word{1} << i;
            out.zf = false;
            if (i < 8) out.pf = !out.pf;
        }
        if (i == 3) out.af = next != subtracting;
        out.sf = bit;
        out.of = next != carry;
        carry = next;
    }
    out.cf = carry != subtracting;
    return out;
}

// value, CF, PF, AF, ZF, SF, OF; worked out by hand.
static_assert(same(carry_result<Carry::subtract, 4>(0x12345678, 0x12345678, true), {0xffffffff, true, true, true, false, true, false}));
static_assert(same(carry_result<Carry::subtract, 4>(0x12345678, 0x12345678, false), {0, false, true, false, true, false, false}));
static_assert(same(carry_result<Carry::add, 4>(0xffffffff, 0, true), {0, true, true, true, true, false, false}));
// The source plus the carry overflows the operand by itself, yet the carry out survives.
static_assert(same(carry_result<Carry::add, 4>(5, 0xffffffff, true), {5, true, true, true, false, false, false}));
static_assert(same(carry_result<Carry::subtract, 4>(5, 0xffffffff, true), {5, true, true, true, false, false, false}));
// The carry alone produces the signed overflow, and cancels it.
static_assert(same(carry_result<Carry::add, 4>(0x7fffffff, 0, true), {0x80000000, false, true, true, false, true, true}));
static_assert(same(carry_result<Carry::subtract, 4>(0x80000000, 0, true), {0x7fffffff, false, true, true, false, false, true}));
static_assert(same(carry_result<Carry::add, 4>(0x80000000, 0xffffffff, true), {0x80000000, true, true, true, false, true, false}));
static_assert(same(carry_result<Carry::subtract, 4>(0x7fffffff, 0xffffffff, true), {0x7fffffff, true, true, true, false, false, false}));
// Parity covers the low byte only; bits above the operand do not take part.
static_assert(same(carry_result<Carry::add, 2>(0xabcd0100, 0x12340000, true), {0x0101, false, false, false, false, false, false}));
static_assert(same(carry_result<Carry::subtract, 1>(0xffffff00, 0xffffffff, false), {1, true, false, true, false, false, false}));

struct Fixture {
    Machine m{std::span<const CallEdge>{}, 0x1000, 0x2000, 0x3000, 0x5000, 100};

    void put(unsigned reg, u32 value) {
        for (unsigned i = 0; i < 4; ++i) m.regs.gpr[reg + i] = u8(value >> (8 * i));
    }
    u32 get(unsigned reg) const {
        u32 value = 0;
        for (unsigned i = 0; i < 4; ++i) value |= u32{m.regs.gpr[reg + i]} << (8 * i);
        return value;
    }
    void flag(unsigned off, bool value) {
        m.regs.known.define(off);
        m.regs.flags[off - flags_base] = value ? 1 : 0;
    }
    bool map(u32 base, Rights rights = Rights::read_write, std::span<const u8> initial = {}) {
        return m.ram.map_page(setup, base, rights, initial) == Status::ok;
    }
    bool word(u32 where, u32 value) { return m.ram.store(setup, where, value) == Status::ok; }
    bool holds(u32 where, u32 value) {
        u32 seen = 0;
        return m.ram.load(setup, where, seen) == Status::ok && seen == value;
    }
    // Every status flag is defined with the expected value; no other flag changed.
    bool flags(const CarryResult& want, const Registers& before) const {
        const std::array<bool, 6> values{want.cf, want.pf, want.af, want.zf, want.sf, want.of};
        for (unsigned i = 0; i < status.size(); ++i)
            if (!m.regs.known.defined(status[i]) || m.regs.flags[status[i] - flags_base] != (values[i] ? 1 : 0)) return false;
        for (unsigned off = flags_base; off < flags_end; ++off) {
            bool changes = false;
            for (const unsigned s : status) changes = changes || s == off;
            if (!changes && (before.known.defined(off) != m.regs.known.defined(off) ||
                             before.flags[off - flags_base] != m.regs.flags[off - flags_base])) return false;
        }
        return true;
    }
    // One instruction: body, then retirement, which costs exactly one budget unit.
    template<class Body>
    bool runs(Body body, const CarryResult& want) {
        const auto before = m.regs;
        const auto budget = m.remaining;
        Step s(m, pc, 2);
        body(s);
        s.retire();
        return m.remaining + 1 == budget && flags(want, before);
    }
    // The expected refusal leaves registers, flags, validity and budget alone.
    template<class Body>
    std::optional<Fault> refused(Body body) {
        const auto before = m.regs;
        const auto budget = m.remaining;
        try {
            Step s(m, pc, 2);
            body(s);
            s.retire();
        } catch (const Fault& fault) {
            if (before.gpr != m.regs.gpr || before.flags != m.regs.flags || budget != m.remaining || fault.pc != pc) return {};
            for (unsigned off = flags_base; off < flags_end; ++off)
                if (before.known.defined(off) != m.regs.known.defined(off)) return {};
            return fault;
        }
        return {};
    }
    template<class Body>
    bool memory_refused(Body body, Status why, Access access, u32 address) {
        const auto fault = refused(body);
        const auto seen = m.ram.last_fault();
        return fault && fault->reason == Stop::memory && fault->memory == why && seen && seen->status == why &&
               seen->access == access && seen->address == address;
    }
};

template<Carry op>
int every_byte() {
    for (unsigned a = 0; a < 256; ++a)
        for (unsigned b = 0; b < 256; ++b)
            for (const bool in : {false, true}) CHECK(same(carry_result<op, 1>(a, b, in), ripple<op, 1>(a, b, in)));
    return 0;
}

template<Carry op, unsigned size>
int wide_edges() {
    constexpr std::array<Word, 18> edges{0, 1, 7, 8, 0xf, 0x10, 0x7f, 0x80, 0xff, 0x100, 0x7fff, 0x8000, 0xffff, 0x10000,
                                         0x7fffffff, 0x80000000, 0xfffffff0, 0xffffffff};
    for (const Word a : edges)
        for (const Word b : edges)
            for (const bool in : {false, true}) CHECK(same(carry_result<op, size>(a, b, in), ripple<op, size>(a, b, in)));
    return 0;
}

// NEG EAX; SBB EAX,EAX; NEG EAX turns any nonzero value into one. The middle step is under
// test: the old register value does not matter, the incoming CF does.
int spread_borrow() {
    for (const u32 old : {0u, 1u, 0x80000000u, 0xffffffffu}) {
        for (const bool in : {false, true}) {
            Fixture f;
            f.put(eax, old);
            f.put(ecx, 0x11223344);
            f.flag(cf, in);
            f.flag(df, true);
            CHECK(f.runs([](Step& s) { carry_reg<Carry::subtract, 4>(s, eax, s.reg(eax, 4)); },
                         ripple<Carry::subtract, 4>(old, old, in)));
            CHECK(f.get(eax) == (in ? 0xffffffffu : 0u) && f.get(ecx) == 0x11223344);
        }
    }
    return 0;
}

// The low halves publish CF, the high halves consume it: 64-bit addition and subtraction.
int long_pair() {
    Fixture f;
    f.put(eax, 0xffffffff);
    f.put(edx, 0x00000001);
    f.flag(cf, false);
    CHECK(f.runs([](Step& s) { carry_reg<Carry::add, 4>(s, eax, 1); }, {0, true, true, true, true, false, false}));
    CHECK(f.runs([](Step& s) { carry_reg<Carry::add, 4>(s, edx, 0); }, {2, false, false, false, false, false, false}));
    CHECK(f.get(eax) == 0 && f.get(edx) == 2);
    f.flag(cf, false);
    CHECK(f.runs([](Step& s) { carry_reg<Carry::subtract, 4>(s, eax, 1); }, {0xffffffff, true, true, true, false, true, false}));
    CHECK(f.runs([](Step& s) { carry_reg<Carry::subtract, 4>(s, edx, 0); }, {1, false, false, false, false, false, false}));
    CHECK(f.get(eax) == 0xffffffff && f.get(edx) == 1);
    return 0;
}

int registers() {
    Fixture f;
    f.put(eax, 0x1234ff01);
    f.flag(cf, true);
    // ADC AH,AL and ADC AL,AH: neighbouring bytes of one register.
    CHECK(f.runs([](Step& s) { carry_reg<Carry::add, 1>(s, ah, s.reg(al, 1)); }, {1, true, false, true, false, false, false}));
    CHECK(f.get(eax) == 0x12340101);
    CHECK(f.runs([](Step& s) { carry_reg<Carry::add, 1>(s, al, s.reg(ah, 1)); }, {3, false, true, false, false, false, false}));
    CHECK(f.get(eax) == 0x12340103);
    f.put(edx, 0xaabbccdd);
    f.flag(cf, true);
    CHECK(f.runs([](Step& s) { carry_reg<Carry::subtract, 1>(s, dl, s.reg(dl, 1)); }, {0xff, true, true, true, false, true, false}));
    CHECK(f.get(edx) == 0xaabbccff);
    CHECK(f.runs([](Step& s) { carry_reg<Carry::subtract, 2>(s, ax, s.reg(edx, 2)); },
                 ripple<Carry::subtract, 2>(0x0103, 0xccff, true)));
    CHECK(f.get(eax) == 0x12343403);
    // SBB EAX,-1 with the byte immediate extended to the operand width.
    f.put(eax, 0);
    f.flag(cf, false);
    CHECK(f.runs([](Step& s) { carry_reg<Carry::subtract, 4>(s, eax, sext(0xff, 8, 32)); }, {1, true, false, true, false, false, false}));
    CHECK(f.get(eax) == 1);
    f.flag(cf, true);
    f.put(eax, 0);
    CHECK(f.runs([](Step& s) { carry_reg<Carry::subtract, 4>(s, eax, sext(0xff, 8, 32)); }, {0, true, true, true, true, false, false}));
    CHECK(f.get(eax) == 0);
    return 0;
}

int memory() {
    Fixture f;
    CHECK(f.map(page) && f.map(page + 0x1000));
    // ADC EDI,[EDI]: the address is taken before the destination changes.
    CHECK(f.word(page, 0x10));
    f.put(edi, page);
    f.flag(cf, true);
    CHECK(f.runs([](Step& s) { carry_reg<Carry::add, 4>(s, edi, s.load(s.reg(edi, 4), 4)); },
                 {page + 0x11, false, true, false, false, false, false}));
    CHECK(f.get(edi) == page + 0x11 && f.holds(page, 0x10));

    // ADC [EAX],AL: AL is also the low byte of the address; only one byte of RAM changes.
    CHECK(f.word(page + 0x40, 0x778899f0));
    f.put(eax, page + 0x40);
    f.flag(cf, true);
    CHECK(f.runs([](Step& s) { carry_mem<Carry::add, 1>(s, s.reg(eax, 4), s.reg(al, 1)); },
                 {0x31, true, false, false, false, false, false}));
    CHECK(f.holds(page + 0x40, 0x77889931) && f.get(eax) == page + 0x40);

    // Across two pages, both directions of transfer.
    const u32 split = page + 0xffe;
    CHECK(f.word(split, 0xffffffff));
    f.put(ebx, 0);
    f.flag(cf, true);
    CHECK(f.runs([](Step& s) { carry_mem<Carry::add, 4>(s, page + 0xffe, s.reg(ebx, 4)); }, {0, true, true, true, true, false, false}));
    CHECK(f.holds(split, 0));
    CHECK(f.runs([](Step& s) { carry_mem<Carry::subtract, 4>(s, page + 0xffe, s.reg(ebx, 4)); },
                 {0xffffffff, true, true, true, false, true, false}));
    CHECK(f.holds(split, 0xffffffff));
    return 0;
}

int unknown_carry() {
    Fixture f;
    CHECK(f.map(page) && f.word(page, 0x55));
    f.put(eax, 7);
    for (const unsigned off : status) f.flag(off, true);
    f.m.regs.known.invalidate(cf);  // the byte still holds a one; it is not evidence
    const auto unknown = [&](auto body) {
        const auto fault = f.refused(body);
        return fault && fault->reason == Stop::undefined_flag;
    };
    CHECK(unknown([](Step& s) { carry_reg<Carry::subtract, 4>(s, eax, s.reg(eax, 4)); }));
    CHECK(unknown([](Step& s) { carry_reg<Carry::add, 4>(s, eax, 0); }));
    CHECK(unknown([](Step& s) { carry_mem<Carry::add, 4>(s, page, 0); }));
    CHECK(unknown([](Step& s) { carry_mem<Carry::subtract, 1>(s, page, 0); }));
    CHECK(f.holds(page, 0x55));

    // CF is the only input flag. All the others may be unknown and become known.
    Fixture g;
    g.flag(cf, false);
    CHECK(g.runs([](Step& s) { carry_reg<Carry::add, 4>(s, eax, 0); }, {0, false, true, false, true, false, false}));
    return 0;
}

int refused_memory() {
    constexpr std::array<u8, 4> initial{0xff, 0xff, 0xff, 0xff};
    const auto update = [](u32 where) { return [where](Step& s) { carry_mem<Carry::add, 4>(s, where, 0); }; };
    Fixture f;
    f.flag(cf, true);
    CHECK(f.memory_refused(update(page), GuestMemory::unmapped, Access::load, page));
    CHECK(f.memory_refused([](Step& s) { carry_reg<Carry::subtract, 4>(s, eax, s.load(page, 4)); },
                           GuestMemory::unmapped, Access::load, page));
    // The sum and its flags are ready when the store is refused; none of it may appear.
    CHECK(f.map(page, Rights::read, initial));
    CHECK(f.memory_refused(update(page), GuestMemory::denied, Access::store, page) && f.holds(page, 0xffffffff));
    // An update also reads its destination.
    CHECK(f.map(page + 0x4000, Rights::write));
    CHECK(f.memory_refused(update(page + 0x4000), GuestMemory::denied, Access::load, page + 0x4000));
    // The second page is read-only: the first two bytes must not change.
    CHECK(f.map(page + 0x7000) && f.map(page + 0x8000, Rights::read, initial));
    CHECK(f.m.ram.store(setup, page + 0x7ffe, u16{0xffff}) == Status::ok);
    CHECK(f.memory_refused(update(page + 0x7ffe), GuestMemory::denied, Access::store, page + 0x7ffe));
    CHECK(f.holds(page + 0x7ffe, 0xffffffff));
    // An operand does not continue at address zero.
    CHECK(f.map(0xfffff000) && f.map(0));
    CHECK(f.memory_refused(update(0xfffffffe), GuestMemory::wrap, Access::load, 0xfffffffe));
    return 0;
}

int other_refusals() {
    // EBX holds an imported function's identity, not a number, even for SBB EBX,EBX.
    constexpr ImportDefinition grant{0x1000, 0x1100, 0x2000, ebx};
    Fixture f;
    Step(f.m, grant.load_pc, 6).retire_import(grant);
    f.flag(cf, false);
    auto fault = f.refused([](Step& s) { carry_reg<Carry::subtract, 4>(s, ebx, s.reg(ebx, 4)); });
    CHECK(fault && fault->reason == Stop::unsupported && f.m.opaque_owner() == grant.owner);
    fault = f.refused([](Step& s) { carry_reg<Carry::add, 4>(s, ebx, 0); });
    CHECK(fault && fault->reason == Stop::unsupported && f.m.opaque_owner() == grant.owner);

    f.m.remaining = 0;
    fault = f.refused([](Step& s) { carry_reg<Carry::add, 4>(s, eax, 0); });
    CHECK(fault && fault->reason == Stop::exhausted);
    return 0;
}

}  // namespace

int main() {
    using Test = int (*)();
    constexpr std::array<Test, 13> tests{every_byte<Carry::add>, every_byte<Carry::subtract>, wide_edges<Carry::add, 2>,
                                         wide_edges<Carry::subtract, 2>, wide_edges<Carry::add, 4>,
                                         wide_edges<Carry::subtract, 4>, spread_borrow, long_pair, registers, memory,
                                         unknown_carry, refused_memory, other_refusals};
    for (const Test test : tests)
        if (test() != 0) return 1;
    return 0;
}
