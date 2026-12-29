// Synthetic scalar inputs and private RAM. No executable, listing or client data.
#include "carry_ring.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
using whole::rcr_mem;
using whole::rcr_reg;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "CarryRing:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr u32 pc = 0x1234, page = 0x7000, split = page + GuestMemory::page_size - 2;
constexpr unsigned cf = 0x200, of = 0x20b;
constexpr Site setup{0, 0, Site::whole_instruction};
using Rights = GuestMemory::Rights;
using Access = GuestMemory::Access;

Machine fresh() { return Machine({}, 0x1000, 0x2000, page, page + 0x2000, 32); }

bool same(const Registers& a, const Registers& b, unsigned ignore_backing = flags_end) {
    if (a.gpr != b.gpr || a.gpr_known != b.gpr_known) return false;
    for (unsigned f = flags_base; f < flags_end; ++f) {
        if (a.known.defined(f) != b.known.defined(f)) return false;
        if (f != ignore_backing && a.flags[f - flags_base] != b.flags[f - flags_base]) return false;
    }
    return true;
}

template<class F>
void refused(Machine& m, Stop reason, F f, Status memory = Status::ok) {
    const auto before = m.regs;
    const auto budget = m.remaining;
    const auto owner = m.opaque_owner();
    try {
        Step s(m, pc, 3);
        f(s);
        s.retire();
    } catch (const Fault& fault) {
        CHECK(fault.reason == reason && fault.pc == pc && fault.memory == memory);
        CHECK(m.remaining == budget && same(m.regs, before) && m.opaque_owner() == owner);
        return;
    }
    CHECK(false);
}

template<unsigned size>
void numeric(Word input) {
    constexpr unsigned bits = size * 8, dst = size == 1 ? 1 : 0;
    for (unsigned raw : {0u, 1u, 2u, 7u, 8u, 9u, 10u, 16u, 17u, 18u, 27u, 31u, 32u, 33u, 34u, 255u}) {
        for (unsigned carry : {0u, 1u}) {
            auto m = fresh();
            Step seed(m, pc, 3);
            seed.invalidate_volatile();
            seed.put(dst, size, input);
            seed.set_flag(cf, carry);
            seed.set_flag(of, 1);
            if (carry == 0) seed.invalidate(of);
            seed.set_flag(0x204, 1); seed.invalidate(0x204); // stale AF, known PF and DF
            seed.set_flag(0x202, 1); seed.set_flag(0x20a, 1);
            seed.retire();
            const auto budget = m.remaining;
            auto expected = m.regs;
            Step s(m, pc, 3);
            rcr_reg<size>(s, dst, raw);
            CHECK(same(m.regs, expected) && m.remaining == budget);
            s.retire();

            // Independent coordinate oracle: each output bit (including CF) is
            // projected directly onto its original position, with no wide shifts.
            const unsigned masked = raw % 32;
            const auto bit = [&](unsigned output_bit) -> Word {
                const auto source = (output_bit + masked) % (bits + 1);
                return source == bits ? carry : ((input >> source) & 1u);
            };
            Word value = 0;
            for (unsigned i = 0; i < bits; ++i) value |= bit(i) << i;
            for (unsigned i = 0; i < size; ++i) expected.gpr[dst + i] = u8(value >> (8 * i));
            expected.flags[cf - flags_base] = u8(bit(bits));
            if (masked == 1) {
                expected.known.define(of);
                expected.flags[of - flags_base] = u8(bit(bits - 1) ^ bit(bits - 2));
            } else if (masked != 0) {
                expected.known.invalidate(of);
            }
            CHECK(same(m.regs, expected, masked > 1 ? of : flags_end));
            CHECK(m.remaining == budget - 1);
            if (masked > 1) refused(m, Stop::undefined_flag, [](Step& f) { (void)f.flag(of); });
        }
    }
}

template<unsigned size>
void identity_unknown(unsigned raw, bool masked_zero) {
    auto m = fresh();
    Step seed(m, pc, 3);
    seed.put(8, size, 0xbdf17c93u);
    seed.set_flag(cf, 1); seed.invalidate(cf); // stale one is not numeric input
    seed.set_flag(of, 1);
    seed.retire();
    auto expected = m.regs;
    if (!masked_zero) expected.known.invalidate(of);
    const auto budget = m.remaining;
    Step s(m, pc, 3);
    rcr_reg<size>(s, 8, raw);
    s.retire();
    CHECK(m.remaining == budget - 1 && same(m.regs, expected, masked_zero ? flags_end : of));
    refused(m, Stop::undefined_flag, [](Step& f) { (void)f.flag(cf); });
    refused(m, Stop::undefined_flag, [](Step& f) { rcr_reg<size>(f, 8, 1); });
}

void register_faults_and_alias() {
    auto m = fresh();
    Step seed(m, pc, 3);
    seed.invalidate_volatile();
    seed.put(1, 1, 0x81); // AH alone is numeric
    seed.set_flag(cf, 1);
    seed.retire();
    for (unsigned n : {0u, 1u, 32u}) {
        refused(m, Stop::undefined_gpr, [=](Step& s) { rcr_reg<2>(s, 0, n); });
    }
    refused(m, Stop::undefined_gpr, [](Step& s) { rcr_reg<1>(s, 1, s.reg(4, 1)); });
    Step alias(m, pc, 3);
    alias.put(4, 4, 0x80000001u);
    rcr_reg<4>(alias, 4, alias.reg(4, 1)); // snapshot CL before writing ECX
    alias.retire();
    Step view(m, pc, 3);
    CHECK(view.reg(4, 4) == 0xc0000000u && view.flag(cf) == 1 && view.flag(of) == 0);

    constexpr ImportDefinition def{0x1100, 0x1130, 0x3000, 12};
    Step(m, def.load_pc, 6).retire_import(def);
    for (unsigned n : {0u, 1u, 32u}) {
        refused(m, Stop::unsupported, [=](Step& s) { rcr_reg<4>(s, 12, n); });
        refused(m, Stop::unsupported, [=](Step& s) { rcr_reg<1>(s, 13, n); });
    }
    CHECK(Step(m, pc, 3).holds_import(def));
    Step other(m, pc, 3);
    rcr_reg<1>(other, 1, 1);
    other.retire();
    CHECK(Step(m, pc, 3).holds_import(def));
}

u32 word(Machine& m, u32 ea) {
    u32 value = 0;
    CHECK(m.ram.load(setup, ea, value) == Status::ok);
    return value;
}

void memory() {
    constexpr std::array<u8, 2> high{0, 0x80};
    for (auto rights : {Rights::read, Rights::read_write}) {
        auto m = fresh();
        CHECK(m.ram.map_page(setup, page, Rights::read_write) == Status::ok);
        CHECK(m.ram.map_page(setup, page + GuestMemory::page_size, rights, high) == Status::ok);
        CHECK(m.ram.store(setup, split, u16{1}) == Status::ok);
        const auto rotate = [](Step& s) { rcr_mem<4>(s, split, 1); };
        refused(m, Stop::undefined_flag, rotate);
        CHECK(word(m, split) == 0x80000001u);
        Step seed(m, pc, 3);
        seed.set_flag(cf, 0);
        seed.retire();
        if (rights == Rights::read) {
            // A count of zero still checks write access to the entire destination.
            for (unsigned count : {0u, 1u, 32u}) {
                refused(m, Stop::memory, [=](Step& s) { rcr_mem<4>(s, split, count); }, GuestMemory::denied);
                const auto f = m.ram.last_fault();
                CHECK(f && f->access == Access::store && f->site.va == pc && f->address == split &&
                      f->failed_at == page + GuestMemory::page_size && f->size == 4);
                CHECK(word(m, split) == 0x80000001u);
            }
        } else {
            const auto budget = m.remaining;
            Step s(m, pc, 3);
            rotate(s);
            CHECK(word(m, split) == 0x80000001u && m.remaining == budget);
            s.retire();
            Step view(m, pc, 3);
            CHECK(word(m, split) == 0x40000000u && view.flag(cf) == 1 && view.flag(of) == 1);
            CHECK(m.remaining == budget - 1);
        }
    }
    auto m = fresh();
    const auto load = [](Step& s) { rcr_mem<2>(s, page, 0); };
    refused(m, Stop::memory, load, GuestMemory::unmapped);
    CHECK(m.ram.map_page(setup, page, Rights::read_write) == Status::ok);
    CHECK(m.ram.store(setup, page, u32{0x9e03815a}) == Status::ok);
    Step setup_flags(m, pc, 3);
    setup_flags.set_flag(cf, 1);
    setup_flags.retire();
    Step byte(m, pc, 3);
    rcr_mem<1>(byte, page + 1, 1);
    byte.retire();
    CHECK(word(m, page) == 0x9e03c05au);
    Step half(m, pc, 3);
    rcr_mem<2>(half, page + 1, 1);
    half.retire();
    CHECK(word(m, page) == 0x9e81e05au);
    constexpr std::array<u8, 1> prefix{0x35};
    CHECK(m.ram.store_partial(setup, page, prefix, 2) == Status::ok);
    refused(m, Stop::memory, load, GuestMemory::uninitialized);
    const auto fault = m.ram.last_fault();
    CHECK(fault && fault->failed_at == page + 1 && fault->access == Access::load);
    CHECK(m.ram.map_page(setup, 0xfffff000u, Rights::read_write) == Status::ok);
    refused(m, Stop::memory, [](Step& s) { rcr_mem<2>(s, 0xffffffffu, 0); }, GuestMemory::wrap);
    m.remaining = 0;
    refused(m, Stop::exhausted, load);
}
} // namespace

int main() {
    numeric<1>(0xa6u); numeric<2>(0x911bu); numeric<4>(0x96d0b72fu);
    numeric<4>(0x40000001u); numeric<4>(0x80000000u); // opposite sign and low bit for CF versus OF
    identity_unknown<4>(32, true);
    identity_unknown<1>(9, false);
    identity_unknown<2>(17, false);
    register_faults_and_alias();
    memory();
}
