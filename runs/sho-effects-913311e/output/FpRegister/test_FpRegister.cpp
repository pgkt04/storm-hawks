#include "x87_unit.hpp"
#include "integer/machine.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <limits>
#include <utility>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using U64 = std::uint64_t;
constexpr U64 jbit = U64{1} << 63;
constexpr Status ok = Status::ok;
constexpr u16 whole_op = Site::whole_instruction;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); return false; } } while (false)

enum class Op : unsigned { exchange, push, store, pop, negate, absolute };
constexpr std::array ops{Op::exchange, Op::push, Op::store, Op::pop, Op::negate, Op::absolute};
constexpr Insn insn(Op op) { return {0x401020u + 2u * static_cast<unsigned>(op), 2}; }
Status apply(Unit::Host& h, Op op, unsigned i, u16 fip) {
    const auto x = insn(op);
    switch (op) {
    case Op::exchange: return h.fxch(x, fip, i);
    case Op::push:     return h.fld_st(x, fip, i);
    case Op::store:    return h.fst_st(x, fip, i);
    case Op::pop:      return h.fstp_st(x, fip, i);
    case Op::negate:   return h.fchs(x, fip);
    case Op::absolute: return h.fabs(x, fip);
    }
    return FpStack::unsupported_shape;
}
F80 ext(u16 exp_sign, U64 sig) {
    F80 v{};
    for (unsigned j = 0; j < 8; ++j) v.bytes[j] = static_cast<u8>(sig >> (j * 8));
    v.bytes[8] = static_cast<u8>(exp_sign);
    v.bytes[9] = static_cast<u8>(exp_sign >> 8);
    return v;
}
Image seed(unsigned t, unsigned tags) {
    Image a{};
    constexpr u16 pc[]{0x0000, 0x0200, 0x0300};
    a.cw = static_cast<u16>(0x007f | pc[t % 3] | ((tags & 3u) << 10));
    const unsigned sticky = tags >> 2;
    const unsigned cc = ((tags & 7u) << 8) | ((tags & 8u) << 11);
    a.sw = static_cast<u16>((t << 11) | cc | sticky | ((sticky & 1u) && (t & 1u) ? 0x40u : 0u));
    a.fip = 0x405540; a.occupied = static_cast<u8>(tags);
    for (unsigned p = 0; p < 8; ++p) {
        const U64 sig = 0x41008102037ull * (p + 1);
        // Empty lanes carry distinct unnormal poison; they are not operands.
        a.physical[p] = ext(static_cast<u16>(0xb800u + p), (tags & (1u << p)) ? jbit | sig : sig);
    }
    return a;
}
bool same(const Image& a, const Image& b) {
    if (a.cw != b.cw || a.sw != b.sw || a.occupied != b.occupied || a.fip != b.fip) return false;
    for (unsigned j = 0; j < 8; ++j) if (a.physical[j].bytes != b.physical[j].bytes) return false;
    return true;
}
bool at(std::optional<Site> actual, Site expected) {
    return actual && actual->va == expected.va && actual->length == expected.length && actual->op == expected.op;
}

// Work in LOGICAL order for the oracle, including stale slot contents, rather
// than implementing the host's in-place updates of one or two physical slots.
bool ring() {
    Unit unit; GuestMemory ram; auto h = unit.with_memory(ram);
    for (unsigned t = 0; t < 8; ++t) for (unsigned tags = 0; tags < 256; ++tags) {
        const auto before = seed(t, tags);
        for (Op op : ops) for (unsigned i = 0; i < ((op == Op::absolute || op == Op::negate) ? 1u : 8u); ++i) {
            std::array<F80, 8> lanes;
            std::array<bool, 8> present;
            for (unsigned k = 0; k < 8; ++k) {
                const auto p = (t + k) % 8;
                lanes[k] = before.physical[p]; present[k] = (tags & (1u << p)) != 0;
            }
            const bool full = op == Op::push && present[7];
            const bool missing = op == Op::push ? !present[i] : !present[0] || (op == Op::exchange && !present[i]);
            CHECK(unit.restore(before) == ok);
            // Exercise both architectural-instruction and explicit COPY site provenance.
            const u16 fip = op == Op::push && i % 2 == 0 ? whole_op : 0;
            const auto status = apply(h, op, i, fip);
            if (full || missing) {
                CHECK((full && status == FpStack::stack_overflow) || (missing && status == FpStack::stack_underflow));
                CHECK(same(unit.snapshot(), before) && !unit.fip_site());
                CHECK(at(unit.last_fault_site(), insn(op).at(whole_op)));
                continue;
            }
            CHECK(status == ok);
            unsigned new_top = t;
            if (op == Op::push) {
                const F80 old = lanes[i];
                std::rotate(lanes.rbegin(), lanes.rbegin() + 1, lanes.rend());
                std::rotate(present.rbegin(), present.rbegin() + 1, present.rend());
                lanes[0] = old; present[0] = true; new_top = (t + 7) % 8;
            } else if (op == Op::store || op == Op::pop) {
                lanes[i] = lanes[0]; present[i] = true;
                if (op == Op::pop) {
                    present[0] = false;
                    std::rotate(lanes.begin(), lanes.begin() + 1, lanes.end());
                    std::rotate(present.begin(), present.begin() + 1, present.end());
                    new_top = (t + 1) % 8;
                }
            } else if (op == Op::exchange) {
                if (i) std::swap(lanes[0], lanes[i]);
            } else {
                // Every live seed value is negative; both operations make it positive.
                lanes[0].bytes[9] = 0x38u;
            }
            auto want = before;
            want.sw = static_cast<u16>((before.sw & ~0x3a00u) | (new_top << 11));  // TOP and C1 only
            want.fip = insn(op).va; want.occupied = 0;
            for (unsigned k = 0; k < 8; ++k) {
                const auto p = (new_top + k) % 8;
                want.physical[p] = lanes[k];
                if (present[k]) want.occupied |= static_cast<u8>(1u << p);
            }
            CHECK(same(unit.snapshot(), want));
            CHECK(at(unit.fip_site(), insn(op).at(fip)) && !unit.last_fault_site());
        }
    }
    CHECK(!ram.last_fault());
    return true;
}

bool payloads() {
    Unit unit; GuestMemory ram; auto h = unit.with_memory(ram);
    struct Magnitude { u16 exp; U64 sig; };
    constexpr Magnitude values[]{
        {0, 0}, {0, 0x4000000001234567ull}, {1, jbit}, {0x4123, jbit | 0x123456789abcdefull},
        {0x7fff, jbit}, {0x7fff, 0xc123456789abcdefull}, {0x7fff, jbit | 0x0123456789abcdefull}
    };
    for (auto m : values) for (u16 sign : {u16{0}, u16{0x8000}}) {
        const auto raw = ext(static_cast<u16>(m.exp | sign), m.sig);
        for (auto op : ops) {
            // The store destination is occupied, including in the SNaN case.
            auto before = seed(4, 0x50); before.physical[4] = raw;
            if (!sign) { before.cw &= ~0x003fu; before.sw &= ~0x007fu; }  // unmasked, none pending
            if (op == Op::push) before.physical[6] = raw;
            CHECK(unit.restore(before) == ok && apply(h, op, 2, 0) == ok);
            const auto after = unit.snapshot();
            if (op == Op::negate || op == Op::absolute) {
                const u16 want_sign = (op == Op::negate && !sign) ? 0x8000u : 0u;
                CHECK(after.physical[4].bytes == ext(static_cast<u16>(m.exp | want_sign), m.sig).bytes);
            } else {
                const unsigned p = op == Op::push ? 3 : 6;
                CHECK(after.physical[p].bytes == raw.bytes);
                if (op == Op::exchange) CHECK(after.physical[4].bytes == before.physical[6].bytes);
            }
            CHECK((before.sw & ~0x3a00u) == (after.sw & ~0x3a00u));
        }
    }
    // In a hole-store, distinguish SNaN (payload in high or low fraction bits)
    // from infinity and quiet NaN without changing any payload bits.
    for (auto op : {Op::store, Op::pop}) {
        for (auto sig : {jbit, U64{0xc000000000000001ull}, jbit | 1u, jbit | (U64{1} << 61)}) {
            auto before = seed(0, 1); before.physical[0] = ext(0xffffu, sig);
            CHECK(unit.restore(before) == ok);
            const Status status = apply(h, op, 7, 0);
            if (sig == jbit || (sig >> 62) == 3) {
                CHECK(status == ok && unit.snapshot().physical[7].bytes == before.physical[0].bytes);
                CHECK((unit.snapshot().occupied & 0x80u) != 0);
            } else {
                CHECK(status == FpStatus::unsupported && same(unit.snapshot(), before));
                CHECK(!unit.fip_site() && at(unit.last_fault_site(), insn(op).at(whole_op)));
            }
        }
    }
    return true;
}

bool faults() {
    Unit unit; GuestMemory ram; auto h = unit.with_memory(ram);
    for (auto op : ops) {
        CHECK(apply(h, op, 2, 0) == FpStatus::bad_phase && !unit.initialized() && !unit.fip_site());
        CHECK(at(unit.last_fault_site(), insn(op).at(whole_op)));
    }
    auto pending = seed(0, 5); pending.cw &= ~1u; pending.sw |= 0x8080u;
    CHECK(unit.restore(pending) == ok);
    for (auto op : ops) {
        CHECK(apply(h, op, 2, 0) == FpStatus::pending_exception && same(unit.snapshot(), pending));
        CHECK(!unit.fip_site() && at(unit.last_fault_site(), insn(op).at(whole_op)));
    }
    for (auto op : ops) for (auto bad : {ext(0x0123u, 0x777u), ext(0x8000u, jbit)}) {
        auto a = seed(0, 5); a.physical[op == Op::push || op == Op::exchange ? 2 : 0] = bad;
        CHECK(unit.restore(a) == ok && apply(h, op, 2, 0) == FpStatus::unsupported);
        CHECK(same(unit.snapshot(), a) && !unit.fip_site() && at(unit.last_fault_site(), insn(op).at(whole_op)));
    }
    CHECK(unit.restore(seed(0, 1)) == ok && apply(h, Op::push, 0, whole_op) == ok);
    const auto old = unit.snapshot();
    for (auto op : {Op::exchange, Op::store, Op::pop, Op::negate, Op::absolute}) {
        CHECK(apply(h, op, 0, whole_op) == FpStack::unsupported_shape && same(unit.snapshot(), old));
        CHECK(at(unit.fip_site(), insn(Op::push).at(whole_op)));
        CHECK(at(unit.last_fault_site(), insn(op).at(whole_op)));
    }
    for (auto op : {Op::exchange, Op::push, Op::store, Op::pop}) {
        for (unsigned i : {8u, 255u, 256u, std::numeric_limits<unsigned>::max()}) {
            CHECK(apply(h, op, i, 0) == FpStack::unsupported_shape && same(unit.snapshot(), old));
            CHECK(at(unit.fip_site(), insn(Op::push).at(whole_op)));
            CHECK(at(unit.last_fault_site(), insn(op).at(whole_op)));
        }
    }
    CHECK(apply(h, Op::exchange, 2, 0) == FpStack::stack_underflow && same(unit.snapshot(), old));
    CHECK(at(unit.fip_site(), insn(Op::push).at(whole_op)));
    // Fault is diagnostic only: the next operation starts from the last commit.
    CHECK(apply(h, Op::absolute, 0, 0) == ok && at(unit.fip_site(), insn(Op::absolute).at(0)));
    CHECK(at(unit.last_fault_site(), insn(Op::exchange).at(whole_op)) && !ram.last_fault());
    return true;
}

bool integer_flags() {
    using namespace pcode::integer;
    Machine m({}, 0x401000u, 0x402000u, 0x10000u, 0x20000u, 32u);
    for (unsigned i = flags_base; i < flags_end; ++i) {
        if (i != 0x200 && i != 0x204) m.regs.known.define(i);
        m.regs.flags[i - flags_base] = static_cast<u8>(!(i & 1u));
    }
    const auto entry = m.regs;
    Unit unit; auto h = unit.with_memory(m.ram);
    for (auto op : ops) {
        CHECK(unit.restore(seed(0, 5)) == ok);
        Step s(m, insn(op).va, 2);
        CHECK(apply(h, op, 2, op == Op::push ? whole_op : 0) == ok);
        s.retire();
        CHECK(unit.restore(seed(0, 0)) == ok);
        {
            const auto remaining = m.remaining;
            Step stopped(m, insn(op).va, 2);
            if (apply(h, op, 2, 0) == ok) { stopped.retire(); return false; }
            CHECK(m.remaining == remaining);
        }
        CHECK(m.regs.flags == entry.flags);
        for (unsigned i = flags_base; i < flags_end; ++i) CHECK(m.regs.known.defined(i) == entry.known.defined(i));
        Step consumer(m, 0x401100u, 2);
        CHECK(consumer.flag(0x206) == 1);
        try { (void)consumer.flag(0x200); return false; }
        catch (const Fault& fault) { CHECK(fault.reason == Stop::undefined_flag && fault.pc == 0x401100u); }
    }
    return true;
}
}  // namespace

int main() { return ring() && payloads() && faults() && integer_flags() ? 0 : 1; }
