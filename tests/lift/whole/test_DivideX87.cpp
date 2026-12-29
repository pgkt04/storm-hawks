// Synthetic extended encodings only. No host FP, codecs or client data in the oracle.
#include "x87_unit.hpp"

#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using Word = std::uint64_t;
constexpr Word high = Word{1} << 63, full = ~Word{0};
constexpr Status ok = Status::ok, unsupported = fp_arith_detail::unsupported;
constexpr FpOp op = FpOp::divide;
constexpr Insn reg{0x1110, 2}, direct{0x1120, 6}, based{0x1130, 4};
constexpr u16 whole_op = Site::whole_instruction;
constexpr Site setup{0, 0, whole_op};
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); std::exit(EXIT_FAILURE); } } while (false)

constexpr F80 ext(u16 se, Word sig = high) {
    F80 v{};
    for (unsigned i = 0; i < 8; ++i) v.bytes[i] = static_cast<u8>(sig >> (8*i));
    v.bytes[8] = static_cast<u8>(se);
    v.bytes[9] = static_cast<u8>(se >> 8);
    return v;
}
constexpr F80 zero{}, neg_zero = ext(0x8000, 0), one = ext(0x3fff), minus_one = ext(0xbfff);
constexpr F80 three = ext(0x4000, 0xc000000000000000ull), minus_three = ext(0xc000, 0xc000000000000000ull);
struct Mode { u16 cw; unsigned bits; Word third; bool up; };
constexpr Mode modes[]{{0x007f, 24, 0xaaaaab0000000000ull, true},
                       {0x027f, 53, 0xaaaaaaaaaaaaa800ull, false},
                       {0x037f, 64, 0xaaaaaaaaaaaaaaabull, true}};

void value(unsigned p, F80 x, F80 y, F80 want, bool lost = false, bool up = false) {
    bool ix = !lost, inc = !up;
    CHECK(fp_calculate_rne(op, p, x, y, y, ix, inc) == ok);
    CHECK(y.bytes == want.bytes && ix == lost && inc == up);
}
void refuse(unsigned p, F80 x, F80 y, Status reason = unsupported) {
    for (bool flag : {false, true}) {
        F80 dst = minus_three;
        bool ix = flag, inc = !flag;
        CHECK(fp_calculate_rne(op, p, x, y, dst, ix, inc) == reason);
        CHECK(dst.bytes == minus_three.bytes && ix == flag && inc == !flag);
    }
}
void numbers() {
    for (auto m : modes) {
        const auto p = m.bits;
        for (bool a : {false, true}) for (bool b : {false, true}) {
            const auto y = b ? minus_three : three;
            value(p, a ? minus_one : one, y, ext(a != b ? 0xbffd : 0x3ffd, m.third), true, m.up);
            value(p, a ? neg_zero : zero, y, a != b ? neg_zero : zero);
            refuse(p, a ? minus_one : one, b ? neg_zero : zero);
            refuse(p, a ? neg_zero : zero, b ? neg_zero : zero);
        }
        value(p, ext(1), one, ext(1));
        value(p, ext(0x7ffe), minus_one, ext(0xfffe));
        value(p, minus_three, three, minus_one);
        refuse(p, ext(1), ext(0x3fff, high + 1), fp_arith_detail::tiny);
        refuse(p, ext(0x7ffe), ext(0x3ffe), fp_arith_detail::overflow);
        for (auto bad : {ext(0, 1), ext(0), ext(1, 0), ext(1, 3), ext(0x7fff), ext(0xffff, full)}) {
            refuse(p, bad, one);
            refuse(p, zero, bad);
        }
        if (p == 64) continue;
        const Word step = Word{1} << (64 - p), h = step / 2;
        value(p, ext(0x3fff, high + h), one, one, true, false);
        value(p, ext(0xbfff, high + 3*h), one, ext(0xbfff, high + 2*step), true, true);
        // Just above an even midpoint and just below an odd midpoint.
        // Both would be wrong if division rounded first at PC=64.
        value(p, ext(0x3fff, high + h - 1), ext(0x3fff, full - 1), ext(0x3ffe, high + step), true, true);
        value(p, ext(0x3fff, high + 3*h + 1), ext(0x3fff, high + 1), ext(0x3fff, high + step), true, false);
        value(p, ext(0x3fff, full), one, ext(0x4000), true, true);
        refuse(p, ext(0x7ffe, full), one, fp_arith_detail::overflow);
    }
    // PC=64: the exact normalized significands lie just above high+1/2
    // and just below 2^64-5/2. Compare the entire residual, not a prefix.
    value(64, one, ext(0x3fff, full), ext(0x3ffe, high + 1), true, true);
    value(64, ext(0x3fff, 0xcccccccccccccccaull), ext(0x3fff, 0xccccccccccccccccull),
          ext(0x3ffe, full - 2), true, false);
    refuse(63, one, one);
}

Image seed(u16 cw = 0x037f) {
    Image a{cw, 0x7f01, 0x83, 0x1234, {}, FpStatus::conditions}; // TOP=7, ST0..2 present
    a.physical[7] = three;
    a.physical[0] = a.physical[1] = minus_one;
    return a;
}
void same(const Image& a, const Image& b) {
    CHECK(a.cw == b.cw && a.sw == b.sw && a.known == b.known && a.fip == b.fip && a.occupied == b.occupied);
    for (unsigned i = 0; i < 8; ++i) CHECK(a.physical[i].bytes == b.physical[i].bytes);
}
bool at(std::optional<Site> a, Site b) {
    return a && a->va == b.va && a->length == b.length && a->op == b.op;
}
void registers() {
    Unit unit; GuestMemory ram; auto host = unit.with_memory(ram);
    struct Form { unsigned dst, src; bool reverse, pop, third; };
    constexpr Form forms[]{{0, 1, false, false, false}, {0, 1, true, false, true},
                           {1, 0, false, false, true}, {2, 0, false, true, true}, {2, 0, true, true, false}};
    for (auto m : modes) for (auto f : forms) {
        auto a = seed(m.cw);
        const bool up = f.third && m.up;
        if (up) a.sw &= ~0x0200u;
        CHECK(unit.restore(a) == ok);
        CHECK(host.binary(reg, 0, 1, op, f.dst, f.src, f.reverse, f.pop) == ok);
        a.physical[(7 + f.dst) & 7] = f.third ? ext(0xbffd, m.third) : minus_three;
        a.sw = static_cast<u16>((f.pop ? 0 : 0x3800) | 0x4501 | (f.third ? 0x20 : 0) | (up ? 0x200 : 0));
        a.known = 0x0200;
        if (f.pop) a.occupied = 3;
        a.fip = reg.va;
        same(unit.snapshot(), a); // includes the popped payload and untouched ST1
        CHECK(at(unit.fip_site(), reg.at(0)) && !unit.last_fault_site());
    }
    const auto apply = [&] { return host.binary(reg, 0, 1, op, 1, 0, false, true); };
    const auto reject = [&](const Image& a, Status why, u16 index = 1) {
        CHECK(unit.restore(a) == ok && apply() == why);
        CHECK(!unit.fip_site() && at(unit.last_fault_site(), reg.at(index)));
        same(unit.snapshot(), a);
    };
    for (u16 cw : {0x037f, 0x037b, 0x037e}) {
        auto a = seed(cw); a.sw &= ~1u; a.physical[7] = neg_zero;
        reject(a, unsupported);
        a.physical[0] = zero;
        reject(a, unsupported);
    }
    auto a = seed(0x035f); // PE unmasked
    reject(a, FpStatus::unsupported);
    a.physical[7] = minus_one;
    CHECK(unit.restore(a) == ok && apply() == ok && unit.snapshot().physical[0].bytes == one.bytes);
    a = seed(0x037e); a.sw |= 0x8080;
    reject(a, FpStatus::pending_exception, whole_op);
    for (u16 cw : {0x077f, 0x0b7f, 0x0f7f}) reject(seed(cw), FpStatus::unsupported);
    a = seed(); a.occupied = 0x82;
    reject(a, FpStack::stack_underflow, whole_op);
    a = seed(); a.physical[0] = ext(1);
    reject(a, fp_arith_detail::tiny);
    a.physical[0] = ext(0x7ffe); a.physical[7] = ext(0x3ffe);
    reject(a, fp_arith_detail::overflow);
    a = seed(); CHECK(unit.restore(a) == ok);
    CHECK(host.binary(reg, 0, 1, op, 0, 0, true, true) == FpStack::unsupported_shape);
    same(unit.snapshot(), a);
}

template<class Bits>
void memory(Bits three_bits) {
    Unit unit; GuestMemory ram; auto host = unit.with_memory(ram);
    constexpr u32 ea = 0x2fff;
    for (u32 page : {0x2000u, 0x3000u}) CHECK(ram.map_page(setup, page, GuestMemory::Rights::read_write) == ok);
    const auto read = [&](u32 address, bool reverse) {
        return host.binary_mem(based, 1, 4, 3, 2, address, sizeof(Bits), op, reverse);
    };
    auto a = seed(0x027f); a.physical[7] = minus_one;
    CHECK(unit.restore(a) == ok && ram.store(setup, ea, three_bits) == ok);
    CHECK(read(ea, false) == ok);
    a.physical[7] = ext(0xbffd, modes[1].third); a.sw = 0x7d21; a.known = 0x0200; a.fip = based.va;
    same(unit.snapshot(), a);
    CHECK(at(unit.fip_site(), based.at(1)));
    Bits saved{};
    CHECK(ram.load(setup, ea, saved) == ok && saved == three_bits);
    // 3 / -1, with an already-sticky PE. Direct RAM has a shared read/cvt site.
    a = seed(); a.physical[7] = minus_one; a.sw |= 0x20;
    CHECK(unit.restore(a) == ok);
    CHECK(host.binary_mem(direct, 0, 2, 1, 1, ea, sizeof(Bits), op, true) == ok);
    a.physical[7] = minus_three; a.sw = 0x7d21; a.known = 0x0200; a.fip = direct.va;
    same(unit.snapshot(), a);
    const auto reject = [&](u32 address, bool reverse, Status reason, u16 index) {
        CHECK(read(address, reverse) == reason);
        same(unit.snapshot(), a);
        CHECK(at(unit.last_fault_site(), based.at(index)) && at(unit.fip_site(), direct.at(0)));
    };
    CHECK(ram.store(setup, ea, Bits{0}) == ok);
    reject(ea, false, unsupported, 4);
    CHECK(ram.store(setup, ea, Bits{1}) == ok);
    reject(ea, true, FpStatus::unsupported, 3);
    reject(0x3fff, false, GuestMemory::unmapped, 2);
    const auto fault = ram.last_fault();
    CHECK(fault && fault->failed_at == 0x4000 && fault->size == sizeof(Bits) && at(fault->site, based.at(2)));
}
} // namespace

int main() {
    numbers();
    registers();
    memory<u32>(0x40400000u);
    memory<Word>(0x4008000000000000ull);
}
