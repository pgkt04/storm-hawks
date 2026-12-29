// Synthetic numbers only; no host floating point. The table is fixed. The sweep
// judges each answer against the definition of nearest/even in exact integers.
#include "scalar32.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <iterator>

namespace {
namespace sse = whole::sse32;
using pcode::Status;
using pcode::u32;
using sse::Op;
using sse::Result;
using Word = std::uint64_t;

constexpr u32 sign = 0x80000000u, pe = 0x20;
constexpr Result poison{0xdeadbeefu, 0xa5a5a5a5u};

struct Case { Op op; u32 a, b, want, flags; };
constexpr Case cases[]{
    // Signed zeros and exact cancellation.
    {Op::add, 0x00000000, 0x00000000, 0x00000000, 0},
    {Op::add, 0x80000000, 0x80000000, 0x80000000, 0},
    {Op::add, 0x00000000, 0x80000000, 0x00000000, 0},
    {Op::add, 0x80000000, 0x00000000, 0x00000000, 0},
    {Op::sub, 0x00000000, 0x00000000, 0x00000000, 0},
    {Op::sub, 0x80000000, 0x00000000, 0x80000000, 0},
    {Op::sub, 0x00000000, 0x80000000, 0x00000000, 0},
    {Op::sub, 0x80000000, 0x80000000, 0x00000000, 0},
    {Op::add, 0x80000000, 0xc0490fdb, 0xc0490fdb, 0},
    {Op::add, 0x00800000, 0x80000000, 0x00800000, 0},
    {Op::sub, 0x00000000, 0x40490fdb, 0xc0490fdb, 0},
    {Op::sub, 0xc0490fdb, 0x00000000, 0xc0490fdb, 0},
    {Op::sub, 0xc0490fdb, 0xc0490fdb, 0x00000000, 0},
    {Op::add, 0xff7fffff, 0x7f7fffff, 0x00000000, 0},
    {Op::mul, 0x00000000, 0xbf800000, 0x80000000, 0},
    {Op::mul, 0x80000000, 0x80000000, 0x00000000, 0},
    {Op::mul, 0x7f7fffff, 0x80000000, 0x80000000, 0},
    // Exact results, including cancellation down to the smallest normal.
    {Op::add, 0x3f800000, 0x3f800000, 0x40000000, 0},
    {Op::sub, 0x3f800000, 0x40000000, 0xbf800000, 0},
    {Op::sub, 0x3f800001, 0x3f800000, 0x34000000, 0},
    {Op::sub, 0x3f7fffff, 0x3f800000, 0xb3800000, 0},
    {Op::sub, 0x01000000, 0x00800000, 0x00800000, 0},
    {Op::sub, 0x01000001, 0x00800000, 0x00800002, 0},
    {Op::add, 0x7f000000, 0x7efffffe, 0x7f7fffff, 0},
    {Op::mul, 0x3fc00000, 0x3fc00000, 0x40100000, 0},
    {Op::mul, 0x20000000, 0xa0000000, 0x80800000, 0},
    // Below, at and above a midpoint, with both parities and both signs.
    {Op::add, 0x3f800000, 0x337fffff, 0x3f800000, pe},
    {Op::add, 0x3f800000, 0x33800000, 0x3f800000, pe},
    {Op::add, 0x3f800000, 0x33800001, 0x3f800001, pe},
    {Op::add, 0x3f800001, 0x337fffff, 0x3f800001, pe},
    {Op::add, 0x3f800001, 0x33800000, 0x3f800002, pe},
    {Op::add, 0xbf800000, 0xb3800000, 0xbf800000, pe},
    {Op::add, 0xbf800001, 0xb3800000, 0xbf800002, pe},
    {Op::sub, 0x3f800001, 0x33800000, 0x3f800000, pe},
    {Op::add, 0x3f800000, 0x3f800001, 0x40000000, pe},
    {Op::add, 0x3f800000, 0x3f800003, 0x40000002, pe},
    {Op::add, 0x3f7fffff, 0x33000000, 0x3f800000, pe},
    // Below a power of two the spacing halves.
    {Op::sub, 0x3f800000, 0x33800000, 0x3f7fffff, 0},
    {Op::sub, 0x3f800000, 0x33000000, 0x3f800000, pe},
    {Op::sub, 0x3f800000, 0x33000001, 0x3f7fffff, pe},
    {Op::sub, 0x3f800000, 0x32ffffff, 0x3f800000, pe},
    // An operand entirely below the kept bits still makes the result inexact.
    {Op::add, 0x3f800000, 0x00800000, 0x3f800000, pe},
    {Op::sub, 0x3f800000, 0x00800000, 0x3f800000, pe},
    {Op::sub, 0x3f800001, 0x00800000, 0x3f800001, pe},
    {Op::sub, 0x4f800000, 0x3f800000, 0x4f800000, pe},
    {Op::sub, 0x50000000, 0x3f800000, 0x50000000, pe},
    {Op::sub, 0x7f7fffff, 0x00800000, 0x7f7fffff, pe},
    // Product midpoints with the leading bit in either position.
    {Op::mul, 0x3f800001, 0x3f800001, 0x3f800002, pe},
    {Op::mul, 0x3f800001, 0x3fc00000, 0x3fc00002, pe},
    {Op::mul, 0x3f800003, 0x3fc00000, 0x3fc00004, pe},
    {Op::mul, 0x3fc00000, 0x3fc00002, 0x40100002, pe},
    {Op::mul, 0x3fc00000, 0xbfc00006, 0xc0100004, pe},
    {Op::mul, 0x3f7fffff, 0x3f800001, 0x3f800000, pe},
    {Op::mul, 0x3f800001, 0x3ffffffe, 0x40000000, pe},
    {Op::mul, 0x3fffffff, 0x3fffffff, 0x407ffffe, pe},
    // Largest finite results.
    {Op::add, 0x7f7fffff, 0x72ffffff, 0x7f7fffff, pe},
    {Op::sub, 0x7f7fffff, 0x73000000, 0x7f7ffffe, pe},
    {Op::mul, 0x7f7fffff, 0xbf800000, 0xff7fffff, 0},
    {Op::mul, 0x7f7fffff, 0x3f7fffff, 0x7f7ffffe, pe},
    {Op::mul, 0x5f7ffffd, 0x5f800001, 0x7f7fffff, pe},
    // Below 2^-126 before rounding but not after it; the last is the midpoint.
    {Op::mul, 0x3f000001, 0x00fffffe, 0x00800000, pe},
    {Op::mul, 0x3f7ffffe, 0x80800001, 0x80800000, pe},
    {Op::mul, 0x3f612000, 0x00918e00, 0x00800000, pe},
};

struct Refusal { Op op; u32 a, b; Status status; };
constexpr Refusal refusals[]{
    {Op::add, 0x7f800000, 0xff800000, sse::refused_nonfinite},
    {Op::sub, 0x3f800000, 0x7f800000, sse::refused_nonfinite},
    {Op::mul, 0x00000000, 0xff800000, sse::refused_nonfinite},
    {Op::add, 0x7fc00000, 0x3f800000, sse::refused_nonfinite},
    {Op::sub, 0x00000000, 0xffffffff, sse::refused_nonfinite},
    {Op::mul, 0x7f800001, 0x00000001, sse::refused_nonfinite},
    {Op::add, 0x00000001, 0x3f800000, sse::refused_subnormal},
    {Op::sub, 0x00000000, 0x807fffff, sse::refused_subnormal},
    {Op::mul, 0x007fffff, 0x80000000, sse::refused_subnormal},
    {Op::mul, 0x80000001, 0x7f7fffff, sse::refused_subnormal},
    // Exact subnormals: whether UE is raised depends on the caller's masks.
    {Op::sub, 0x00800001, 0x00800000, sse::refused_tiny},
    {Op::add, 0x80ffffff, 0x00800000, sse::refused_tiny},
    {Op::mul, 0x00800000, 0x3f000000, sse::refused_tiny},
    // Subnormal rounding would return the smallest normal here, with UE.
    {Op::mul, 0x00800000, 0x3f7fffff, sse::refused_tiny},
    {Op::mul, 0x3f7ffffd, 0x00800001, sse::refused_tiny},
    {Op::mul, 0x00800000, 0x80800000, sse::refused_tiny},
    {Op::add, 0x7f7fffff, 0x7f7fffff, sse::refused_overflow},
    {Op::add, 0x7f7fffff, 0x73000000, sse::refused_overflow},
    {Op::sub, 0xff7fffff, 0x73000000, sse::refused_overflow},
    {Op::add, 0x7f000000, 0x7effffff, sse::refused_overflow},
    {Op::mul, 0x5f800000, 0x5f800000, sse::refused_overflow},
    // Exact products below 2^128 that round up to it; the last is the midpoint.
    {Op::mul, 0x5f7ffffe, 0xdf800001, sse::refused_overflow},
    {Op::mul, 0x7f118e00, 0x3fe12000, sse::refused_overflow},
    {static_cast<Op>(-1), 0x3f800000, 0x3f800000, sse::refused_operation},
};

constexpr bool answers(Op op, u32 a, u32 b, Status status, Result want) {
    Result got = poison;
    return sse::compute(op, a, b, got) == status && got.bits == want.bits &&
           got.exceptions == want.exceptions;
}

// ADDSS and MULSS commute for this domain; SUBSS is ADDSS of the negation.
constexpr bool all_forms(Op op, u32 a, u32 b, Status status, Result want) {
    if (!answers(op, a, b, status, want)) return false;
    if (op == Op::sub) return answers(Op::add, a, b ^ sign, status, want);
    return answers(op, b, a, status, want) &&
           (op != Op::add || answers(Op::sub, a, b ^ sign, status, want));
}

constexpr std::size_t first_bad_case() {
    std::size_t i = 0;
    for (; i < std::size(cases); ++i) {
        const Case& c = cases[i];
        if (!all_forms(c.op, c.a, c.b, Status::ok, {c.want, c.flags})) break;
    }
    return i;
}
constexpr std::size_t first_bad_refusal() {
    std::size_t i = 0;
    for (; i < std::size(refusals); ++i) {
        const Refusal& c = refusals[i];
        if (!all_forms(c.op, c.a, c.b, c.status, poison)) break;
    }
    return i;
}
// Constant evaluation also rejects any out-of-range shift or signed overflow.
static_assert(first_bad_case() == std::size(cases));
static_assert(first_bad_refusal() == std::size(refusals));

// Unsigned integer in units of 2^-298, wide enough for twice any exact product.
struct Exact { std::array<u32, 20> limb{}; };

Exact place(Word value, int shift) {
    Exact out;
    const auto at = static_cast<std::size_t>(shift / 32);
    const int offset = shift % 32;
    const Word low = (value & 0xffffffffu) << offset, high = (value >> 32) << offset;
    out.limb[at] = static_cast<u32>(low);
    out.limb[at + 1] = static_cast<u32>((low >> 32) | high);
    out.limb[at + 2] = static_cast<u32>(high >> 32);
    return out;
}
Exact plus(const Exact& a, const Exact& b) {
    Exact out;
    Word carry = 0;
    for (std::size_t i = 0; i < out.limb.size(); ++i) {
        carry += Word{a.limb[i]} + b.limb[i];
        out.limb[i] = static_cast<u32>(carry);
        carry >>= 32;
    }
    return out;
}
Exact minus(const Exact& a, const Exact& b) {  // a >= b
    Exact out;
    Word borrow = 0;
    for (std::size_t i = 0; i < out.limb.size(); ++i) {
        const Word part = Word{a.limb[i]} - b.limb[i] - borrow;
        out.limb[i] = static_cast<u32>(part);
        borrow = part >> 63;
    }
    return out;
}
int compare(const Exact& a, const Exact& b) {
    for (std::size_t i = a.limb.size(); i-- > 0;)
        if (a.limb[i] != b.limb[i]) return a.limb[i] < b.limb[i] ? -1 : 1;
    return 0;
}

u32 digits(u32 bits) { return (bits & 0x7fffffu) | 0x800000u; }
int field(u32 bits) { return static_cast<int>((bits >> 23) & 0xffu); }
// Normals, and 2^128 for the encoding after the largest finite value.
Exact value(u32 bits) { return place(digits(bits), field(bits) + 148); }

// Nonzero normal operands only.
bool judged(Op op, u32 a, u32 b) {
    Result got = poison;
    const Status status = sse::compute(op, a, b, got);
    const bool untouched = got.bits == poison.bits && got.exceptions == poison.exceptions;

    Exact exact;
    bool negative = ((a ^ b) & sign) != 0;
    if (op == Op::mul) {
        exact = place(Word{digits(a)} * digits(b), field(a) + field(b) - 2);
    } else {
        const u32 addend = op == Op::sub ? b ^ sign : b;
        const Exact x = value(a), y = value(addend);
        const int order = compare(x, y);
        negative = ((order >= 0 ? a : addend) & sign) != 0;
        if (((a ^ addend) & sign) == 0) exact = plus(x, y);
        else if (order == 0) return status == Status::ok && got.bits == 0 && got.exceptions == 0;
        else exact = order > 0 ? minus(x, y) : minus(y, x);
    }

    // Doubled so that a midpoint is the sum of its neighbours. With an
    // unbounded exponent (2^24-1) * 2^-150 precedes the smallest normal.
    const Exact twice = plus(exact, exact), under = place(0xffffffu, 148);
    if (compare(twice, plus(under, value(0x00800000))) < 0)
        return status == sse::refused_tiny && untouched;
    if (compare(twice, plus(value(0x7f7fffff), value(0x7f800000))) >= 0)
        return status == sse::refused_overflow && untouched;

    const u32 mag = got.bits & ~sign;
    if (status != Status::ok || ((got.bits & sign) != 0) != negative || mag < 0x00800000u ||
        mag > 0x7f7fffffu) return false;
    const Exact here = value(mag);
    const int below = compare(twice, plus(mag == 0x00800000u ? under : value(mag - 1), here));
    const int above = compare(twice, plus(here, value(mag + 1)));
    const bool even = (mag & 1u) == 0;
    return (below > 0 || (below == 0 && even)) && (above < 0 || (above == 0 && even)) &&
           got.exceptions == (compare(exact, here) == 0 ? 0u : pe);
}

unsigned long judged_count = 0;

bool pair(Op op, u32 a, u32 b) {
    for (const u32 flip : {0u, sign}) {
        ++judged_count;
        if (judged(op, a, b ^ flip) && judged(op, b ^ flip, a)) continue;
        std::fprintf(stderr, "SseSingle op=%d %08x %08x is not nearest/even\n",
                     static_cast<int>(op), a, b ^ flip);
        return false;
    }
    return true;
}

u32 encode(int exponent, u32 fraction) { return (static_cast<u32>(exponent) << 23) | fraction; }

bool sweep() {
    // Fractions on both sides of every carry, plus 31*601 << 9 and 1801 << 13,
    // whose product 2^47 - 2^22 is the midpoint below a power of two.
    constexpr u32 fractions[]{0x000000, 0x000001, 0x000002, 0x000003, 0x118e00, 0x2aaaaa, 0x3504f3,
                              0x3504f4, 0x400000, 0x400002, 0x612000, 0x7ffffd, 0x7ffffe, 0x7fffff};
    constexpr int gaps[]{0,  1,  2,  3,  7,  8,  21, 22, 23, 24, 25, 26,  27, 30,
                         31, 32, 33, 34, 39, 40, 41, 63, 64, 65, 96, 127, 252, 253};
    for (const u32 f : fractions) {
        for (const u32 g : fractions) {
            for (const int gap : gaps) {
                for (const int top : {254, 1 + gap}) {
                    const u32 a = encode(top, f), b = encode(top - gap, g);
                    if (!pair(Op::add, a, b) || !pair(Op::sub, a, b)) return false;
                }
            }
            // Exponent sums around the underflow edge, unity and overflow.
            for (const int total : {2, 100, 125, 126, 127, 128, 129, 254, 379, 380, 381, 382, 508}) {
                const int low = total > 254 ? total - 254 : 1;
                if (!pair(Op::mul, encode(low, f), encode(total - low, g))) return false;
            }
        }
    }

    Word state = 0x9e3779b97f4a7c15ULL;
    const auto next = [&state] {  // xorshift64
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return static_cast<u32>(state >> 32);
    };
    for (int i = 0; i < 20000; ++i) {
        const u32 f = next() & 0x7fffffu, g = next() & 0x7fffffu;
        const int e = 1 + static_cast<int>(next() % 254u);
        const int lower = e > 40 ? e - static_cast<int>(next() % 40u) : e;
        const int any = 1 + static_cast<int>(next() % 254u);
        if (!pair(Op::add, encode(e, f), encode(lower, g)) ||
            !pair(Op::sub, encode(e, f), encode(lower, g)) ||
            !pair(Op::mul, encode(e, f), encode(any, g))) return false;
    }
    return true;
}
}  // namespace

int main() {
    if (!sweep()) return 1;
    std::printf("SseSingle: %zu value, %zu refusal vectors; %lu exact pairs, both orders\n",
                std::size(cases), std::size(refusals), judged_count);
}
