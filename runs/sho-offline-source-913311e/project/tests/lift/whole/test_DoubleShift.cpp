// Synthetic operands only. Build with the directory of double_shift.hpp on the include path.
#include "double_shift.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
using whole::DoubleShift;

constexpr unsigned cf = 0x200, pf = 0x202, af = 0x204, zf = 0x206, sf = 0x207, of = 0x20b;
constexpr std::array status{cf, pf, af, zf, sf, of};
constexpr unsigned eax = 0, ebx = 12, esi = 24;
constexpr u32 pc = 0x1000;

[[noreturn]] void fail(int line) {
    std::fprintf(stderr, "test_DoubleShift.cpp:%d failed\n", line);
    std::exit(1);
}
#define CHECK(x) do { if (!(x)) fail(__LINE__); } while (false)

// Hand-computed values; constant evaluation also rejects any undefined shift.
constexpr bool is(whole::DoubleShiftResult r, Word value, bool c, bool p, bool z, bool s, bool o) {
    return r.value == value && r.cf == c && r.pf == p && r.zf == z && r.sf == s && r.of == o;
}
static_assert(is(whole::double_shift_result<DoubleShift::left>(0x80000001, 0x80000000, 1), 3, 1, 1, 0, 0, 1));
static_assert(is(whole::double_shift_result<DoubleShift::left>(0x12345678, 0x9abcdef0, 8), 0x3456789a, 0, 1, 0, 0, 0));
static_assert(is(whole::double_shift_result<DoubleShift::left>(2, 0, 31), 0, 1, 1, 1, 0, 0));
static_assert(is(whole::double_shift_result<DoubleShift::right>(1, 1, 1), 0x80000000, 1, 1, 0, 1, 1));
static_assert(is(whole::double_shift_result<DoubleShift::right>(0x12345678, 0x9abcdef0, 8), 0xf0123456, 0, 1, 0, 1, 1));
static_assert(is(whole::double_shift_result<DoubleShift::right>(0x40000000, 0, 31), 0, 1, 1, 1, 0, 0));
// Unrelated high bits do not reach the result.
static_assert(is(whole::double_shift_result<DoubleShift::right>(0xffffffff00000000, 0xffffffff00000000, 4), 0, 0, 1, 1, 0, 0));

Machine machine(Word budget = 4) { return Machine({}, 0x1000, 0x2000, 0x8000, 0x9000, budget); }

void setup(Machine& m, unsigned off, u32 value) {
    for (unsigned i = 0; i < 4; ++i) m.regs.gpr[off + i] = u8(value >> (8 * i));
}

// known: whether every status flag starts defined. Values are kept either way.
void flags(Machine& m, bool known, u8 bit) {
    for (auto f : status) {
        m.regs.flags[f - flags_base] = bit;
        if (known) m.regs.known.define(f);
        else m.regs.known.invalidate(f);
    }
}

bool same(const Registers& a, const Registers& b) {
    if (a.gpr != b.gpr || a.flags != b.flags) return false;
    for (unsigned f = flags_base; f < flags_end; ++f) if (a.known.defined(f) != b.known.defined(f)) return false;
    return true;
}

template<DoubleShift op>
void run(Machine& m, unsigned dst, unsigned src, Word count) {
    Step s(m, pc, 4);
    whole::double_shift_reg<op>(s, dst, src, count);
    s.retire();
}

// Independent definition: move one bit at a time from src into dst.
template<DoubleShift op>
void nonzero(u32 a, u32 b, unsigned count, bool known, u8 old) {
    u32 value = a, feed = b;
    bool out = false;
    for (unsigned i = 0; i < count; ++i) {
        if (op == DoubleShift::left) {
            out = value >= 0x80000000u;
            value = value * 2 + (feed >= 0x80000000u ? 1 : 0);
            feed *= 2;
        } else {
            out = value % 2 != 0;
            value = value / 2 + (feed % 2 ? 0x80000000u : 0);
            feed /= 2;
        }
    }
    bool even = true;
    for (unsigned i = 0; i < 8; ++i) if (value & (1u << i)) even = !even;

    for (const bool alias : {false, true}) {
        if (alias && a != b) continue;
        for (const Word raw : {Word(count), Word(count + 32), Word(count + 224)}) {
            auto m = machine();
            setup(m, eax, a);
            setup(m, ebx, b);
            setup(m, esi, 0x5a5a5a5a);
            flags(m, known, old);
            auto expected = m.regs;
            for (unsigned i = 0; i < 4; ++i) expected.gpr[eax + i] = u8(value >> (8 * i));
            run<op>(m, eax, alias ? eax : ebx, raw);
            CHECK(m.regs.gpr == expected.gpr);
            const auto& k = m.regs.known;
            CHECK(k.defined(cf) && k.defined(pf) && k.defined(zf) && k.defined(sf));
            CHECK(!k.defined(af) && k.defined(of) == (count == 1));
            const auto bit = [&](unsigned f) { return m.regs.flags[f - flags_base] != 0; };
            CHECK(bit(cf) == out && bit(pf) == even && bit(zf) == (value == 0) && bit(sf) == (value >= 0x80000000u));
            if (count == 1) CHECK(bit(of) == ((a >= 0x80000000u) != (value >= 0x80000000u)));
            CHECK(m.remaining == 3 && !m.ram.last_fault());
        }
    }
}

template<DoubleShift op>
void zero() {
    for (const Word raw : {0, 32, 64, 224})
        for (const bool known : {false, true})
            for (const u8 old : {u8(0), u8(1)})
                for (const unsigned src : {eax, ebx}) {
                    auto m = machine();
                    setup(m, eax, 0x80000001);
                    setup(m, ebx, 0xffffffff);
                    flags(m, known, old);
                    const auto before = m.regs;
                    run<op>(m, eax, src, raw);
                    CHECK(same(m.regs, before) && m.remaining == 3);
                }
}

template<class F>
bool stops(Stop reason, F&& f) {
    try { f(); } catch (const Fault& fault) { return fault.reason == reason && fault.pc == pc; }
    return false;
}

template<DoubleShift op>
void refusals() {
    // Undefined results cannot be consumed later in the instruction stream.
    auto m = machine();
    setup(m, eax, 5);
    flags(m, true, 1);
    run<op>(m, eax, ebx, 2);
    CHECK(stops(Stop::undefined_flag, [&] { (void)Step(m, pc, 4).flag(of); }));
    CHECK(stops(Stop::undefined_flag, [&] { (void)Step(m, pc, 4).flag(af); }));

    // An abandoned Step publishes nothing.
    auto before = m.regs;
    {
        Step s(m, pc, 4);
        whole::double_shift_reg<op>(s, eax, ebx, 1);
    }
    CHECK(same(m.regs, before) && m.remaining == 3);

    // No access outside the register file, for either operand.
    CHECK(stops(Stop::unsupported, [&] { run<op>(m, eax, 29, 1); }));
    CHECK(stops(Stop::unsupported, [&] { run<op>(m, 32, eax, 1); }));
    CHECK(same(m.regs, before) && m.remaining == 3);

    // A failed store at retirement publishes neither the register nor the flags.
    CHECK(stops(Stop::memory, [&] {
        Step s(m, pc, 4);
        whole::double_shift_reg<op>(s, eax, ebx, 1);
        s.store(0x3000, 4, 7);
        s.retire();
    }));
    CHECK(same(m.regs, before) && m.remaining == 3);

    auto spent = machine(0);
    CHECK(stops(Stop::exhausted, [&] { run<op>(spent, eax, ebx, 1); }));

    // An import identity is not a number, as either operand and for any count.
    auto held = machine();
    setup(held, eax, 5);
    flags(held, true, 1);
    {
        Step s(held, 0x1100, 6);
        s.retire_import({0x1080, 0x1100, 0x4000, ebx});
    }
    before = held.regs;
    for (const Word count : {0, 1, 7}) {
        CHECK(stops(Stop::unsupported, [&] { run<op>(held, eax, ebx, count); }));
        CHECK(stops(Stop::unsupported, [&] { run<op>(held, ebx, eax, count); }));
    }
    CHECK(same(held.regs, before) && held.opaque_owner() == 0x1080 && held.remaining == 3);
}

template<DoubleShift op>
void all() {
    constexpr std::array<u32, 12> words{0, 1, 2, 0x7fffffff, 0x80000000, 0x80000001, 0xffffffff,
                                        0x55555555, 0xaaaaaaaa, 0x12345678, 0x9abcdef0, 0x00ff00ff};
    for (const auto a : words)
        for (const auto b : words)
            for (unsigned count = 1; count < 32; ++count) {
                nonzero<op>(a, b, count, false, 1);
                nonzero<op>(a, b, count, true, 0);
                nonzero<op>(a, b, count, true, 1);
            }
    zero<op>();
    refusals<op>();
}
} // namespace

int main() {
    all<DoubleShift::left>();
    all<DoubleShift::right>();
    std::puts("DoubleShift: ok");
}
