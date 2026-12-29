// HeaderStep behaviour over whichever observed_header_fields.hpp is on the include path: the
// synthetic table, or the generated one. No translated client operation is linked or called.
#include "header_access.hpp"

#include <cstdio>

using namespace whole;

namespace {

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); return 1; } } while (false)

constexpr auto& rows = header_detail::observed;
constexpr unsigned zero_flag = 518;
constexpr Word budget = 3;
constexpr u32 scratch = 0x11223344, old_ecx = 0x55667788;
constexpr u8 decoy = 0xa5;

enum class Outcome { value, unmapped, exhausted, other };

void set_register(Client& m, unsigned off, u32 value) {
    for (unsigned i = 0; i < 4; ++i) m.regs.gpr[off + i] = u8(value >> (8 * i));
}

u32 get_register(const Client& m, unsigned off) {
    u32 value = 0;
    for (unsigned i = 0; i < 4; ++i) value |= u32(m.regs.gpr[off + i]) << (8 * i);
    return value;
}

// Built in place: Client need not be movable.
struct Fixture : Client {
    explicit Fixture(u32 eax) : Client(std::span<const CallEdge>{}, 0x401000, 0x480000, 0x100000, 0x200000, budget) {
        set_register(*this, 0, eax);
        set_register(*this, 4, old_ecx);
    }
};

// Same order as a generated compare/load: provisional effects first, then the read, then retirement.
Outcome run(Client& m, u32 pc, Word displacement, unsigned width, bool wrap = true) {
    try {
        HeaderStep s(m, pc, 7);
        s.set_flag(zero_flag, 1);
        s.put(4, 4, scratch);
        const Word address = wrap ? add(s.reg(0, 4), displacement, 32) : s.reg(0, 4) + displacement;
        s.put(0, 4, s.load(address, width));
        s.retire();
        return Outcome::value;
    } catch (const Fault& fault) {
        if (fault.pc != pc) return Outcome::other;
        if (fault.reason == Stop::exhausted) return Outcome::exhausted;
        return fault.reason == Stop::memory && fault.memory == GuestMemory::unmapped ? Outcome::unmapped : Outcome::other;
    }
}

// Every field page is readable RAM holding different bytes, so any fallback would succeed visibly.
bool add_decoys(Client& m) {
    std::array<u8, GuestMemory::page_size> bytes{};
    bytes.fill(decoy);
    for (const auto& row : rows) {
        const auto status = m.ram.map_page(Site{row.pc, 0, Site::whole_instruction}, row.va & ~0xfffu,
                                           GuestMemory::Rights::read_write, bytes);
        if (status != Status::ok && status != GuestMemory::alias) return false;
    }
    return true;
}

bool untouched(const Client& m, u32 eax) {
    return get_register(m, 0) == eax && get_register(m, 4) == old_ecx &&
           !m.regs.known.defined(zero_flag) && m.remaining == budget;
}

int exercise(bool decoys) {
    for (const auto& row : rows) {
        constexpr u32 disp = 0x40;
        const u32 base = row.va - disp;

        // Correct dynamic address, including one that is only correct after 32-bit wrap.
        for (const u32 eax : {base, u32(0), UINT32_MAX}) {
            Fixture m(eax);
            CHECK(!decoys || add_decoys(m));
            const auto refusals = m.ram.last_fault().has_value();
            CHECK(run(m, row.pc, u32(row.va - eax), row.width) == Outcome::value);
            CHECK(get_register(m, 0) == row.value && get_register(m, 4) == scratch);
            CHECK(m.regs.known.defined(zero_flag) && m.remaining == budget - 1);
            CHECK(m.ram.last_fault().has_value() == refusals);
        }

        // Wrong base register, address, width or site: a stop at this PC with nothing retired.
        for (const u32 delta : {1u, 2u, 4u, 0x1000u, 0x80000000u, 0u - 1u, 0u - 2u, 0u - 4u, 0u - base}) {
            if (!delta) continue;
            Fixture m(base + delta);
            CHECK(!decoys || add_decoys(m));
            const auto refusals = m.ram.last_fault().has_value();
            CHECK(run(m, row.pc, disp, row.width) == Outcome::unmapped);
            CHECK(untouched(m, base + delta));
            // The refusal is the header rule itself, not a guest RAM access that happened to fail.
            CHECK(m.ram.last_fault().has_value() == refusals);
        }
        for (const unsigned width : {0u, 1u, 2u, 3u, 4u, 8u}) {
            if (width == row.width) continue;
            Fixture m(base);
            CHECK(!decoys || add_decoys(m));
            CHECK(run(m, row.pc, disp, width) == Outcome::unmapped && untouched(m, base));
        }
        for (const auto& other : rows) {
            if (other.pc == row.pc || (other.va == row.va && other.width == row.width)) continue;
            Fixture m(base);
            CHECK(!decoys || add_decoys(m));
            CHECK(run(m, other.pc, disp, row.width) == Outcome::unmapped && untouched(m, base));
        }
        {
            Fixture m(base);
            CHECK(!decoys || add_decoys(m));
            CHECK(run(m, row.pc + 1, disp, row.width) == Outcome::unmapped && untouched(m, base));
            // An address that missed its 32-bit wrap must not alias the field.
            CHECK(run(m, row.pc, disp + (Word{1} << 32), row.width, false) == Outcome::unmapped && untouched(m, base));
            m.remaining = 0;
            CHECK(run(m, row.pc, disp, row.width) == Outcome::exhausted);
            CHECK(get_register(m, 0) == base && m.remaining == 0);
        }
    }
    return 0;
}

}  // namespace

int main() {
    if (exercise(false)) return 1;
    return exercise(true);
}
