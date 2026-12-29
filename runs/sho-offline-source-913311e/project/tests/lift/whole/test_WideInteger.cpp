// Synthetic arithmetic fixtures only; no client records or bytes.
#include "wide_integer.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
using whole::Wide;

constexpr unsigned eax = 0, ecx = 4, edx = 8, ebx = 12;
constexpr unsigned cf = 0x200, pf = 0x202, af = 0x204, zf = 0x206, sf = 0x207, df = 0x20a, of = 0x20b;
constexpr std::array arithmetic{cf, pf, af, zf, sf, of};
constexpr u32 pc = 0x1500;

[[noreturn]] void fail(int line) {
    std::fprintf(stderr, "test_WideInteger.cpp:%d failed\n", line);
    std::exit(1);
}
#define CHECK(x) do { if (!(x)) fail(__LINE__); } while (false)

Machine seeded(Word pair, u32 operand) {
    Machine m({}, 0x1000, 0x2000, 0x8000, 0x9000, 4);
    Step s(m, 0x1400, 1);
    s.put(eax, 4, pair);
    s.put(edx, 4, pair >> 32);
    s.put(ecx, 4, operand);
    s.put(ebx, 4, 0x89abcdef);
    for (auto f : arithmetic) s.set_flag(f, 1);
    s.set_flag(df, 1);
    s.retire();
    return m;
}

bool unchanged(const Registers& a, const Registers& b) {
    if (a.gpr != b.gpr || a.gpr_known != b.gpr_known || a.flags != b.flags) return false;
    for (unsigned f = flags_base; f < flags_end; ++f)
        if (a.known.defined(f) != b.known.defined(f)) return false;
    return true;
}

template<class F>
void refused(Machine& m, Stop reason, F action, Status memory = Status::ok) {
    const auto before = m.regs;
    const auto left = m.remaining;
    try {
        action();
    } catch (const Fault& fault) {
        CHECK(fault.reason == reason && fault.pc == pc && fault.memory == memory);
        CHECK(unchanged(m.regs, before) && m.remaining == left);
        return;
    }
    fail(__LINE__);
}

template<Wide op>
void apply_reg(Machine& m, unsigned src = ecx) {
    const auto before = m.regs;
    const auto left = m.remaining;
    Step s(m, pc, 2);
    whole::wide_integer<op>(s, s.reg(src, 4), pc);
    CHECK(unchanged(m.regs, before) && m.remaining == left);
    s.retire();
    CHECK(m.remaining == left - 1);
}

template<Wide op>
void success(Word pair, u32 operand, u32 low, u32 high) {
    auto m = seeded(pair, operand);
    if constexpr (op == Wide::mul) {
        m.regs.gpr_known &= ~0xf00u;  // EDX isn't live-in here.
        if (high) for (auto f : arithmetic) m.regs.known.invalidate(f);
    }
    apply_reg<op>(m);
    const Step read(m, pc, 2);
    CHECK(m.regs.gpr_known == UINT32_MAX);
    CHECK(read.reg(eax, 4) == low && read.reg(edx, 4) == high);
    CHECK(read.reg(ecx, 4) == operand && read.reg(ebx, 4) == 0x89abcdef);
    CHECK(read.flag(df) == 1);
    for (auto f : arithmetic) {
        if (op == Wide::mul && (f == cf || f == of)) CHECK(read.flag(f) == (high != 0));
        else refused(m, Stop::undefined_flag, [&] { (void)read.flag(f); });
    }
}

template<Wide op>
void divide_error(Word pair, u32 divisor) {
    auto m = seeded(pair, divisor);
    refused(m, Stop::unsupported, [&] { apply_reg<op>(m); });
}

void arithmetic_cases() {
    success<Wide::mul>(0xffffffff, 0xffffffff, 1, 0xfffffffe);
    success<Wide::mul>(0xffff, 0x10001, 0xffffffff, 0);
    success<Wide::mul>(0, 0xffffffff, 0, 0);
    success<Wide::div>(0x100000004, 3, 0x55555556, 2);
    success<Wide::div>(0xfffffffeffffffff, 0xffffffff, 0xffffffff, 0xfffffffe);
    success<Wide::div>(1, 0x80000000, 0, 1);
    divide_error<Wide::div>(7, 0);
    divide_error<Wide::div>(0x700000000, 7);
    divide_error<Wide::div>(UINT64_MAX, 1);

    success<Wide::idiv>(17, 5, 3, 2);
    success<Wide::idiv>(17, -5u, -3u, 2);
    success<Wide::idiv>(-Word{17}, 5, -3u, -2u);
    success<Wide::idiv>(-Word{17}, -5u, 3, -2u);
    success<Wide::idiv>(-Word{0x7fffffff}, 0x80000000, 0, 0x80000001);
    success<Wide::idiv>(0xffffffff, 2, 0x7fffffff, 1);
    success<Wide::idiv>(-Word{0xffffffff}, -2u, 0x7fffffff, -1u);
    success<Wide::idiv>(0x100000001, -2u, 0x80000000, 1);
    success<Wide::idiv>(-Word{0x100000001}, 2, 0x80000000, -1u);
    success<Wide::idiv>(Word{1} << 62, 0x80000000, 0x80000000, 0);
    divide_error<Wide::idiv>(0, 0);
    divide_error<Wide::idiv>(Word{1} << 63, -1u);
    divide_error<Wide::idiv>(-Word{0x80000000}, -1u);
    divide_error<Wide::idiv>(-Word{0x80000001}, 1);
    divide_error<Wide::idiv>(0x80000000, 1);
    divide_error<Wide::idiv>(0x100000002, -2u);
}

template<Wide op>
void live_bytes() {
    for (unsigned byte = 0; byte < 12; ++byte) {
        auto m = seeded(0x100000007, 5);
        m.regs.gpr_known &= ~(u32{1} << byte);
        const auto src = op == Wide::mul && byte >= edx ? edx : ecx;
        refused(m, Stop::undefined_gpr, [&] { apply_reg<op>(m, src); });
    }
    auto tagged = seeded(3, 9);
    constexpr ImportDefinition tag{0x1100, 0x1200, 0x4000, ebx};
    Step(tagged, tag.load_pc, 6).retire_import(tag);
    refused(tagged, Stop::unsupported, [&] { apply_reg<op>(tagged, ebx); });
    CHECK(Step(tagged, pc, 2).holds_import(tag));
}

void sources() {
    auto m = seeded(0x280000000, 7);
    m.regs.gpr_known &= ~0xf0u;
    apply_reg<Wide::mul>(m, edx);  // the old high dword is the explicit multiplier
    Step seen(m, pc, 2);
    CHECK(seen.reg(edx, 4) == 1 && seen.reg(eax, 4) == 0);
    CHECK(seen.flag(cf) && seen.flag(of));
    CHECK(m.regs.gpr_known == (UINT32_MAX & ~0xf0u));

    constexpr std::array<u8, 4> bytes{3, 0, 0, 0};
    constexpr Site site{pc, 6, Site::whole_instruction};
    CHECK(m.ram.map_page(site, 0x3000, GuestMemory::Rights::read, bytes) == Status::ok);
    const auto divide_memory = [&](u32 addr) {
        Step s(m, pc, 6);
        whole::wide_integer<Wide::div>(s, s.load(addr, 4), pc);
        s.retire();
    };
    refused(m, Stop::memory, [&] { divide_memory(0x3ffd); }, GuestMemory::unmapped);
    divide_memory(0x3000);
    Step after(m, pc, 2);
    CHECK(after.reg(eax, 4) == 0x55555555 && after.reg(edx, 4) == 1);
    CHECK(m.remaining == 1 && m.regs.gpr_known == (UINT32_MAX & ~0xf0u));
}
}  // namespace

int main() {
    arithmetic_cases();
    live_bytes<Wide::mul>();
    live_bytes<Wide::div>();
    live_bytes<Wide::idiv>();
    sources();
    std::puts("WideInteger: ok");
}
