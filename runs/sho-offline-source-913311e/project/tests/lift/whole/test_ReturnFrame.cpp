#include "return_frame.hpp"

// Synthetic addresses only. Expected values are written out, not recomputed from the header.
namespace return_frame_test {
using namespace whole::return_frame;

constexpr Stack stack{0x1000, 0x2000};
constexpr Word resume = 0x401234;

constexpr bool same(Plan plan, Word slot, Word next, Word base) {
    return plan.verdict == Verdict::ok && plan.return_slot == slot && plan.next_esp == next && plan.frame_base == base;
}
constexpr bool refused(Plan plan, Verdict why) {
    return plan.verdict == why && !plan.return_slot && !plan.next_esp && !plan.frame_base;
}

// Caller entry 0x1800: PUSH 0x20, PUSH table, CALL -> helper slot 0x17f4.
constexpr auto opening = plan_open(stack, {0x1800, 0x17f4, 0x20});
static_assert(same(opening, 0x17b8, 0x17bc, 0x17fc));
static_assert(check(opening, resume, 0x17b8, resume) == Verdict::ok);
static_assert(check(opening, resume, 0x17f4, resume) == Verdict::wrong_slot);
static_assert(check(opening, resume, 0x17bc, resume) == Verdict::wrong_slot);
static_assert(check(opening, resume, 0x17b8, resume + 1) == Verdict::wrong_resume);

// A balanced body calls the close helper from ESP 0x17bc; the caller regains its entry ESP.
constexpr auto closing = plan_close(stack, {0x1800, 0x17b8, 0x20});
static_assert(same(closing, 0x17fc, 0x1800, 0x17fc));
static_assert(check(closing, resume, 0x17fc, resume) == Verdict::ok);
static_assert(check(closing, resume, 0x17b8, resume) == Verdict::wrong_slot);

// The outermost body has no enclosing shadow frame; its entry ESP may be the stack end.
static_assert(same(plan_open(stack, {0x2000, 0x1ff4, 8}), 0x1fd0, 0x1fd4, 0x1ffc));
static_assert(same(plan_close(stack, {0x2000, 0x1fd0, 8}), 0x1ffc, 0x2000, 0x1ffc));

// Lowest slot that still fits, then one word less.
static_assert(same(plan_open(stack, {0x1030, 0x1024, 8}), 0x1000, 0x1004, 0x102c));
static_assert(refused(plan_open(stack, {0x102c, 0x1020, 8}), Verdict::outside_stack));

static_assert(refused(plan_open(stack, {0x1800, 0x17f0, 0x20}), Verdict::not_enclosed));
static_assert(refused(plan_close(stack, {0x1800, 0x17b4, 0x20}), Verdict::unbalanced));
static_assert(refused(plan_close(stack, {0x1800, 0x17bc, 0x20}), Verdict::unbalanced));
static_assert(refused(plan_close(stack, {0x1800, 0x17b8, 0x24}), Verdict::unbalanced));
static_assert(refused(plan_open(stack, {0x1800, 0x17f4, 4}), Verdict::bad_frame_size));
static_assert(refused(plan_open(stack, {0x1800, 0x17f4, 0xfffffff8}), Verdict::bad_frame_size));
static_assert(refused(plan_open(stack, {0x1800, 0x17f4, 0x22}), Verdict::misaligned));
static_assert(refused(plan_open(stack, {0x1802, 0x17f6, 0x20}), Verdict::misaligned));
static_assert(refused(plan_open(stack, {0x2004, 0x1ff8, 8}), Verdict::outside_stack));
static_assert(refused(plan_open({0x2000, 0x1000}, {0x1800, 0x17f4, 8}), Verdict::bad_stack));
static_assert(check(plan_close(stack, {0x1800, 0x17b4, 0x20}), resume, 0, resume) == Verdict::unbalanced);
}  // namespace return_frame_test

int main() { return 0; }
