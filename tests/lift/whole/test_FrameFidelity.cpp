#include "machine.hpp"

#include <cstdio>
#include <span>

// Synthetic addresses only. Every expected value is written out, not computed by the policy.
// check_scenarios.py reads the Row tables below, so keep one literal row per line.
namespace frame_fidelity {
using namespace pcode::integer;
using pcode::integer::Word;
using enum CallStatus;

constexpr Word text_lo = 0x1000, text_hi = 0x2000, stack_lo = 0x3000, stack_hi = 0x5000;

constexpr CallEdge edges[] = {
    {0x1010, 0x1100, 0x1015},
    {0x1108, 0x1300, 0x110d, FrameAction::open, 16, 0x1320, 0x1140},
    {0x1120, 0x1200, 0x1125},
    {0x1140, 0x1400, 0x1145, FrameAction::close, 16, 0x1410, 0x1108},
    {0x1208, 0x1300, 0x120d, FrameAction::open, 8, 0x1320, 0x1240},
    {0x1240, 0x1400, 0x1245, FrameAction::close, 8, 0x1410, 0x1208},
    // Malformed metadata: unequal locals, aliasing locals, RET outside text, one-sided partner.
    {0x1508, 0x1300, 0x150d, FrameAction::open, 16, 0x1320, 0x1540},
    {0x1540, 0x1400, 0x1545, FrameAction::close, 20, 0x1410, 0x1508},
    {0x1608, 0x1300, 0x160d, FrameAction::open, 4, 0x1320, 0x1640},
    {0x1708, 0x1300, 0x170d, FrameAction::open, 16, 0x2320, 0x1740},
    {0x1808, 0x1300, 0x180d, FrameAction::open, 16, 0x1320, 0x1140},
};

enum class Op { call, ret, fits };

// call: a=site b=target c=resume. ret: a=observed word b=cleanup c=RET site. fits: a=argument bytes.
struct Row {
    Op op;
    Word a, b, c, esp;
    CallStatus status;
    Word pc, next;
};

// A framed body calls a second framed body. Caller slots are 0x47fc and 0x47c4.
constexpr Row nested[] = {
    {Op::call, 0x1010, 0x1100, 0x1015, 0x4800, ok, 0x1100, 0x47fc},
    {Op::call, 0x1108, 0x1300, 0x110d, 0x47f4, ok, 0x1300, 0x47f0},
    {Op::ret, 0x110d, 0, 0x1320, 0x47f0, return_mismatch, 0, 0},
    {Op::ret, 0x110d, 0, 0x1320, 0x47c8, return_mismatch, 0, 0},
    {Op::ret, 0x110d, 0, 0x1321, 0x47c4, return_mismatch, 0, 0},
    {Op::ret, 0x110d, 4, 0x1320, 0x47c4, return_mismatch, 0, 0},
    {Op::ret, 0x1015, 0, 0x1320, 0x47c4, return_mismatch, 0, 0},
    {Op::ret, 0x110d, 0, 0x1320, 0x47c4, ok, 0x110d, 0x47c8},
    {Op::fits, 4, 0, 0, 0x47c4, ok, 0, 0},
    {Op::fits, 0, 0, 0, 0x47c8, ok, 0, 0},
    {Op::call, 0x1120, 0x1200, 0x1125, 0x47c8, ok, 0x1200, 0x47c4},
    {Op::call, 0x1140, 0x1400, 0x1145, 0x4798, return_mismatch, 0, 0},
    {Op::call, 0x1208, 0x1300, 0x120d, 0x47bc, ok, 0x1300, 0x47b8},
    {Op::ret, 0x120d, 0, 0x1320, 0x4794, ok, 0x120d, 0x4798},
    {Op::call, 0x1140, 0x1400, 0x1145, 0x4798, return_mismatch, 0, 0},
    {Op::call, 0x1240, 0x1400, 0x1245, 0x4798, ok, 0x1400, 0x4794},
    {Op::ret, 0x1245, 0, 0x1410, 0x4794, return_mismatch, 0, 0},
    {Op::ret, 0x1245, 0, 0x1410, 0x47c0, ok, 0x1245, 0x47c4},
    {Op::call, 0x1240, 0x1400, 0x1245, 0x4798, return_mismatch, 0, 0},
    {Op::ret, 0x1125, 0, 0x1250, 0x47c4, ok, 0x1125, 0x47c8},
    {Op::call, 0x1140, 0x1400, 0x1145, 0x47c8, ok, 0x1400, 0x47c4},
    {Op::ret, 0x1145, 0, 0x1410, 0x47f8, ok, 0x1145, 0x47fc},
    {Op::ret, 0x1015, 0, 0x1145, 0x47fc, ok, 0x1015, 0x4800},
    {Op::ret, 0x1015, 0, 0x1145, 0x47fc, empty_shadow, 0, 0},
};

// Frame open at caller slot 0x47fc with 16 local bytes: the balanced depth is 0x47c8.
constexpr Row unbalanced[] = {
    {Op::call, 0x1010, 0x1100, 0x1015, 0x4800, ok, 0x1100, 0x47fc},
    {Op::call, 0x1108, 0x1300, 0x110d, 0x47f8, stack_bounds, 0, 0},
    {Op::call, 0x1108, 0x1300, 0x110d, 0x47f0, stack_bounds, 0, 0},
    {Op::call, 0x1108, 0x1300, 0x110d, 0x47f4, ok, 0x1300, 0x47f0},
    {Op::ret, 0x110d, 0, 0x1320, 0x47c4, ok, 0x110d, 0x47c8},
    // Leaving the body or opening again while the frame is live.
    {Op::ret, 0x1015, 0, 0x1145, 0x47fc, return_mismatch, 0, 0},
    {Op::call, 0x1108, 0x1300, 0x110d, 0x47c0, return_mismatch, 0, 0},
    // Slots inside saved registers, the exception record or locals.
    {Op::call, 0x1120, 0x1200, 0x1125, 0x47cc, stack_bounds, 0, 0},
    {Op::call, 0x1120, 0x1200, 0x1125, 0x47f0, stack_bounds, 0, 0},
    {Op::call, 0x1120, 0x1200, 0x1125, 0x47fc, stack_bounds, 0, 0},
    {Op::fits, 8, 0, 0, 0x47c4, stack_bounds, 0, 0},
    {Op::fits, 0, 0, 0, 0x47cc, stack_bounds, 0, 0},
    // Callee cleanup may consume pushed arguments, not the frame.
    {Op::call, 0x1120, 0x1200, 0x1125, 0x47c4, ok, 0x1200, 0x47c0},
    {Op::ret, 0x1125, 8, 0x1250, 0x47c0, stack_bounds, 0, 0},
    {Op::ret, 0x1125, 4, 0x1250, 0x47c0, ok, 0x1125, 0x47c8},
    // Close from one word too deep or too shallow, then with another body's close.
    {Op::call, 0x1140, 0x1400, 0x1145, 0x47c4, stack_bounds, 0, 0},
    {Op::call, 0x1140, 0x1400, 0x1145, 0x47cc, stack_bounds, 0, 0},
    {Op::call, 0x1240, 0x1400, 0x1245, 0x47c8, return_mismatch, 0, 0},
    {Op::call, 0x1140, 0x1400, 0x1145, 0x47c8, ok, 0x1400, 0x47c4},
    {Op::ret, 0x1145, 0, 0x1410, 0x47fc, return_mismatch, 0, 0},
    {Op::ret, 0x1145, 0, 0x1410, 0x47f8, ok, 0x1145, 0x47fc},
    // The region is free again after the close.
    {Op::call, 0x1120, 0x1200, 0x1125, 0x47fc, ok, 0x1200, 0x47f8},
    {Op::ret, 0x1125, 0, 0x1250, 0x47f8, ok, 0x1125, 0x47fc},
    {Op::ret, 0x1015, 0, 0x1145, 0x47fc, ok, 0x1015, 0x4800},
};

// No enclosing shadow frame: the body must have started with ESP at the stack end.
constexpr Row outermost[] = {
    {Op::call, 0x1108, 0x1300, 0x110d, 0x4ff4, stack_bounds, 0, 0},
    {Op::call, 0x1108, 0x1300, 0x110d, 0x4ff8, ok, 0x1300, 0x4ff4},
    {Op::ret, 0x110d, 0, 0x1320, 0x4fc8, ok, 0x110d, 0x4fcc},
    {Op::fits, 0, 0, 0, 0x5000, stack_bounds, 0, 0},
    {Op::fits, 12, 0, 0, 0x4fc0, ok, 0, 0},
    {Op::call, 0x1120, 0x1200, 0x1125, 0x4fd0, stack_bounds, 0, 0},
    {Op::call, 0x1140, 0x1400, 0x1145, 0x4fcc, ok, 0x1400, 0x4fc8},
    {Op::ret, 0x1145, 0, 0x1410, 0x4ffc, ok, 0x1145, 0x5000},
    {Op::fits, 0, 0, 0, 0x5000, ok, 0, 0},
    {Op::ret, 0x1015, 0, 0x1145, 0x4ffc, empty_shadow, 0, 0},
};

constexpr Row malformed[] = {
    {Op::call, 0x1010, 0x1100, 0x1015, 0x4800, ok, 0x1100, 0x47fc},
    {Op::call, 0x1608, 0x1300, 0x160d, 0x47f4, stack_bounds, 0, 0},
    {Op::call, 0x1708, 0x1300, 0x170d, 0x47f4, unknown, 0, 0},
    {Op::call, 0x1508, 0x1300, 0x150d, 0x47f4, ok, 0x1300, 0x47f0},
    {Op::ret, 0x150d, 0, 0x1320, 0x47c4, ok, 0x150d, 0x47c8},
    {Op::call, 0x1540, 0x1400, 0x1545, 0x47c8, return_mismatch, 0, 0},
    {Op::call, 0x1540, 0x1400, 0x1545, 0x47c4, return_mismatch, 0, 0},
};

constexpr Row one_sided[] = {
    {Op::call, 0x1010, 0x1100, 0x1015, 0x4800, ok, 0x1100, 0x47fc},
    {Op::call, 0x1808, 0x1300, 0x180d, 0x47f4, ok, 0x1300, 0x47f0},
    {Op::ret, 0x180d, 0, 0x1320, 0x47c4, ok, 0x180d, 0x47c8},
    {Op::call, 0x1140, 0x1400, 0x1145, 0x47c8, return_mismatch, 0, 0},
};

constexpr Row misaligned[] = {
    {Op::call, 0x1010, 0x1100, 0x1015, 0x4802, ok, 0x1100, 0x47fe},
    {Op::call, 0x1108, 0x1300, 0x110d, 0x47f6, stack_bounds, 0, 0},
};

// Lowest caller slot that still fits 16 local bytes above stack_lo, then one word less.
constexpr Row lowest[] = {
    {Op::call, 0x1010, 0x1100, 0x1015, 0x303c, ok, 0x1100, 0x3038},
    {Op::call, 0x1108, 0x1300, 0x110d, 0x3030, ok, 0x1300, 0x302c},
    {Op::ret, 0x110d, 0, 0x1320, 0x3000, ok, 0x110d, 0x3004},
};
constexpr Row too_low[] = {
    {Op::call, 0x1010, 0x1100, 0x1015, 0x3038, ok, 0x1100, 0x3034},
    {Op::call, 0x1108, 0x1300, 0x110d, 0x302c, stack_bounds, 0, 0},
};

// Index of the first row that disagrees, or -1. A refusal must leave depth and budget alone.
constexpr int run(std::span<const Row> rows) {
    CallPolicy<4> policy(text_lo, text_hi, stack_lo, stack_hi, 64, edges);
    int index = 0;
    for (const Row& row : rows) {
        const auto depth = policy.depth();
        const auto budget = policy.remaining();
        if (row.op == Op::fits) {
            if (policy.fits_service(row.esp, row.a) != (row.status == ok)) return index;
        } else {
            const auto got = row.op == Op::call ? policy.call(CallKind::direct, row.a, row.b, row.c, row.esp)
                                                : policy.ret(row.a, row.esp, row.b, row.c);
            if (got.status != row.status || got.pc != row.pc || got.esp != row.next) return index;
        }
        const bool moved = row.op != Op::fits && row.status == ok;
        const auto expected = !moved ? depth : row.op == Op::call ? depth + 1 : depth - 1;
        if (policy.depth() != expected || policy.remaining() != budget - Word{moved}) return index;
        ++index;
    }
    return -1;
}

static_assert(run(nested) == -1);
static_assert(run(unbalanced) == -1);
static_assert(run(outermost) == -1);
static_assert(run(malformed) == -1);
static_assert(run(one_sided) == -1);
static_assert(run(misaligned) == -1);
static_assert(run(lowest) == -1);
static_assert(run(too_low) == -1);

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed check on line %d\n", __LINE__); return 1; } } while (0)

// The same lifetimes with the words in guest memory. The helper bodies are reduced to the
// one effect the policy depends on: copying the return word to the predicted slot.
int guest_words() {
    using namespace pcode;
    const Site site{0x1000, 1, Site::whole_instruction};
    Machine m(edges, text_lo, text_hi, stack_lo, stack_hi, 200);
    CHECK(m.ram.map_page(site, 0x4000, GuestMemory::Rights::read_write) == Status::ok);
    const auto poke = [&](u32 where, u32 word) { return m.ram.store(site, where, word) == Status::ok; };
    const auto peek = [&](u32 where) { return Step(m, 0x1000, 1).load(where, 4); };
    const auto pointer = [&] { return Step(m, 0x1000, 1).reg(pcode::integer::esp, 4); };
    const auto move = [&](Word where) {
        Step s(m, 0x1000, 1);
        s.put(pcode::integer::esp, 4, where);
        s.retire();
    };
    const auto refused = [&](auto transfer, Stop reason, CallStatus status) {
        const auto depth = m.policy.depth();
        const auto budget = m.remaining;
        const auto before = pointer();
        try {
            transfer();
        } catch (const Fault& f) {
            return f.reason == reason && f.call == status && m.policy.depth() == depth &&
                   m.remaining == budget && pointer() == before;
        }
        return false;
    };

    move(0x4800);
    Step(m, 0x1010, 5).call(0x1000, 0x1100, 0x1015);
    CHECK(pointer() == 0x47fc && peek(0x47fc) == 0x1015);
    move(0x47f4);
    Step(m, 0x1108, 5).call(0x1100, 0x1300, 0x110d);
    CHECK(pointer() == 0x47f0 && peek(0x47f0) == 0x110d);
    const auto open_ret = [&] { Step(m, 0x1320, 1).ret(0); };
    CHECK(refused(open_ret, Stop::bad_return, return_mismatch));
    move(0x47c4);
    CHECK(refused(open_ret, Stop::bad_return, return_mismatch));
    CHECK(poke(0x47c4, 0x110d) && poke(0x47f0, 0xdeadbeef));
    auto next = Step(m, 0x1320, 1).ret(0);
    CHECK(next.owner == 0x1100 && next.pc == 0x110d && pointer() == 0x47c8);

    // A CALL that would push into the live frame leaves that word alone.
    move(0x47fc);
    CHECK(poke(0x47f8, 0x11111111));
    CHECK(refused([&] { Step(m, 0x1120, 5).call(0x1100, 0x1200, 0x1125); }, Stop::bad_call, stack_bounds));
    CHECK(peek(0x47f8) == 0x11111111);

    move(0x47c8);
    Step(m, 0x1140, 5).call(0x1100, 0x1400, 0x1145);
    CHECK(pointer() == 0x47c4 && peek(0x47c4) == 0x1145);
    CHECK(poke(0x47f8, 0x1145));
    move(0x47f8);
    next = Step(m, 0x1410, 1).ret(0);
    CHECK(next.owner == 0x1100 && next.pc == 0x1145 && pointer() == 0x47fc);

    // The caller's own return word must have survived the whole frame lifetime.
    CHECK(poke(0x47fc, 0x1016));
    CHECK(refused([&] { Step(m, 0x1145, 1).ret(0); }, Stop::bad_return, return_mismatch));
    CHECK(poke(0x47fc, 0x1015));
    next = Step(m, 0x1145, 1).ret(0);
    CHECK(next.owner == 0x1000 && next.pc == 0x1015 && pointer() == 0x4800 && m.policy.depth() == 0);
    return 0;
}

}  // namespace frame_fidelity

int main() { return frame_fidelity::guest_words(); }
