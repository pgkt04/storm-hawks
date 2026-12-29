// Synthetic binary32 and checked-service tests. No recovered inputs, host FP or instruction decoding.
#include "scalar_service.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
namespace sse = whole::sse32;
using U64 = std::uint64_t;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "DivideLane line %d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

constexpr u32 sign = 0x80000000, h = 1u << 23, min_normal = h, max_normal = 0x7f7fffff;
constexpr u32 one = 0x3f800000, three = 0x40400000, pe = 0x20;
constexpr sse::Result poison{0xaaaaaaabu, 0xcccccccdu};
struct Expected { Status status; u32 bits = poison.bits, flags = poison.exceptions; };

void check(u32 a, u32 b, Expected want) {
    sse::Result got = poison;
    const auto status = sse::compute(sse::Op::div, a, b, got);
    if (status == want.status && got.bits == want.bits && got.exceptions == want.flags) return;
    std::fprintf(stderr, "%08x / %08x: got (%x,%08x,%x), want (%x,%08x,%x)\n", a, b,
                 static_cast<unsigned>(status), got.bits, got.exceptions,
                 static_cast<unsigned>(want.status), want.bits, want.flags);
    std::abort();
}

constexpr int field(u32 x) { return static_cast<int>((x >> 23) & 255u); }
constexpr u32 mant(u32 x) { return h + (x & (h - 1)); }

// Order two positive dyadics x*2^i and y*2^j without overflowing a word.
int compare_dyadics(U64 x, int i, U64 y, int j) {
    const int nx = static_cast<int>(std::bit_width(x)), ny = static_cast<int>(std::bit_width(y));
    if (i + nx != j + ny) return i + nx < j + ny ? -1 : 1;
    x <<= 64 - nx;
    y <<= 64 - ny;
    return (x > y) - (x < y);
}

// Independent oracle for two nonzero normal inputs. Compare the exact ratio
// A/B * 2^(Ea-Eb) to lattice values by cross-multiplication. No significand
// division, guard/sticky logic, host floating point or production helpers.
Expected oracle(u32 a, u32 b) {
    const auto compare = [&](u32 significand, int power) {
        return compare_dyadics(mant(a), field(a) - field(b), U64{mant(b)} * significand, power);
    };
    const auto midpoint = [&](u32 n) { return compare(2 * mant(n) + 1, field(n) - 151); };
    // Use a 24-bit lattice with an unbounded exponent on both sides, as in
    // tininess-after-rounding. Code min_normal-1 is a fictitious *normal*
    // predecessor. Its value is (2^24-1)*2^-150, not an input subnormal.
    if (midpoint(min_normal - 1) < 0) return {sse::refused_tiny};
    if (midpoint(max_normal) >= 0) return {sse::refused_overflow};
    u32 lo = min_normal, hi = max_normal;
    while (lo < hi) {
        const u32 mid = lo + ((hi - lo) >> 1);
        const int side = midpoint(mid);
        if (side > 0 || (side == 0 && (mid & 1u))) lo = mid + 1;
        else hi = mid;
    }
    const bool exact = compare(mant(lo), field(lo) - 150) == 0;
    return {Status::ok, lo | ((a ^ b) & sign), exact ? 0u : pe};
}

void boundaries() {
    for (u32 s : {0u, sign}) for (u32 t : {0u, sign}) {
        check(s, one | t, {Status::ok, s ^ t, 0});
        check(one | s, t, {sse::refused_zero_divisor});
        check(s, t, {sse::refused_zero_divisor});
        check(min_normal | s, one | t, {Status::ok, min_normal | (s ^ t), 0});
        check(max_normal | s, one | t, {Status::ok, max_normal | (s ^ t), 0});
        check(min_normal | s, 0x40000000 | t, {sse::refused_tiny});
        check(min_normal | s, max_normal | t, {sse::refused_tiny});
        check(max_normal | s, 0x3f000000 | t, {sse::refused_overflow});
        check(one | s, three | t, {Status::ok, 0x3eaaaaab | (s ^ t), pe});
    }
    for (u32 nonfinite : {0x7f800000u, 0xff800000u, 0x7fa00001u, 0xffc00001u})
        for (u32 other : {0u, 1u, one}) {
            check(nonfinite, other, {sse::refused_nonfinite});
            check(other, nonfinite, {sse::refused_nonfinite});
        }
    for (u32 sub : {1u, h - 1, sign | 1u, sign | (h - 1)})
        for (u32 other : {0u, sign, one}) {
            check(sub, other, {sse::refused_subnormal});
            check(other, sub, {sse::refused_subnormal});
        }

    // Invented exact ratios at +/- 1/(2*denominator) ulp from a midpoint.
    // Both sides of one, both midpoint sides, both lower-neighbor parities.
    // These distinguish an exact-remainder decision from a spurious tie.
    struct Near { u32 a, b, nearest; };
    constexpr Near near[]{
        {0x3fc00002, 0x3f800001, 0x3fc00000}, {0x3f955559, 0x3f800003, 0x3f955555},
        {0x3feaaab0, 0x3f800003, 0x3feaaaab}, {0x3fc00001, 0x3f800001, 0x3fc00000},
        {0x3fa1641e, 0x3fffffe9, 0x3f21642c}, {0x3fc69ecf, 0x3fffffe3, 0x3f469ee5},
        {0x3f800000, 0x3fffffff, 0x3f000001}, {0x3fd55553, 0x3ffffffd, 0x3f555556},
    };
    for (const auto v : near) {
        const Expected independently = oracle(v.a, v.b);
        CHECK(independently.status == Status::ok && independently.bits == v.nearest && independently.flags == pe);
        check(v.a, v.b, independently);
    }
}

void sweep() {
    // Exact quotients, adjacent significands and the normal/result exponent boundaries.
    constexpr u32 exponents[]{1, 2, 3, 126, 127, 128, 129, 252, 253, 254};
    constexpr u32 fractions[]{0, 1, 2, h / 2, h - 2, h - 1};
    for (u32 ea : exponents) for (u32 eb : exponents)
        for (u32 fa : fractions) for (u32 fb : fractions) {
            const u32 a = (ea << 23) | fa, b = sign | (eb << 23) | fb;
            check(a, b, oracle(a, b));
        }
    u32 seed = 0x76fb2193u;
    const auto next = [&] { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; };
    const auto normal = [&] {
        const u32 e = 1 + next() % 254;
        return (e << 23) | (next() & (sign | (h - 1)));
    };
    for (unsigned i = 0; i < 8192; ++i) {
        const u32 a = normal();
        const u32 b = normal();
        check(a, b, oracle(a, b));
    }
}

constexpr u32 site_id = 0x1200, reset = 0x1f80, page = 0x4000;
constexpr unsigned dst = 5, src = 2;
void same_xmm(const XmmFile& actual, const XmmFile& expected) {
    for (unsigned i = 0; i < xmm_count; ++i)
        CHECK(actual[i].known == expected[i].known && actual[i].lanes == expected[i].lanes);
}
void denied(Machine& m, auto action, Status status = Status::ok, Stop reason = Stop::unsupported) {
    const auto csr = m.mxcsr;
    const auto budget = m.remaining;
    const auto xmm = m.xmm;
    try {
        Step step(m, site_id, 4);
        action(step);
    } catch (const Fault& f) {
        CHECK(f.pc == site_id && f.reason == reason && f.memory == status);
        CHECK(m.mxcsr == csr && m.remaining == budget);
        same_xmm(m.xmm, xmm);
        return;
    }
    CHECK(false);
}
void accepted(Machine& m, auto action, u32 result, u32 raised) {
    const u32 csr = *m.mxcsr;
    const auto budget = m.remaining;
    auto xmm = m.xmm;
    xmm[dst].lanes[0] = result;
    Step step(m, site_id, 4);
    action(step);
    CHECK(m.mxcsr == (csr | raised) && m.remaining == budget - 1);
    same_xmm(m.xmm, xmm);
}

void checked_service() {
    Machine m({}, 0x1000, 0x2000, 0x8000, 0x9000, 512);
    m.xmm[dst] = {{{one, 0x87654321u, 0xff800001u, 0xccccccccu}}, 0b1101};
    m.xmm[src] = {{{three, 0x77777777u, 0x80000000u, 0xfedcba98u}}, 0b0011};
    const auto reg = [&](Step& s) { sse::reg(m, s, site_id, sse::Op::div, dst, src); };
    const auto self = [&](Step& s) { sse::reg(m, s, site_id, sse::Op::div, dst, dst); };
    denied(m, reg); // missing explicit per-thread MXCSR
    for (u32 mode : {0x40u, 0x2000u, 0x4000u, 0x6000u, 0x8000u, 0x10000u, 1u << 31}) {
        m.mxcsr = reset | mode;
        denied(m, reg);
    }
    for (u32 mask = 0; mask < 64; ++mask) for (u32 old : {0x05u, 0x3fu}) {
        m.mxcsr = (mask << 7) | old;
        m.xmm[dst].lanes[0] = one;
        if (mask & pe) accepted(m, reg, 0x3eaaaaabu, pe);
        else denied(m, reg); // fresh PE is tested even if its sticky was set
        accepted(m, self, one, 0u); // old unmasked sticky does not fault on an exact quotient
    }
    for (u32 csr : {reset, 0u}) {
        m.mxcsr = csr;
        m.xmm[src].lanes[0] = sign;
        denied(m, reg, sse::refused_zero_divisor);
        m.xmm[dst].lanes[0] = 0;
        denied(m, self, sse::refused_zero_divisor);
        m.xmm[dst].lanes[0] = one;
    }
    m.mxcsr = reset;
    m.xmm[src].lanes[0] = three;
    for (const auto which : {dst, src}) {
        const auto known = m.xmm[which].known;
        m.xmm[which].known &= static_cast<u8>(~xmm_low_lane);
        denied(m, reg);
        m.xmm[which].known = known;
    }
    // The memory form must read exactly one checked dword, not a whole XMM.
    constexpr Site setup{site_id, 4, Site::whole_instruction};
    constexpr std::array<u8, 5> data{0, 0, 0, 0x40, 0x40}; // 3.0 at page+1
    CHECK(m.ram.map_page(setup, page, GuestMemory::Rights::read, data, 1, 5) == Status::ok);
    const auto mem = [&](Step& s, Word where) { sse::mem(m, s, site_id, sse::Op::div, dst, where); };
    denied(m, [&](Step& s) { mem(s, page + 2); }, GuestMemory::denied, Stop::memory);
    // Fail at retire, after arithmetic would have produced an inexact result.
    denied(m, [&](Step& s) { s.store(page + 1, 4, 0); reg(s); }, GuestMemory::denied, Stop::memory);
    m.xmm[src].known = 0;
    m.xmm[dst].lanes[0] = sign | one;
    accepted(m, [&](Step& s) { mem(s, page + 1); }, 0xbeaaaaabu, pe);
}
} // namespace

int main() {
    boundaries();
    sweep();
    checked_service();
}
