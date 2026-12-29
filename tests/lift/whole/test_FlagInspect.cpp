#include "compare_service.hpp"
#include "lahf.hpp"

#include <array>
#include <cstdio>
#include <optional>
#include <span>

using namespace pcode;
using namespace pcode::integer;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed check on line %d\n", __LINE__); return 1; } } while (0)

namespace {

constexpr u32 pc = 0x1000;

struct Source {
    unsigned reg;
    u32 bit;
};
// Written out so an error in the shared EFLAGS table is visible.
constexpr std::array<Source, 5> sources{{{0x200, 0x01}, {0x202, 0x04}, {0x204, 0x10}, {0x206, 0x40}, {0x207, 0x80}}};
constexpr std::array<unsigned, 9> unrelated{0x208, 0x209, 0x20a, 0x20b, 0x20d, 0x211, 0x212, 0x213, 0x214};

struct Fixture {
    Machine m{std::span<const CallEdge>{}, 0x1000, 0x2000, 0x2000, 0x5000, 7};

    // Five known source flags; every other flag is unknown and has a nonzero stale byte.
    explicit Fixture(u32 pattern, u8 fill = 0xa5) {
        m.regs.gpr.fill(fill);
        m.regs.flags.fill(0xff);
        for (unsigned i = 0; i < sources.size(); ++i) {
            m.regs.known.define(sources[i].reg);
            m.regs.flags[sources[i].reg - flags_base] = u8((pattern >> i) & 1);
        }
    }
    void run() {
        Step s(m, pc, 1);
        whole::lahf(s);
    }
};

bool same_flags(const Registers& a, const Registers& b) {
    for (unsigned reg = flags_base; reg < flags_end; ++reg)
        if (a.known.defined(reg) != b.known.defined(reg)) return false;
    return a.flags == b.flags;
}

// The stop reason, provided that nothing at all was committed.
std::optional<Stop> refused(Fixture& f) {
    const Registers before = f.m.regs;
    const Word budget = f.m.remaining;
    try {
        f.run();
    } catch (const Fault& fault) {
        if (fault.pc == pc && f.m.regs.gpr == before.gpr && same_flags(f.m.regs, before) && f.m.remaining == budget)
            return fault.reason;
    }
    return std::nullopt;
}

int every_known_pattern() {
    for (const u8 fill : {u8(0x00), u8(0xa5), u8(0xff)}) {
        for (u32 pattern = 0; pattern < 32; ++pattern) {
            Fixture f(pattern, fill);
            Registers expected = f.m.regs;
            u32 ah = 0x02;
            for (unsigned i = 0; i < sources.size(); ++i)
                if (pattern & (1u << i)) ah |= sources[i].bit;
            expected.gpr[1] = u8(ah);
            f.run();
            CHECK(f.m.regs.gpr == expected.gpr);  // AL, the upper half of EAX and all other GPRs included
            CHECK(same_flags(f.m.regs, expected));
            CHECK(f.m.remaining == 6);
        }
    }
    return 0;
}

int literal_images() {
    // Bit order: CF, PF, AF, ZF, SF.
    struct Case { u32 pattern; u8 ah; };
    for (const auto [pattern, ah] : {Case{0, 0x02}, Case{1, 0x03}, Case{2, 0x06}, Case{4, 0x12}, Case{8, 0x42},
                                     Case{16, 0x82}, Case{0b01011, 0x47}, Case{31, 0xd7}}) {
        Fixture f(pattern);
        f.run();
        CHECK(f.m.regs.gpr[1] == ah);
    }
    return 0;
}

int every_unknown_combination() {
    for (u32 missing = 1; missing < 32; ++missing) {
        for (const u32 stale : {0u, 31u}) {  // the byte behind an unknown flag never excuses it
            Fixture f(stale);
            for (unsigned i = 0; i < sources.size(); ++i)
                if (missing & (1u << i)) f.m.regs.known.invalidate(sources[i].reg);
            CHECK(refused(f) == Stop::undefined_flag);
        }
    }
    return 0;
}

int unknown_af_recovers_only_by_definition() {
    Fixture f(0);
    f.m.regs.known.invalidate(0x204);
    CHECK(refused(f) == Stop::undefined_flag);
    CHECK(refused(f) == Stop::undefined_flag);  // a refusal does not define it
    CHECK(!f.m.regs.known.defined(0x204));
    f.m.regs.flags[0x204 - flags_base] = 1;
    f.m.regs.known.define(0x204);
    f.run();
    CHECK(f.m.regs.gpr[1] == 0x12);
    return 0;
}

int unrelated_flags() {
    // Known or unknown, set or clear: OF and the system flags are not inputs.
    for (const unsigned reg : unrelated) {
        for (const u8 value : {u8(0), u8(1)}) {
            Fixture f(0);
            f.m.regs.known.define(reg);
            f.m.regs.flags[reg - flags_base] = value;
            const Registers before = f.m.regs;
            f.run();
            CHECK(f.m.regs.gpr[1] == 0x02 && same_flags(f.m.regs, before));
        }
    }
    return 0;
}

int after_scalar_compare() {
    // The dominant producer clears AF and SF, so a preceding undefined AF is no longer relevant.
    struct Case { u32 left, right; u8 ah; };
    constexpr u32 one = 0x3f800000, two = 0x40000000, quiet_nan = 0x7fc00000;
    for (const auto [left, right, ah] : {Case{one, one, 0x42}, Case{one, two, 0x03}, Case{two, one, 0x02},
                                         Case{quiet_nan, one, 0x47}}) {
        Fixture f(31);
        f.m.regs.known.invalidate(0x204);
        f.m.mxcsr = 0x1f80;
        f.m.xmm[0] = XmmRegister{{{left, 0, 0, 0}}, 15};
        f.m.xmm[1] = XmmRegister{{{right, 0, 0, 0}}, 15};
        CHECK(refused(f) == Stop::undefined_flag);
        Step s(f.m, pc - 3, 3);
        whole::cmp32::reg(f.m, s, pc - 3, whole::cmp32::Op::ucomiss, 0, 1);
        f.run();
        CHECK(f.m.regs.gpr[1] == ah && f.m.remaining == 5);
    }
    return 0;
}

int no_budget() {
    Fixture f(31);
    f.m.remaining = 0;
    CHECK(refused(f) == Stop::exhausted);
    return 0;
}

}  // namespace

int main() {
    return every_known_pattern() || literal_images() || every_unknown_combination() ||
           unknown_af_recovers_only_by_definition() || unrelated_flags() ||
           after_scalar_compare() || no_budget();
}
