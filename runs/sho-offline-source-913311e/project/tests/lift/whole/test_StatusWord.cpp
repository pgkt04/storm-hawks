// Synthetic checks of condition-bit validity and the all-or-nothing FNSTSW transfer.
#include "x87_unit.hpp"
#include "integer/machine.hpp"

#include <cstdio>
#include <cstdlib>
#include <optional>
#include <span>

namespace {
using namespace pcode;
using S = FpStatus;
using Unit = whole::X87Unit;
using Rights = GuestMemory::Rights;
constexpr Status ok = Status::ok;
constexpr u16 c0 = 0x0100, c1 = 0x0200, c2 = 0x0400, c3 = 0x4000, all = 0x4700;
constexpr u16 untouched = 0xa55a;

// The sixteen subsets of the noncontiguous condition field.
constexpr u16 subset(unsigned n) {
    return static_cast<u16>((n & 1u ? c0 : 0u) | (n & 2u ? c1 : 0u) | (n & 4u ? c2 : 0u) | (n & 8u ? c3 : 0u));
}

constexpr bool transfer_needs_every_bit() {
    S s;
    u16 word = untouched;
    if (s.transfer_status(word) != S::bad_phase || word != untouched) return false;
    for (unsigned backing = 0; backing != 16; ++backing) for (unsigned n = 0; n != 16; ++n) {
        const auto sw = static_cast<u16>(0x2820u | subset(backing)); // TOP=5, PE
        word = untouched;
        if (s.restore(0x037f, sw, subset(n)) != ok || s.known_conditions() != subset(n)) return false;
        const auto result = s.transfer_status(word);
        if (n != 15) {
            if (result != S::unknown_condition || word != untouched || s.known_conditions() != subset(n)) return false;
            continue;
        }
        if (result != ok || word != sw || s.status() != sw || s.known_conditions() != 0) return false;
        word = untouched;
        if (s.transfer_status(word) != S::unknown_condition || word != untouched) return false;
    }
    // Unstated knowledge is no knowledge; only condition bits can be claimed.
    if (s.restore(0x037f, all) != ok || s.known_conditions() != 0) return false;
    for (unsigned b = 0; b != 16; ++b) {
        const auto bit = static_cast<u16>(1u << b);
        if ((s.restore(0x037f, 0, bit) == ok) != ((bit & all) != 0)) return false;
    }
    return true;
}
static_assert(transfer_needs_every_bit());

constexpr bool comparisons() {
    constexpr S::Comparison results[]{S::Comparison::greater, S::Comparison::less, S::Comparison::equal,
                                      S::Comparison::unordered};
    constexpr u16 encoded[]{0, c0, c3, c3 | c2 | c0};
    S s;
    for (unsigned r = 0; r != 4; ++r) for (unsigned backing = 0; backing != 16; ++backing) {
        u16 word = untouched;
        if (s.restore(0x037f, static_cast<u16>(0x3020u | subset(backing))) != ok || s.begin() != ok ||
            s.admit_comparison(results[r]) != ok || s.known_conditions() != 0 ||
            s.transfer_status(word) != S::bad_phase || word != untouched || // not while open
            s.commit_with_top(6, 0) != ok || s.known_conditions() != all ||
            s.transfer_status(word) != ok || word != (0x0020u | encoded[r])) return false;
    }
    // A masked operand exception may precede the result; an unmasked one leaves none.
    if (s.restore(0x037f, 0) != ok || s.begin() != ok ||
        s.admit_operand(S::OperandException::denormal) != ok ||
        s.admit_comparison(S::Comparison::less) != ok || s.commit() != ok ||
        s.status() != (c0 | 2u) || s.known_conditions() != all) return false;
    if (s.restore(0x037d, all, all) != ok || s.begin() != ok ||
        s.admit_operand(S::OperandException::denormal) != S::result_suppressed ||
        s.admit_comparison(S::Comparison::less) != S::bad_phase || s.commit_fault() != ok ||
        s.known_conditions() != 0) return false;
    // One result per instruction, and only the four architectural encodings.
    if (s.restore(0x037f, 0, all) != ok || s.begin() != ok || s.admit_exact_result() != ok ||
        s.admit_comparison(S::Comparison::equal) != S::unsupported) return false;
    s.abort();
    for (unsigned n = 0; n != 16; ++n) {
        if (s.begin() != ok) return false;
        const bool legal = n == 0 || n == 1 || n == 8 || n == 13;
        if ((s.admit_comparison(static_cast<S::Comparison>(subset(n))) == ok) != legal) return false;
        s.abort();
    }
    return s.known_conditions() == all && s.status() == 0;
}
static_assert(comparisons());

constexpr bool ledger_effects() {
    S s;
    for (unsigned n = 0; n != 16; ++n) {
        const u16 known = subset(n);
        // Discarded instructions keep the earlier knowledge, whatever was staged.
        if (s.restore(0x037f, all, known) != ok || s.begin() != ok ||
            s.admit_comparison(S::Comparison::greater) != ok) return false;
        s.abort();
        if (s.known_conditions() != known || s.status() != all) return false;
        if (s.begin() != ok) return false;
        s.forget_conditions();
        s.abort();
        if (s.known_conditions() != known) return false;

        // EFLAGS comparisons carry C0, C2 and C3, known or not, and define C1.
        if (s.begin() != ok || s.admit_flags_comparison() != ok || s.commit() != ok ||
            s.known_conditions() != (known | c1) || s.status() != (all & ~c1)) return false;

        // Results define C1 alone; an instruction that reports nothing, nothing.
        for (const bool up : {false, true}) {
            if (s.restore(0x037f, all, known) != ok || s.begin() != ok || s.admit_inexact(up) != ok ||
                s.commit() != ok || s.known_conditions() != c1 ||
                s.status() != (0x4520u | (up ? c1 : 0u))) return false;
        }
        if (s.restore(0x037f, all, known) != ok || s.begin() != ok || s.admit_exact_result() != ok ||
            s.commit() != ok || s.known_conditions() != c1 || s.status() != (all & ~c1)) return false;
        if (s.restore(0x037f, all, known) != ok || s.begin() != ok || s.commit() != ok ||
            s.known_conditions() != 0 || s.status() != all) return false;

        if (s.restore(0x037f, all, known) != ok || s.set_control(0x017f) != S::bad_control ||
            s.known_conditions() != known || s.set_control(0x027f) != ok ||
            s.known_conditions() != 0 || s.status() != all) return false;
    }
    return true;
}
static_assert(ledger_effects());

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); std::exit(EXIT_FAILURE); } } while (false)

constexpr Site setup{0, 0, Site::whole_instruction};
constexpr Insn insn{0x1200, 2}, read_sw{0x1300, 2};
constexpr u32 page = 0x2000, real32 = page, real64 = page + 8, control = page + 16, out = page + 32;

bool at(std::optional<Site> actual, Site expected) {
    return actual && actual->va == expected.va && actual->length == expected.length && actual->op == expected.op;
}

void map(GuestMemory& ram) {
    CHECK(ram.map_page(setup, page, Rights::read_write) == ok);
    CHECK(ram.store(setup, real32, u32{0x3f800000}) == ok);
    CHECK(ram.store(setup, real64, std::uint64_t{0x3ff0000000000000}) == ok);
    CHECK(ram.store(setup, control, u16{0x027f}) == ok);
}

// TOP=4 with ST0 and ST1 present and equal to one. Every backing bit is set.
Unit::Image image(u16 known) {
    Unit::Image x{};
    x.cw = 0x037f;
    x.sw = 0x2000 | all;
    x.occupied = 0x30;
    x.known = known;
    for (auto& lane : x.physical) lane.bytes = {0, 0, 0, 0, 0, 0, 0, 0x80, 0xff, 0x3f};
    return x;
}

struct Form {
    const char* name;
    Status (*run)(Unit::Host&);
    u16 known, backing;
};
constexpr u16 exact = all & ~c1;
constexpr Form forms[]{
    {"fadd st", [](Unit::Host& h) { return h.binary(insn, 0, 1, FpOp::add, 0, 1, false, false); }, c1, exact},
    {"fmulp", [](Unit::Host& h) { return h.binary(insn, 0, 1, FpOp::multiply, 1, 0, false, true); }, c1, exact},
    {"fsubr m32", [](Unit::Host& h) { return h.binary_mem(insn, 0, 1, 2, 3, real32, 4, FpOp::subtract, true); }, c1, exact},
    {"fadd m64", [](Unit::Host& h) { return h.binary_mem(insn, 0, 1, 2, 3, real64, 8, FpOp::add, false); }, c1, exact},
    {"fxch", [](Unit::Host& h) { return h.fxch(insn, 0, 1); }, 0, exact},
    {"fld st", [](Unit::Host& h) { return h.fld_st(insn, 0, 1); }, c1, exact},
    {"fst st", [](Unit::Host& h) { return h.fst_st(insn, 0, 1); }, c1, exact},
    {"fstp st", [](Unit::Host& h) { return h.fstp_st(insn, 0, 1); }, c1, exact},
    {"fchs", [](Unit::Host& h) { return h.fchs(insn, 0); }, c1, exact},
    {"fabs", [](Unit::Host& h) { return h.fabs(insn, 0); }, c1, exact},
    {"fldz", [](Unit::Host& h) { return h.fldz(insn, 0, 1); }, c1, exact},
    {"fld1", [](Unit::Host& h) { return h.fld1(insn, 0, 1); }, c1, exact},
    {"fld m32", [](Unit::Host& h) { return h.fld_m32(insn, 0, 1, 2, real32); }, c1, exact},
    {"fld m64", [](Unit::Host& h) { return h.fld_m64(insn, 0, 1, 2, real64); }, c1, exact},
    {"fild m16", [](Unit::Host& h) { return h.fild_m16(insn, 0, 1, 2, control); }, c1, exact},
    {"fild m32", [](Unit::Host& h) { return h.fild_m32(insn, 0, 1, 2, real32); }, c1, exact},
    {"fild m64", [](Unit::Host& h) { return h.fild_m64(insn, 0, 1, 2, real64); }, c1, exact},
    {"fst m32", [](Unit::Host& h) { return h.fst_m32(insn, 0, 1, 2, out); }, c1, exact},
    {"fst m64", [](Unit::Host& h) { return h.fst_m64(insn, 0, 1, 2, out); }, c1, exact},
    {"fstp m32", [](Unit::Host& h) { return h.fstp_m32(insn, 0, 1, 2, out); }, c1, exact},
    {"fstp m64", [](Unit::Host& h) { return h.fstp_m64(insn, 0, 1, 2, out); }, c1, exact},
    {"fldcw", [](Unit::Host& h) { return h.fldcw_m16(insn, 1, control); }, 0, all},
    {"fnstcw", [](Unit::Host& h) { return h.fnstcw_m16(insn, 1, out); }, 0, all},
};

// No supported data or control form lets an older comparison reach FNSTSW.
void every_form() {
    for (const auto& form : forms) for (const u16 known : {u16{0}, all}) {
        GuestMemory ram;
        map(ram);
        Unit unit;
        auto host = unit.with_memory(ram);
        CHECK(unit.restore(image(known)) == ok);
        const auto status = form.run(host);
        const auto after = unit.snapshot();
        if (status != ok || after.known != form.known || (after.sw & all) != form.backing) {
            std::fprintf(stderr, "%s: status %x known %x sw %x\n", form.name, unsigned(status),
                         unsigned(after.known), unsigned(after.sw));
            std::exit(EXIT_FAILURE);
        }
        u16 word = untouched;
        CHECK(host.fnstsw(read_sw, word) == S::unknown_condition && word == untouched);
        CHECK(at(unit.last_fault_site(), read_sw.at(Site::whole_instruction)));
    }
}

void rounded_store() {
    GuestMemory ram;
    map(ram);
    Unit unit;
    auto host = unit.with_memory(ram);
    auto x = image(all);
    x.sw = 0x2000;
    x.physical[4].bytes = {0, 0, 0, 0, 0x80, 1, 0, 0x80, 0xff, 0x3f}; // tie; RNE rounds away
    CHECK(unit.restore(x) == ok);
    CHECK(host.fst_m32(insn, 0, 1, 2, out) == ok);
    CHECK(unit.snapshot().known == c1 && unit.snapshot().sw == (0x2020u | c1));
}

void refusals_keep_knowledge() {
    GuestMemory ram;
    map(ram);
    CHECK(ram.store(setup, control + 2, u16{0x017f}) == ok); // reserved precision
    constexpr u32 unmapped = 0x9000;
    Unit unit;
    auto host = unit.with_memory(ram);
    u16 word = untouched;
    CHECK(host.fnstsw(read_sw, word) == S::bad_phase && word == untouched);
    CHECK(unit.restore(image(all)) == ok);
    CHECK(host.fldcw_m16(insn, 1, control + 2) == S::bad_control);
    CHECK(host.fldcw_m16(insn, 1, unmapped) != ok);
    CHECK(host.fnstcw_m16(insn, 1, unmapped) != ok);
    CHECK(host.fst_m32(insn, 0, 1, 2, unmapped) != ok);
    CHECK(host.fld_m32(insn, 0, 1, 2, unmapped) != ok);
    CHECK(host.fxch(insn, 0, 2) == FpStack::stack_underflow);
    CHECK(unit.snapshot().known == all && unit.snapshot().sw == image(all).sw);
    auto bad = image(all);
    bad.known = 0x0800; // TOP is not a condition bit
    CHECK(unit.restore(bad) == S::bad_status && unit.snapshot().known == all);
    CHECK(host.fnstsw(read_sw, word) == ok && word == image(all).sw);
}

// Saving and restoring an image cannot turn backing bits into known ones.
void image_round_trip() {
    for (unsigned n = 0; n != 16; ++n) {
        Unit first, second;
        CHECK(first.restore(image(subset(n))) == ok);
        CHECK(second.restore(first.snapshot()) == ok);
        CHECK(second.snapshot().known == subset(n) && second.snapshot().sw == image(0).sw);
        second.forget_conditions();
        CHECK(second.snapshot().known == 0 && second.snapshot().sw == image(0).sw);
        CHECK(first.snapshot().known == subset(n));
    }
    Unit unit;
    CHECK(unit.restore(image(all)) == ok && unit.select_precision53() == ok);
    CHECK(unit.snapshot().known == 0);
}

// The generated sequence: a refusal leaves EAX and the budget as they were.
bool transfer(integer::Machine& m, Unit& unit) {
    integer::Step s(m, read_sw.va, read_sw.length);
    u16 word{};
    if (unit.with_memory(m.ram).fnstsw(read_sw, word) != ok) return false;
    s.put(0, 2, word);
    s.retire();
    return true;
}
void guest_ax() {
    integer::Machine m{std::span<const integer::CallEdge>{}, 0x1000, 0x2000, 0x2000, 0x5000, 7};
    m.regs.gpr.fill(0xcc);
    Unit unit;
    // An unmasked pending exception does not block the nonwaiting store.
    auto x = image(static_cast<u16>(all & ~c2));
    x.cw = 0x037e;
    x.sw |= 0x8081;
    CHECK(unit.restore(x) == ok);
    CHECK(!transfer(m, unit) && m.regs.gpr[0] == 0xcc && m.regs.gpr[1] == 0xcc && m.remaining == 7);
    x.known = all;
    x.fip = 0x1234;
    CHECK(unit.restore(x) == ok && transfer(m, unit));
    CHECK(m.regs.gpr[0] == 0x81 && m.regs.gpr[1] == 0xe7); // little endian 0xe781
    CHECK(m.regs.gpr[2] == 0xcc && m.regs.gpr[3] == 0xcc && m.remaining == 6);
    const auto after = unit.snapshot();
    CHECK(after.sw == x.sw && after.cw == x.cw && after.occupied == x.occupied && after.fip == x.fip);
    CHECK(!unit.fip_site() && after.known == 0);
    CHECK(!transfer(m, unit) && m.regs.gpr[0] == 0x81 && m.remaining == 6);
}
} // namespace

int main() {
    every_form();
    rounded_store();
    refusals_keep_knowledge();
    image_round_trip();
    guest_ax();
}
