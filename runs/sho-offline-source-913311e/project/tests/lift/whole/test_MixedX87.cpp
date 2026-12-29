// Synthetic signed memory words and literal binary80 results only.
#include "x87_unit.hpp"

#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using Rights = GuestMemory::Rights;
using Word = std::uint64_t;
using enum FpOp;
constexpr Status ok = Status::ok;
constexpr Site setup{0, 0, Site::whole_instruction};
constexpr Insn base{0x1310, 3}, sib{0x1520, 4}, wide{0x1730, 6};
constexpr u32 split = 0x2fff;
constexpr Word high = Word{1} << 63;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); std::exit(EXIT_FAILURE); } } while (false)

constexpr F80 ext(u16 se, Word sig = high) {
    F80 x{};
    for (unsigned i = 0; i < 8; ++i) x.bytes[i] = static_cast<u8>(sig >> (8 * i));
    x.bytes[8] = static_cast<u8>(se);
    x.bytes[9] = static_cast<u8>(se >> 8);
    return x;
}
constexpr F80 zero{}, neg_zero = ext(0x8000, 0), one = ext(0x3fff), minus_one = ext(0xbfff);
constexpr F80 three = ext(0x4000, 0xc000000000000000ull);
Image initial(F80 st, u16 cw = 0x037f) {
    Image a{cw, 0x7f01, 0xff, 0x4141, {}, FpStatus::conditions}; // TOP=7, full, sticky IE
    for (unsigned i = 0; i < 7; ++i) a.physical[i] = ext(0x3fff, high + i);
    a.physical[7] = st;
    return a;
}
void same(const Image& a, const Image& b) {
    CHECK(a.cw == b.cw && a.sw == b.sw && a.known == b.known && a.occupied == b.occupied && a.fip == b.fip);
    for (unsigned i = 0; i < 8; ++i) CHECK(a.physical[i].bytes == b.physical[i].bytes);
}
bool at(std::optional<Site> actual, Site expected) {
    return actual && actual->va == expected.va && actual->length == expected.length && actual->op == expected.op;
}

void results() {
    Unit unit;
    GuestMemory ram;
    auto host = unit.with_memory(ram);
    for (u32 page : {0x2000u, 0x3000u}) CHECK(ram.map_page(setup, page, Rights::read_write) == ok);
    const auto check = [&](Insn i, FpOp op, F80 lhs, u32 raw, F80 result, u16 cw = 0x037f, u16 pe_c1 = 0) {
        auto want = initial(lhs, cw);
        if (pe_c1 & 0x200) want.sw &= ~0x0200u;
        CHECK(unit.restore(want) == ok && ram.store(setup, split, raw) == ok);
        CHECK(host.binary_int_mem(i, 1, 4, 3, 2, split, 4, op) == ok);
        want.physical[7] = result;
        want.sw = static_cast<u16>(0x7d01 | pe_c1);
        want.known = 0x0200;
        want.fip = i.va;
        same(unit.snapshot(), want);
        CHECK(at(unit.fip_site(), i.at(1)) && !unit.last_fault_site());
        u32 after{};
        CHECK(ram.load(setup, split, after) == ok && after == raw);
    };
    check(sib, add, one, 0xfffffffdu, ext(0xc000));           // 1 + (-3)
    check(sib, subtract, one, 0xfffffffdu, ext(0x4001));      // 1 - (-3)
    check(base, multiply, ext(0xc000), 0x80000000u, ext(0x401f));
    check(sib, multiply, zero, 0xffffffffu, neg_zero);
    check(wide, multiply, minus_one, 0, neg_zero);
    check(base, divide, three, 0xfffffffau, ext(0xbffe));     // 3 / (-6)
    check(base, divide, neg_zero, 0xffffffffu, zero);
    check(sib, subtract, ext(0xc01e), 0x80000000u, zero);
    // At PC=24, pre-rounding the integer to 2^31 loses the unit or spuriously signals PE.
    check(sib, add, ext(0x401e), 0x80000001u, one, 0x005f);
    check(sib, subtract, ext(0x401e), 0x7fffffffu, one, 0x005f);
    check(sib, add, one, 0x01000000u, ext(0x4017), 0x007f, 0x20);
    check(sib, add, three, 0x01000000u, ext(0x4017, 0x8000020000000000ull), 0x007f, 0x220);
    check(base, divide, one, 0xfffffffdu, ext(0xbffd, 0xaaaaab0000000000ull), 0x007f, 0x220);
    check(base, divide, one, 0xfffffffdu, ext(0xbffd, 0xaaaaaaaaaaaaa800ull), 0x027f, 0x20);
    check(base, divide, one, 0xfffffffdu, ext(0xbffd, 0xaaaaaaaaaaaaaaabull), 0x037f, 0x220);
}

void refusals() {
    Unit unit;
    GuestMemory ram;
    auto host = unit.with_memory(ram);
    constexpr u32 ea = 0x2000;
    constexpr u16 whole_op = Site::whole_instruction;
    CHECK(host.binary_int_mem(base, 1, 4, 3, 2, ea, 4, divide) == FpStatus::bad_phase);
    CHECK(at(unit.last_fault_site(), base.at(whole_op)) && !unit.initialized() && !ram.last_fault());
    auto a = initial(one);
    CHECK(unit.restore(a) == ok);
    struct Form { Insn insn; u16 fip, calc, cvt, mem; unsigned width; FpOp op; };
    constexpr Form wrong[]{
        {sib, 0, 4, 3, 2, 4, add}, {sib, 1, 3, 3, 2, 4, add},
        {sib, 1, 4, 2, 2, 4, add}, {sib, 1, 4, 3, whole_op, 4, add},
        {sib, 1, 4, 3, 2, 2, add}, {sib, 1, 4, 3, 2, 8, add},
        {base, 1, 4, 3, 2, 4, subtract}, {sib, 1, 4, 3, 2, 4, divide},
        {{0x8080, 5}, 1, 4, 3, 2, 4, multiply}};
    for (const auto& f : wrong) {
        CHECK(host.binary_int_mem(f.insn, f.fip, f.calc, f.cvt, f.mem, ea, f.width, f.op) == FpStack::unsupported_shape);
        CHECK(at(unit.last_fault_site(), f.insn.at(whole_op)) && !unit.fip_site());
        same(unit.snapshot(), a);
    }
    const auto reject = [&](const Image& x, Status reason, u16 where, FpOp op = divide) {
        CHECK(unit.restore(x) == ok);
        CHECK(host.binary_int_mem(base, 1, 4, 3, 2, ea, 4, op) == reason);
        same(unit.snapshot(), x);
        CHECK(at(unit.last_fault_site(), base.at(where)) && !unit.fip_site());
    };
    a.occupied &= 0x7f;
    reject(a, FpStack::stack_underflow, whole_op);
    a = initial(one, 0x037e);
    a.sw |= 0x8080;
    reject(a, FpStatus::pending_exception, whole_op);
    for (u16 cw : {0x077f, 0x0b7f, 0x0f7f}) reject(initial(one, cw), FpStatus::unsupported, 4);
    CHECK(!ram.last_fault()); // all of the above must fail before the unmapped read
    CHECK(ram.map_page(setup, ea, Rights::read_write) == ok);
    for (u16 cw : {0x037f, 0x037b}) reject(initial(one, cw), fp_arith_detail::unsupported, 4);
    reject(initial(zero), fp_arith_detail::unsupported, 4);
    CHECK(ram.store(setup, ea, u32{3}) == ok);
    reject(initial(one, 0x035f), FpStatus::unsupported, 4); // unmasked PE
    reject(initial(ext(1)), fp_arith_detail::tiny, 4);
    reject(initial(ext(0x7ffe)), fp_arith_detail::overflow, 4, multiply);
    for (auto bad : {ext(0, 1), ext(1, 1), ext(0x7fff), ext(0xffff, ~Word{0})})
        reject(initial(bad), fp_arith_detail::unsupported, 4);
}

void memory() {
    Unit unit;
    GuestMemory ram;
    auto host = unit.with_memory(ram);
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, 0x4000, Rights::write) == ok);
    CHECK(ram.map_page(setup, 0xfffff000, Rights::read) == ok);
    CHECK(ram.store_partial(setup, 0x2200, {}, 4) == ok);
    auto a = initial(one);
    a.sw = 0x4721; a.occupied = 0x21; // TOP=0, holes, sticky IE and PE
    CHECK(unit.restore(a) == ok);
    CHECK(host.binary_int_mem(sib, 1, 4, 3, 2, 0x2000, 4, add) == ok);
    a.fip = sib.va; a.known = 0x0200; a.sw = 0x4521;
    same(unit.snapshot(), a);
    const auto fail = [&](u32 addr, Status why, Word first) {
        CHECK(host.binary_int_mem(wide, 1, 4, 3, 2, addr, 4, multiply) == why);
        CHECK(at(unit.fip_site(), sib.at(1)) && at(unit.last_fault_site(), wide.at(2)));
        same(unit.snapshot(), a);
        const auto fault = ram.last_fault();
        CHECK(fault && fault->status == why && fault->access == GuestMemory::Access::load);
        CHECK(fault->address == addr && fault->failed_at == first && fault->size == 4 && at(fault->site, wide.at(2)));
    };
    fail(0x2200, GuestMemory::uninitialized, 0x2200);
    fail(split, GuestMemory::unmapped, 0x3000);
    fail(0x4000, GuestMemory::denied, 0x4000);
    fail(0xfffffffeu, GuestMemory::wrap, Word{1} << 32);
    CHECK(host.binary_int_mem(base, 1, 4, 3, 2, 0x2000, 4, divide) == fp_arith_detail::unsupported);
    CHECK(at(unit.fip_site(), sib.at(1)) && at(unit.last_fault_site(), base.at(4)));
    same(unit.snapshot(), a);
}
} // namespace

int main() {
    results();
    refusals();
    memory();
}
