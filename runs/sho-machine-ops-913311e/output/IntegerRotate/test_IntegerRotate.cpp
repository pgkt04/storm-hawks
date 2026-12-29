#include "integer_rotate.hpp"

#include <array>
#include <cstdio>
#include <span>

namespace {
using namespace pcode;
using namespace pcode::integer;
using whole::Rotate;
using whole::rotate_reg;

#define CHECK(...) do { if (!(__VA_ARGS__)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #__VA_ARGS__); return false; } } while (false)

constexpr u32 pc = 0x1500;
constexpr unsigned cf = 0x200, of = 0x20b;
struct Fixture {
    Machine m{std::span<const CallEdge>{}, 0x1000, 0x2000, 0x3000, 0x5000, 1'000'000};
};

bool flags_unchanged(const Registers& a, const Registers& b, bool except_cf_of = false) {
    for (unsigned off = flags_base; off < flags_end; ++off) {
        if (except_cf_of && (off == cf || off == of)) continue;
        if (a.known.defined(off) != b.known.defined(off) || a.flags[off - flags_base] != b.flags[off - flags_base]) return false;
    }
    return true;
}

// Mathematical oracle: project each input bit to its circular coordinate;
// derive carry and one-bit overflow from the *original* positions below.
template<Rotate dir, unsigned bits>
constexpr Word permutation(Word value, unsigned distance) {
    Word result = 0;
    for (unsigned i = 0; i < bits; ++i) {
        const unsigned offset = dir == Rotate::left ? distance : bits - distance % bits;
        result |= ((value >> i) & 1u) << ((i + offset) % bits);
    }
    return result;
}

template<Rotate dir, unsigned size>
bool numeric_case(Machine& m, Word value, unsigned count) {
    constexpr unsigned bits = 8 * size;
    Step init(m, pc, 2);
    if constexpr (size == 4) init.put(0, 4, value);
    // Vary validity independently across the six arithmetic flags. Seed the
    // backing bits before invalidating, so unknown is not confused with zero.
    constexpr std::array<unsigned, 6> arithmetic{cf, 0x202, 0x204, 0x206, 0x207, of};
    for (unsigned i = 0; i < arithmetic.size(); ++i) {
        init.set_flag(arithmetic[i], (value >> (i + 2)) & 1u);
        if ((value >> i) & 1u) init.invalidate(arithmetic[i]);
    }
    init.retire();
    const Registers before = m.regs;
    const Word budget = m.remaining;

    Step update(m, pc, 2);
    const unsigned masked = count % 32;
    const Word expected = permutation<dir, bits>(value, masked);
    if constexpr (size == 4) {
        rotate_reg<dir, size>(update, 0, count);
    } else {
        // Test the width-generic mathematics only; there are no byte/word
        // register or memory entry points in the production API.
        CHECK(whole::rotate_detail::apply<dir, size>(update, value, count) == expected);
    }
    CHECK(m.remaining == budget && flags_unchanged(before, m.regs) && m.regs.gpr == before.gpr);
    update.retire();
    CHECK(m.remaining == budget - 1);
    Step view(m, pc, 2);
    if constexpr (size == 4) CHECK(view.reg(0, 4) == expected);
    CHECK(flags_unchanged(before, m.regs, masked != 0));
    if (!masked) return true;

    const unsigned last = dir == Rotate::left ? (bits - masked % bits) % bits : (masked - 1) % bits;
    CHECK(m.regs.known.defined(cf) && view.flag(cf) == ((value >> last) & 1u));
    CHECK(m.regs.known.defined(of) == (masked == 1));
    if (masked == 1) {
        constexpr unsigned other = dir == Rotate::left ? bits - 2 : 0;
        CHECK(view.flag(of) == (((value >> (bits - 1)) ^ (value >> other)) & 1u));
    }
    return true;
}

template<Rotate dir, unsigned size>
bool numeric() {
    Fixture f;
    Step flags(f.m, pc, 2);
    flags.set_flag(0x209, 0); // IF
    flags.set_flag(0x208, 1); // unknown TF with stale backing one
    flags.invalidate(0x208);
    flags.set_flag(0x20a, 1); // DF
    flags.retire();
    // All possible immediate/CL counts, not only the width-reduced distances.
    constexpr unsigned bits = 8 * size;
    constexpr Word low = (Word{1} << bits) - 1;
    for (unsigned count = 0; count < 256; ++count) {
        if constexpr (size == 1) {
            for (unsigned value = 0; value < 256; ++value) CHECK(numeric_case<dir, size>(f.m, value, count));
        } else {
            // Cover all 64 input validity masks even on the wider lanes.
            for (unsigned raw = 0; raw < 64; ++raw)
                CHECK(numeric_case<dir, size>(f.m, (0x97bad5c0u | raw) & low, count));
            for (unsigned i = 0; i < bits; ++i) {
                const Word bit = Word{1} << i;
                CHECK(numeric_case<dir, size>(f.m, bit, count));
                CHECK(numeric_case<dir, size>(f.m, low ^ bit, count));
            }
        }
    }
    return true;
}

template<class Effect>
bool refused(Machine& m, Stop why, Status status, Effect apply) {
    const Registers before = m.regs;
    const Word budget = m.remaining;
    try {
        Step s(m, pc, 2);
        apply(s);
        s.retire();
    } catch (const Fault& fault) {
        CHECK(fault.pc == pc && fault.reason == why && fault.memory == status);
        CHECK(m.remaining == budget && flags_unchanged(before, m.regs) && m.regs.gpr == before.gpr);
        return true;
    }
    std::fprintf(stderr, "expected refusal at synthetic pc\n");
    return false;
}

bool sealed_and_budget() {
    Fixture f;
    constexpr ImportDefinition seal{0x1100, 0x1150, 0x8000, 12};
    Step(f.m, seal.load_pc, 6).retire_import(seal);
    for (unsigned count : {0u, 1u, 8u, 16u, 32u}) {
        CHECK(refused(f.m, Stop::unsupported, Status::ok, [&](Step& s) { rotate_reg<Rotate::left, 4>(s, 12, count); }));
        CHECK(refused(f.m, Stop::unsupported, Status::ok, [&](Step& s) { rotate_reg<Rotate::right, 4>(s, 12, count); }));
        CHECK(Step(f.m, pc, 2).holds_import(seal));
    }
    Step other(f.m, pc, 2);
    rotate_reg<Rotate::left, 4>(other, 8, 1);
    other.retire();
    CHECK(Step(f.m, pc, 2).holds_import(seal));
    f.m.remaining = 0;
    CHECK(refused(f.m, Stop::exhausted, Status::ok, [](Step& s) { rotate_reg<Rotate::right, 4>(s, 8, 1); }));
    return true;
}
} // namespace

int main() {
    return numeric<Rotate::left, 1>() && numeric<Rotate::right, 1>() &&
           numeric<Rotate::left, 2>() && numeric<Rotate::right, 2>() &&
           numeric<Rotate::left, 4>() && numeric<Rotate::right, 4>() &&
           sealed_and_budget() ? 0 : 1;
}
