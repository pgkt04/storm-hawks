#include "flag_pair.hpp"

#include <array>
#include <cstdio>
#include <optional>
#include <span>

using namespace pcode;
using namespace pcode::integer;
using whole::FlagProfile;
namespace ef = whole::eflags;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed check on line %d\n", __LINE__); return 1; } } while (0)

namespace {

constexpr u32 pc = 0x1000, stack_page = 0x3000, top = stack_page + 0x100, marker = 0xdeadbeef;
constexpr Site setup{pc, 1, Site::whole_instruction};
constexpr FlagProfile usual{true, 0};
using Rights = GuestMemory::Rights;

struct Client : Machine {
    using Machine::Machine;
    std::optional<FlagProfile> flag_profile{};
};

struct Fixture {
    Client m{std::span<const CallEdge>{}, 0x1000, 0x2000, 0x2000, 0x5000, 100};

    explicit Fixture(std::optional<FlagProfile> profile = usual, u32 stack = top) {
        m.flag_profile = profile;
        put_esp(stack);
    }
    void put_esp(u32 value) {
        for (unsigned i = 0; i < 4; ++i) m.regs.gpr[esp + i] = u8(value >> (8 * i));
    }
    u32 get_esp() const {
        u32 value = 0;
        for (unsigned i = 0; i < 4; ++i) value |= u32{m.regs.gpr[esp + i]} << (8 * i);
        return value;
    }
    bool map(u32 page = stack_page, Rights rights = Rights::read_write) {
        return m.ram.map_page(setup, page, rights) == Status::ok;
    }
    bool write(u32 where, u32 value) { return m.ram.store(setup, where, value) == Status::ok; }
    bool holds(u32 where, u32 expected) {
        u32 value = 0;
        return m.ram.load(setup, where, value) == Status::ok && value == expected;
    }
    // Every modelled flag known, with the values in image.
    void flags(u32 image) {
        for (const auto [mask, reg] : ef::bits) {
            m.regs.known.define(reg);
            m.regs.flags[reg - flags_base] = (image & mask) != 0;
        }
    }
    void forget(u32 which) {
        for (const auto [mask, reg] : ef::bits)
            if (which & mask) m.regs.known.invalidate(reg);
    }
    // Known flags must match image; exactly the flags in unknown are unknown.
    bool shows(u32 image, u32 unknown = 0) const {
        for (const auto [mask, reg] : ef::bits) {
            if (m.regs.known.defined(reg) != ((unknown & mask) == 0)) return false;
            if (!(unknown & mask) && (m.regs.flags[reg - flags_base] != 0) != ((image & mask) != 0)) return false;
        }
        return true;
    }
    // The stop reason, provided that registers, flags, validity and budget did not change.
    template<class Run>
    std::optional<Fault> refused(Run run) {
        const auto gpr = m.regs.gpr;
        const auto flag_bytes = m.regs.flags;
        std::array<bool, ef::bits.size()> known{};
        for (std::size_t i = 0; i < known.size(); ++i) known[i] = m.regs.known.defined(ef::bits[i].reg);
        const auto budget = m.remaining;
        try {
            run();
        } catch (const Fault& fault) {
            bool same = gpr == m.regs.gpr && flag_bytes == m.regs.flags && budget == m.remaining && fault.pc == pc;
            for (std::size_t i = 0; i < known.size(); ++i)
                same = same && known[i] == m.regs.known.defined(ef::bits[i].reg);
            if (same) return fault;
        }
        return std::nullopt;
    }
    bool push_stops(Stop reason, u32 mask = 0, Status memory = Status::ok) {
        const auto fault = refused([&] { whole::op_pushfd(m, pc, mask); });
        return fault && fault->reason == reason && fault->memory == memory;
    }
    bool pop_stops(Stop reason, u32 mask = 0, Status memory = Status::ok) {
        const auto fault = refused([&] { whole::op_popfd(m, pc, mask); });
        return fault && fault->reason == reason && fault->memory == memory;
    }
};

int push_image() {
    for (const auto [mask, reg] : ef::bits) {
        Fixture f;
        CHECK(f.map());
        f.flags(mask);
        whole::op_pushfd(f.m, pc, 0);
        CHECK(f.holds(top - 4, mask | 2) && f.get_esp() == top - 4 && f.shows(mask) && f.m.remaining == 99);
        CHECK(f.m.regs.flags[reg - flags_base] == 1);
    }
    Fixture f(FlagProfile{true, 3});
    CHECK(f.map());
    f.flags(0);
    whole::op_pushfd(f.m, pc, 0);
    CHECK(f.holds(top - 4, 0x3002));
    return 0;
}

int push_unknown() {
    {
        Fixture f;
        CHECK(f.map() && f.write(top - 4, marker));
        f.flags(0x246);
        f.forget(ef::af);
        CHECK(f.push_stops(Stop::undefined_flag) && f.holds(top - 4, marker));
        whole::op_pushfd(f.m, pc, ef::af);
        CHECK(f.holds(top - 4, 0x246) && f.shows(0x246, ef::af));
    }
    {   // An unknown flag's stale register byte must not leak into the word.
        Fixture f;
        CHECK(f.map());
        f.flags(0x202 | ef::af);
        f.forget(ef::af);
        whole::op_pushfd(f.m, pc, ef::af);
        CHECK(f.holds(top - 4, 0x202));
    }
    {   // A known flag contradicts the proof behind the mask: never overwrite it with 0.
        Fixture f;
        CHECK(f.map() && f.write(top - 4, marker));
        f.flags(0x202 | ef::af);
        CHECK(f.push_stops(Stop::unsupported, ef::af) && f.holds(top - 4, marker));
        whole::op_pushfd(f.m, pc, 0);
        CHECK(f.holds(top - 4, 0x212) && f.shows(0x212));
    }
    for (const auto [mask, reg] : ef::bits) {
        Fixture f;
        CHECK(f.map() && f.write(top - 4, marker));
        f.flags(0x202);
        f.m.regs.known.invalidate(reg);
        CHECK(f.push_stops(Stop::undefined_flag) && f.holds(top - 4, marker));
        f.forget(ef::af);
        // Excusing AF does not excuse any other flag.
        if (mask != ef::af) CHECK(f.push_stops(Stop::undefined_flag, ef::af) && f.holds(top - 4, marker));
        if (!(mask & ef::status)) CHECK(f.push_stops(Stop::unsupported, mask));
    }
    return 0;
}

int pop_rules() {
    for (const auto [mask, reg] : ef::bits) {
        if (mask & (ef::tf | ef::ac | ef::interrupt | ef::vif | ef::vip)) continue;
        Fixture f;
        CHECK(f.map() && f.write(top, mask));
        f.flags(0);
        whole::op_popfd(f.m, pc, 0);
        CHECK(f.shows(mask) && f.get_esp() == top + 4 && f.m.remaining == 99 && f.holds(top, mask));
        CHECK(f.m.regs.flags[reg - flags_base] == 1);
    }
    {   // IF, IOPL, VM, VIF, VIP and reserved bits are not writable here, in either direction.
        constexpr u32 ignored = 0xffdbb22au;
        Fixture f;
        CHECK(f.map() && f.write(top, ignored));
        f.flags(0);
        whole::op_popfd(f.m, pc, 0);
        CHECK(f.shows(0));
        f.put_esp(top);
        CHECK(f.write(top, 0));
        f.flags(ef::interrupt | ef::vif | ef::vip);
        whole::op_popfd(f.m, pc, 0);
        CHECK(f.shows(ef::interrupt | ef::vif | ef::vip));
    }
    {   // IOPL 3 makes IF writable.
        Fixture f(FlagProfile{true, 3});
        CHECK(f.map() && f.write(top, 0));
        f.flags(ef::interrupt);
        whole::op_popfd(f.m, pc, 0);
        CHECK(f.shows(0));
    }
    for (const u32 before : {0u, ef::id}) {
        Fixture f(FlagProfile{false, 0});
        CHECK(f.map() && f.write(top, before ^ ef::id));
        f.flags(before);
        whole::op_popfd(f.m, pc, 0);
        CHECK(f.shows(before));
    }
    for (const u32 trap : {ef::tf, ef::ac}) {
        Fixture f;
        CHECK(f.map() && f.write(top, 0x202 | trap));
        f.flags(0x202);
        CHECK(f.pop_stops(Stop::unsupported));
    }
    {   // An unknown bit stays unknown whatever the word says, and other bits are still loaded.
        Fixture f;
        CHECK(f.map() && f.write(top, 0x202 | ef::af | ef::cf));
        f.flags(0x202);
        CHECK(f.pop_stops(Stop::unsupported, ef::id));
        whole::op_popfd(f.m, pc, ef::af);
        CHECK(f.shows(0x202 | ef::cf, ef::af));
    }
    {   // POPFD does not read the old flags, so it is a way to define them.
        Fixture f;
        CHECK(f.map() && f.write(top, 0x246));
        whole::op_popfd(f.m, pc, 0);
        CHECK(f.shows(0x246, ef::interrupt | ef::vif | ef::vip));
    }
    return 0;
}

int memory() {
    {   // The word below the page is not mapped; the word at ESP would be.
        Fixture f(usual, stack_page);
        CHECK(f.map());
        f.flags(0x202);
        CHECK(f.push_stops(Stop::memory, 0, GuestMemory::unmapped));
    }
    {
        Fixture f;
        CHECK(f.map(stack_page, Rights::read));
        f.flags(0x202);
        CHECK(f.push_stops(Stop::memory, 0, GuestMemory::denied) && f.holds(top - 4, 0));
    }
    {   // Two bytes in a read-only page: nothing may reach the writable one.
        Fixture f(usual, stack_page + 2);
        CHECK(f.map() && f.map(stack_page - 4096, Rights::read) && f.write(stack_page, marker));
        f.flags(0x202);
        CHECK(f.push_stops(Stop::memory, 0, GuestMemory::denied) && f.holds(stack_page, marker));
    }
    {   // Unaligned words across two good pages round-trip.
        Fixture f(usual, stack_page + 2);
        CHECK(f.map() && f.map(stack_page - 4096));
        f.flags(0x202 | ef::id);
        whole::op_pushfd(f.m, pc, 0);
        CHECK(f.holds(stack_page - 2, 0x202 | ef::id));
        f.flags(0x202);
        whole::op_popfd(f.m, pc, 0);
        CHECK(f.shows(0x202 | ef::id) && f.get_esp() == stack_page + 2);
    }
    {
        Fixture f(usual, stack_page + 4094);
        CHECK(f.map());
        f.flags(0x202);
        CHECK(f.pop_stops(Stop::memory, 0, GuestMemory::unmapped));
    }
    {
        Fixture f;
        CHECK(f.map(stack_page, Rights::write));
        f.flags(0x202);
        CHECK(f.pop_stops(Stop::memory, 0, GuestMemory::denied));
    }
    return 0;
}

int setup_rules() {
    for (const std::optional<FlagProfile> profile : {std::optional<FlagProfile>{}, std::optional{FlagProfile{true, 4}}}) {
        Fixture f(profile);
        CHECK(f.map() && f.write(top, 0x202));
        f.flags(0x202);
        CHECK(f.push_stops(Stop::unsupported) && f.pop_stops(Stop::unsupported));
    }
    {
        Fixture f;
        CHECK(f.map() && f.write(top, 0x202));
        f.flags(0x202);
        f.m.remaining = 0;
        CHECK(f.push_stops(Stop::exhausted) && f.pop_stops(Stop::exhausted));
    }
    Fixture f;
    for (const u32 bad : {0x200u, 0x202u | ef::cf, 0x202u | ef::tf, 0x202u | ef::ac, 0x202u | ef::vif, 0x202u | ef::vip,
                          0x20202u, 0x1202u, 0x20au, 0x80000202u})
        CHECK(!whole::define_system_flags(f.m.regs, usual, bad));
    CHECK(!whole::define_system_flags(f.m.regs, FlagProfile{true, 4}, 0x202));
    for (const auto [mask, reg] : ef::bits) CHECK(mask != 0 && !f.m.regs.known.defined(reg));
    CHECK(whole::define_system_flags(f.m.regs, usual, 0x202 | ef::id));
    CHECK(f.shows(0x202 | ef::id, ef::status));
    return 0;
}

// The ID test on synthetic words: the difference depends only on the guest capability, and an
// unknown AF gives the same answer as either known value.
int id_toggle() {
    for (const bool writable : {false, true})
        for (const u32 initial : {0x202u, 0x246u, 0x246u | ef::id, 0x246u | ef::af})
            for (const u32 unknown : {0u, ef::af}) {
                Fixture f(FlagProfile{writable, 0});
                CHECK(f.map());
                f.flags(initial);
                f.forget(unknown);
                u32 first = 0, second = 0;
                whole::op_pushfd(f.m, pc, unknown);
                CHECK(f.m.ram.load(setup, top - 4, first) == Status::ok && f.write(top - 4, first ^ ef::id));
                whole::op_popfd(f.m, pc, unknown);
                CHECK(f.shows(writable ? initial ^ ef::id : initial, unknown));
                whole::op_pushfd(f.m, pc, unknown);
                CHECK(f.m.ram.load(setup, top - 4, second) == Status::ok);
                CHECK((first ^ second) == (writable ? ef::id : 0));
                CHECK(f.write(top - 4, first));
                whole::op_popfd(f.m, pc, unknown);
                CHECK(f.shows(initial, unknown) && f.get_esp() == top);
            }
    return 0;
}

}  // namespace

int main() {
    if (push_image() || push_unknown() || pop_rules() || memory() || setup_rules() || id_toggle()) return 1;
    std::puts("flag pair: ok");
    return 0;
}
