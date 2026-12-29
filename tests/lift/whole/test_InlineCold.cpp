#include "repe_cmpsb.hpp"

#include <array>
#include <cstdio>
#include <optional>
#include <span>
#include <string_view>

using namespace pcode;
using namespace pcode::integer;
using whole::compare_string_byte;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed check on line %d\n", __LINE__); return 1; } } while (0)

namespace {

constexpr u32 pc = 0x1000, left_page = 0x10000, right_page = 0x20000;
constexpr unsigned ecx = 4, esi = 24, edi = 28;
constexpr unsigned cf = 0x200, pf = 0x202, af = 0x204, zf = 0x206, sf = 0x207, df = 0x20a, of = 0x20b;
constexpr std::array status_flags{cf, pf, af, zf, sf, of};
constexpr Site setup{pc, 2, Site::whole_instruction};
using Rights = GuestMemory::Rights;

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
    void flag(unsigned off, u8 value) {
        m.regs.known.define(off);
        m.regs.flags[off - flags_base] = value;
    }
    bool is(unsigned off, unsigned value) const {
        return m.regs.known.defined(off) && m.regs.flags[off - flags_base] == value;
    }
    void start(u32 count, u32 left, u32 right, u8 direction = 0) {
        put(ecx, count);
        put(esi, left);
        put(edi, right);
        flag(df, direction);
    }
    bool at(u32 count, u32 left, u32 right) const {
        return get(ecx) == count && get(esi) == left && get(edi) == right;
    }
    bool map(u32 page, Rights rights = Rights::read_write) {
        return m.ram.map_page(setup, page, rights) == Status::ok;
    }
    bool bytes(u32 where, std::string_view text) {
        for (char c : text)
            if (m.ram.store(setup, where++, static_cast<u8>(c)) != Status::ok) return false;
        return true;
    }
    // The expected refusal must leave registers, flags, validity and budget alone.
    std::optional<Fault> refused() {
        const auto before = m.regs;
        const auto left = m.remaining;
        try {
            (void)compare_string_byte(m, pc);
        } catch (const Fault& fault) {
            if (before.gpr != m.regs.gpr || before.flags != m.regs.flags || left != m.remaining) return {};
            for (unsigned off = flags_base; off < flags_end; ++off)
                if (before.known.defined(off) != m.regs.known.defined(off)) return {};
            return fault;
        }
        return {};
    }
};

int zero_count() {
    Fixture f;  // no RAM mapped, DF and every status flag unknown
    f.put(esi, 0xffffffff);
    CHECK(!compare_string_byte(f.m, pc));
    CHECK(f.at(0, 0xffffffff, 0) && f.m.remaining == 99 && !f.m.ram.last_fault());
    for (unsigned off : status_flags) CHECK(!f.m.regs.known.defined(off));
    f.flag(zf, 0);
    f.flag(cf, 1);
    CHECK(!compare_string_byte(f.m, pc));
    CHECK(f.is(zf, 0) && f.is(cf, 1));
    f.m.remaining = 0;
    const auto fault = f.refused();
    CHECK(fault && fault->reason == Stop::exhausted && fault->pc == pc);
    return 0;
}

int unknown_direction() {
    Fixture f;
    f.put(ecx, 1);
    const auto fault = f.refused();
    CHECK(fault && fault->reason == Stop::undefined_flag && !f.m.ram.last_fault());
    return 0;
}

int runs() {
    Fixture f;
    CHECK(f.map(left_page) && f.map(right_page));
    CHECK(f.bytes(left_page, "abcd") && f.bytes(right_page, "abcx"));

    // Count expires on an equal byte. Old flags stay visible until completion.
    f.start(3, left_page, right_page);
    f.flag(cf, 1);
    f.flag(zf, 0);
    CHECK(compare_string_byte(f.m, pc) && f.at(2, left_page + 1, right_page + 1));
    CHECK(f.is(cf, 1) && f.is(zf, 0) && !f.m.regs.known.defined(sf));
    CHECK(compare_string_byte(f.m, pc) && !compare_string_byte(f.m, pc));
    CHECK(f.at(0, left_page + 3, right_page + 3) && f.m.remaining == 97);
    CHECK(f.is(zf, 1) && f.is(cf, 0) && f.is(sf, 0) && f.is(of, 0) && f.is(pf, 1) && f.is(af, 0) && f.is(df, 0));

    // A mismatch ends the run with count left; both pointers pass the unequal byte.
    f.start(9, left_page + 2, right_page + 2);
    CHECK(compare_string_byte(f.m, pc) && !compare_string_byte(f.m, pc));
    CHECK(f.at(7, left_page + 4, right_page + 4) && f.is(zf, 0) && f.is(cf, 1));

    // Backward over three equal bytes, then off the mapped page.
    f.start(4, left_page + 2, right_page + 2, 1);
    CHECK(compare_string_byte(f.m, pc) && compare_string_byte(f.m, pc) && f.is(df, 1));
    CHECK(f.at(2, left_page, right_page));
    CHECK(compare_string_byte(f.m, pc) && f.at(1, left_page - 1, right_page - 1));
    const auto fault = f.refused();
    CHECK(fault && fault->reason == Stop::memory && fault->memory == GuestMemory::unmapped);
    CHECK(f.m.ram.last_fault()->address == right_page - 1);
    return 0;
}

int faults() {
    Fixture f;
    f.start(5, left_page + 4094, right_page + 4094);
    f.flag(zf, 0);
    auto fault = f.refused();  // both sides missing: EDI is read first
    CHECK(fault && fault->reason == Stop::memory && f.m.ram.last_fault()->address == right_page + 4094);
    CHECK(f.map(right_page) && f.map(right_page + 4096));
    fault = f.refused();
    CHECK(fault && fault->reason == Stop::memory && f.m.ram.last_fault()->address == left_page + 4094);

    // Two comparisons complete, the third faults, then the instruction resumes.
    CHECK(f.map(left_page));
    CHECK(compare_string_byte(f.m, pc) && compare_string_byte(f.m, pc));
    fault = f.refused();
    CHECK(fault && fault->memory == GuestMemory::unmapped && f.at(3, left_page + 4096, right_page + 4096));
    CHECK(f.m.ram.last_fault()->address == left_page + 4096 && f.is(zf, 0) && f.m.remaining == 98);
    CHECK(f.map(left_page + 4096) && f.bytes(left_page + 4096, "z"));
    CHECK(!compare_string_byte(f.m, pc) && f.at(2, left_page + 4097, right_page + 4097) && f.is(zf, 0));

    CHECK(f.map(0x30000, Rights::write));
    f.start(1, 0x30000, right_page);
    fault = f.refused();
    CHECK(fault && fault->memory == GuestMemory::denied);
    return 0;
}

int budget() {
    Fixture f;
    CHECK(f.map(left_page) && f.map(right_page));
    f.start(UINT32_MAX, left_page, right_page);
    f.m.remaining = 2;
    CHECK(compare_string_byte(f.m, pc) && compare_string_byte(f.m, pc));
    const auto fault = f.refused();  // refused before either read
    CHECK(fault && fault->reason == Stop::exhausted && !f.m.ram.last_fault());
    CHECK(f.at(UINT32_MAX - 2, left_page + 2, right_page + 2));
    return 0;
}

int pointer_wrap() {
    Fixture f;
    CHECK(f.map(0xfffff000) && f.map(0));
    f.start(2, 0xffffffff, 0);
    CHECK(compare_string_byte(f.m, pc) && f.at(1, 0, 1));
    f.start(2, 0, 0xffffffff, 1);
    CHECK(compare_string_byte(f.m, pc) && f.at(1, 0xffffffff, 0xfffffffe));
    return 0;
}

int all_flags() {
    Fixture f;
    CHECK(f.map(left_page) && f.map(right_page));
    for (int left = 0; left < 256; ++left) {
        CHECK(f.m.ram.store(setup, left_page, static_cast<u8>(left)) == Status::ok);
        for (int right = 0; right < 256; ++right) {
            CHECK(f.m.ram.store(setup, right_page, static_cast<u8>(right)) == Status::ok);
            f.start(1, left_page, right_page);
            f.m.remaining = 1;
            CHECK(!compare_string_byte(f.m, pc) && f.at(0, left_page + 1, right_page + 1) && f.m.remaining == 0);
            // Independent definitions over signed integers: flags of [ESI] - [EDI].
            const int low = (left - right + 256) % 256;
            const int exact = (left < 128 ? left : left - 256) - (right < 128 ? right : right - 256);
            unsigned odd = 0;
            for (int rest = low; rest != 0; rest /= 2) odd ^= unsigned(rest % 2);
            CHECK(f.is(cf, left < right) && f.is(zf, left == right) && f.is(sf, low >= 128));
            CHECK(f.is(of, exact < -128 || exact > 127) && f.is(pf, 1 - odd) && f.is(af, left % 16 < right % 16));
        }
    }
    return 0;
}

}  // namespace

int main() {
    for (auto test : {zero_count, unknown_direction, runs, faults, budget, pointer_wrap, all_flags})
        if (test()) return 1;
    return 0;
}
