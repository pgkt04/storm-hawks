#include "x87_unit.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using U64 = std::uint64_t;
using Rights = GuestMemory::Rights;
constexpr Status ok = Status::ok;
constexpr u16 whole_op = Site::whole_instruction;
constexpr Insn reg{0x19320, 2}, mem{0x20318, 6};
constexpr Site setup{0, 0, whole_op};
constexpr U64 high = U64{1} << 63;
constexpr u32 cross = 0x2fff;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); std::exit(EXIT_FAILURE); } } while (false)

constexpr F80 ext(u16 sign_exp, U64 sig) {
    F80 value{};
    for (unsigned i = 0; i < 8; ++i) value.bytes[i] = static_cast<u8>(sig >> (8 * i));
    value.bytes[8] = static_cast<u8>(sign_exp);
    value.bytes[9] = static_cast<u8>(sign_exp >> 8);
    return value;
}
constexpr F80 zero{}, one = ext(0x3fff, high), minus_one = ext(0xbfff, high);
constexpr F80 two = ext(0x4000, high), three = ext(0x4000, high | (high >> 1));
constexpr F80 five = ext(0x4001, high | (high >> 2)), six = ext(0x4001, high | (high >> 1));
constexpr F80 nine = ext(0x4002, high | (high >> 3));
struct Case { FpOp op; bool reverse; F80 into_top, into_other, alias; };
// 3 and 2, or 3 with itself. Expected raw values do not use the arithmetic backend.
constexpr Case cases[]{
    {FpOp::add, false, five, five, six}, {FpOp::multiply, false, six, six, nine},
    {FpOp::subtract, false, one, minus_one, zero}, {FpOp::subtract, true, minus_one, one, zero}
};
Image seed(unsigned t = 7) {
    Image a{0x037f, static_cast<u16>((t << 11) | 0x4741), static_cast<u8>(1u << t), 0x10718, {}};
    for (unsigned i = 0; i < 8; ++i) a.physical[i] = ext(0x1234, i + 1); // poison in holes
    a.physical[t] = three;
    return a;
}
void same(const Image& a, const Image& b) {
    CHECK(a.sw == b.sw && a.cw == b.cw && a.fip == b.fip && a.occupied == b.occupied);
    for (unsigned i = 0; i < 8; ++i) CHECK(a.physical[i].bytes == b.physical[i].bytes);
}
bool at(std::optional<Site> a, Site b) {
    return a && a->va == b.va && a->length == b.length && a->op == b.op;
}

void ring() {
    Unit unit; GuestMemory ram; auto h = unit.with_memory(ram);
    for (unsigned t = 0; t < 8; ++t) for (unsigned i = 0; i < 8; ++i) {
        auto before = seed(t);
        const unsigned other = (t + i) % 8;
        if (i) before.physical[other] = two;
        before.occupied |= static_cast<u8>(1u << other);
        for (const auto& c : cases) for (unsigned form = 0; form < (i ? 3u : 1u); ++form) {
            const bool pop = form == 2;
            const auto apply = [&] { return h.binary(reg, 0, 1, c.op, form ? i : 0, form ? 0 : i, c.reverse, pop); };
            CHECK(unit.restore(before) == ok && apply() == ok);
            auto expected = before;
            expected.physical[form ? other : t] = !i ? c.alias : form ? c.into_other : c.into_top;
            expected.sw = static_cast<u16>((((t + pop) % 8) << 11) | 0x4541);
            if (pop) expected.occupied = static_cast<u8>(1u << other);
            expected.fip = reg.va;
            same(unit.snapshot(), expected); // includes old ST0 bytes in the newly empty lane
            CHECK(at(unit.fip_site(), reg.at(0)) && !unit.last_fault_site());
            for (auto missing : {t, other}) {
                auto hole = before;
                hole.occupied &= static_cast<u8>(~(1u << missing));
                CHECK(unit.restore(hole) == ok && apply() == FpStack::stack_underflow);
                CHECK(!unit.fip_site() && at(unit.last_fault_site(), reg.at(whole_op)));
                same(unit.snapshot(), hole);
            }
        }
    }
    CHECK(!ram.last_fault());
}

void precision() {
    Unit unit; GuestMemory ram; auto h = unit.with_memory(ram);
    const struct { u16 cw; unsigned p; } modes[]{{0x007f, 24}, {0x027f, 53}, {0x037f, 64}};
    for (auto [cw, p] : modes) for (bool up : {false, true}) {
        auto a = seed(); a.cw = cw; a.occupied |= 1;
        // Negative half-ulp ties on even and odd cells. C1 means an increase
        // in magnitude even when the rounded number is more negative.
        a.physical[0] = minus_one;
        a.physical[7] = ext(static_cast<u16>(0xbfff - p + up), up ? high | (high >> 1) : high);
        if (up) a.sw &= ~0x0200u;
        const auto apply = [&] { return h.binary(reg, 0, 1, FpOp::add, 1, 0, false, true); };
        CHECK(unit.restore(a) == ok && apply() == ok);
        auto expected = a;
        expected.sw = up ? 0x4761 : 0x4561; expected.occupied = 1; expected.fip = reg.va;
        expected.physical[0] = ext(0xbfff, high + (up ? U64{2} << (64 - p) : 0));
        same(unit.snapshot(), expected);
        CHECK(h.binary(reg, 0, 1, FpOp::subtract, 0, 0, false, false) == ok);
        expected.sw = 0x4561; expected.physical[0] = zero; // clear C1, retain sticky PE
        same(unit.snapshot(), expected);

        a.cw &= ~0x0020u;
        CHECK(unit.restore(a) == ok && apply() == FpStatus::unsupported);
        CHECK(at(unit.last_fault_site(), reg.at(1)) && !unit.fip_site());
        same(unit.snapshot(), a); // no exception delivery, leaked PE or premature pop
        a.physical[7] = minus_one;
        CHECK(unit.restore(a) == ok && apply() == ok); // unmasked PE does not preclude exact work
        a.sw = 0x4541; a.fip = reg.va; a.occupied = 1; a.physical[0] = ext(0xc000, high);
        same(unit.snapshot(), a);
    }
}

void refusals() {
    Unit unit; GuestMemory ram; auto h = unit.with_memory(ram);
    const auto apply = [&] { return h.binary(reg, 0, 1, FpOp::multiply, 1, 0, false, true); };
    CHECK(apply() == FpStatus::bad_phase && !unit.initialized());
    const auto read = [&] { return h.binary_mem(mem, 1, 4, 3, 2, cross, 8, FpOp::add, false); };
    CHECK(read() == FpStatus::bad_phase && !ram.last_fault());
    auto a = seed(); a.occupied |= 1; a.physical[0] = one;
    const auto stop = [&](Status expected, u16 ordinal) {
        CHECK(unit.restore(a) == ok && apply() == expected);
        CHECK(at(unit.last_fault_site(), reg.at(ordinal)) && !unit.fip_site());
        same(unit.snapshot(), a);
        CHECK(read() == expected && at(unit.last_fault_site(), mem.at(ordinal == 1 ? 4 : ordinal)));
        CHECK(!ram.last_fault() && !unit.fip_site());
        same(unit.snapshot(), a);
    };
    a.cw &= ~1u; a.sw |= 0x8080; stop(FpStatus::pending_exception, whole_op);
    a.cw = 0x037f; a.sw &= ~0x8080u; a.occupied = 1; stop(FpStack::stack_underflow, whole_op);
    a.occupied = 0x81;
    for (unsigned rc = 1; rc <= 3; ++rc) {
        a.cw = static_cast<u16>(0x037f | (rc << 10)); stop(FpStatus::unsupported, 1);
    }
    a.cw = 0x037f;
    const auto refused = [&](Status why) {
        CHECK(unit.restore(a) == ok && apply() == why);
        CHECK(at(unit.last_fault_site(), reg.at(1)) && !unit.fip_site());
        same(unit.snapshot(), a);
    };
    for (auto bad : {ext(0, 1), ext(0, high), ext(1, 7), ext(0x7fff, high), ext(0xffff, high | 7)}) {
        a.physical[0] = bad; a.physical[7] = zero; refused(fp_arith_detail::unsupported);
        a.physical[7] = bad; a.physical[0] = zero; refused(fp_arith_detail::unsupported);
    }
    a.physical[0] = two; a.physical[7] = ext(0x7ffe, ~U64{0}); refused(fp_arith_detail::overflow);
    a.physical[0] = ext(1, high); a.physical[7] = ext(0x3ffe, high); refused(fp_arith_detail::tiny);
    a = seed(); CHECK(unit.restore(a) == ok);
    const auto shape = [&](Status why, Insn site) {
        CHECK(why == FpStack::unsupported_shape && at(unit.last_fault_site(), site.at(whole_op)));
        CHECK(!unit.fip_site() && !ram.last_fault()); same(unit.snapshot(), a);
    };
    for (auto i : {8u, 256u, ~0u}) {
        shape(h.binary(reg, 0, 1, FpOp::add, i, 0, false, false), reg);
        shape(h.binary(reg, 0, 1, FpOp::add, 0, i, false, false), reg);
    }
    shape(h.binary(reg, 0, 1, FpOp::add, 2, 3, false, false), reg);
    shape(h.binary(reg, 0, 1, FpOp::add, 0, 0, false, true), reg);
    shape(h.binary(reg, 0, 1, FpOp::subtract, 0, 1, true, true), reg);
    shape(h.binary(reg, whole_op, 1, FpOp::add, 0, 0, false, false), reg);
    shape(h.binary(reg, 0, whole_op, FpOp::add, 0, 0, false, false), reg);
    shape(h.binary(reg, 0, 1, FpOp::multiply, 0, 0, true, false), reg);
    shape(h.binary_mem(mem, 1, 4, 3, 2, cross, 4, static_cast<FpOp>(99), false), mem);
    shape(h.binary_mem(mem, 1, 4, 3, 2, cross, 4, FpOp::add, true), mem);
    for (auto width : {0u, 2u, 10u, 32u, 64u})
        shape(h.binary_mem(mem, 1, 4, 3, 2, cross, width, FpOp::add, false), mem);
}

template<class Word>
void memory() {
    constexpr bool wide = sizeof(Word) == 8;
    constexpr Word sign = Word{1} << (8 * sizeof(Word) - 1);
    constexpr Word inf = static_cast<Word>(wide ? 0x7ff0000000000000ull : 0x7f800000u);
    GuestMemory ram; Unit unit; auto h = unit.with_memory(ram);
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, 0x3000, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, 0x4000, Rights::write) == ok);
    for (const auto& c : cases) {
        auto a = seed(); a.sw |= 0x20;
        CHECK(unit.restore(a) == ok);
        CHECK(ram.store(setup, cross, ~U64{0}) == ok);
        CHECK(ram.store(setup, cross, Word{sign / 2}) == ok); // +2 in either IEEE format
        const bool late = wide && c.op == FpOp::multiply;
        const u16 fip = late ? 4 : 1;
        CHECK(h.binary_mem(mem, fip, late ? 3 : 4, late ? 2 : 3, late ? 1 : 2,
                           cross, sizeof(Word), c.op, c.reverse) == ok);
        a.physical[7] = c.into_top; a.fip = mem.va; a.sw &= ~0x0200u;
        same(unit.snapshot(), a);
        CHECK(at(unit.fip_site(), mem.at(fip)) && !unit.last_fault_site());
        U64 raw{};
        CHECK(ram.load(setup, cross, raw) == ok && raw == (wide ? 0x4000000000000000ull : 0xffffffff40000000ull));
    }
    auto a = seed(); CHECK(unit.restore(a) == ok);
    CHECK(ram.store(setup, cross, sign) == ok);
    CHECK(h.binary_mem(mem, wide ? 2 : 0, wide ? 1 : 2, wide ? 0 : 1, wide ? 0 : 1,
                       cross, sizeof(Word), FpOp::multiply, false) == ok);
    a.physical[7] = ext(0x8000, 0); a.sw &= ~0x0200u; a.fip = mem.va;
    same(unit.snapshot(), a);
    const auto reject = [&](u32 ea, Status why, u16 ordinal) {
        CHECK(h.binary_mem(mem, 1, 4, 3, 2, ea, sizeof(Word), FpOp::subtract, true) == why);
        CHECK(at(unit.last_fault_site(), mem.at(ordinal)) && at(unit.fip_site(), mem.at(wide ? 2 : 0)));
        same(unit.snapshot(), a);
    };
    CHECK(ram.store(setup, cross, Word{1}) == ok);
    reject(cross, FpStatus::unsupported, 3);
    CHECK(ram.store(setup, cross, inf) == ok);
    reject(cross, fp_codec_detail::nonfinite, 3);
    CHECK(!ram.last_fault());
    // The first unavailable byte wins. The wrapped suffix can only be
    // reached once the final page can supply the low byte of the word.
    reject(0xffffffffu, GuestMemory::unmapped, 2);
    CHECK(ram.map_page(setup, 0xfffff000u, Rights::read) == ok);
    reject(0xffffffffu, GuestMemory::wrap, 2);
    CHECK(ram.last_fault() && ram.last_fault()->failed_at == (U64{1} << 32));
    reject(0x3fff, GuestMemory::denied, 2);
    const auto fault = ram.last_fault();
    CHECK(fault && at(fault->site, mem.at(2)) && fault->access == GuestMemory::Access::load);
    CHECK(fault->address == 0x3fff && fault->size == sizeof(Word) && fault->failed_at == 0x4000);
    CHECK(h.binary(reg, 0, 1, FpOp::subtract, 0, 0, false, false) == ok);
    CHECK(at(unit.last_fault_site(), mem.at(2)) && at(unit.fip_site(), reg.at(0)));
    a.physical[7] = zero; a.fip = reg.va; same(unit.snapshot(), a);
}

void single_round() {
    Unit unit; GuestMemory ram; auto h = unit.with_memory(ram);
    CHECK(ram.map_page(setup, 0x7000, Rights::read_write) == ok);
    // (1 + 2^-24) + 2^-65 is above the PC24 midpoint, but rounding first
    // at PC64 would turn it into an exact tie and return 1.
    CHECK(ram.store(setup, 0x7000, U64{0x3ff0000010000000ull}) == ok);
    auto a = seed(2); a.cw = 0x007f; a.sw &= ~0x0200u; a.physical[2] = ext(0x3fbe, high);
    CHECK(unit.restore(a) == ok);
    CHECK(h.binary_mem(mem, 0, 2, 1, 1, 0x7000, 8, FpOp::add, false) == ok);
    a.physical[2] = ext(0x3fff, high | (high >> 23)); a.sw |= 0x0220; a.fip = mem.va;
    same(unit.snapshot(), a);
}
} // namespace

int main() {
    ring(); precision(); refusals(); memory<u32>(); memory<U64>(); single_round();
}
