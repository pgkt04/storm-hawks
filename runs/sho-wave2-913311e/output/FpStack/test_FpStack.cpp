// Synthetic controls for fp_stack.hpp. No client bytes, addresses or generated
// code. Exit 0: all passed; otherwise the failing line is printed.
#include "fp_stack.hpp"

#include <cstdio>

using namespace pcode;

namespace {

using State = RegisterFile<0x117a>;
constexpr u16 whole = Site::whole_instruction;
constexpr Site here{0x1000, 2, whole};
constexpr X87Shape push{1, 0}, pop{-1, 1}, pop_binary{-1, 3}, unary{0, 1};

#define CHECK(x) do { if (!(x)) return __LINE__; } while (false)

constexpr F80 tagged(u8 seed) {
    F80 v{};
    for (u8& b : v.bytes) b = seed++;
    return v;
}
constexpr bool eq(const F80& a, const F80& b) { return a.bytes == b.bytes; }
constexpr F80 st(const State& s, unsigned i) {
    F80 v{};
    for (unsigned n = 0; n < 10; ++n) v.bytes[n] = s.bytes[0x1100 + 0x10 * i + n];
    return v;
}
constexpr void put(State& s, unsigned i, const F80& v) {
    for (unsigned n = 0; n < 10; ++n) s.bytes[0x1100 + 0x10 * i + n] = v.bytes[n];
}
// Register copies as Ghidra P-Code orders them; a pop leaves ST7 unwritten.
constexpr void rotate_push(State& s, const F80& value) {
    for (unsigned i = 7; i > 0; --i) put(s, i, st(s, i - 1));
    put(s, 0, value);
}
constexpr void rotate_pop(State& s) {
    for (unsigned i = 0; i < 7; ++i) put(s, i, st(s, i + 1));
}
constexpr State filled() {
    State s{};
    for (std::size_t i = 0; i < s.bytes.size(); ++i) s.bytes[i] = static_cast<u8>(i * 37 + 11);
    for (unsigned i = 0; i < 8; ++i) put(s, i, tagged(static_cast<u8>(16 * i)));
    return s;
}

// Independent physical view: fixed registers, moving TOP.
struct Physical {
    std::array<F80, 8> r;
    unsigned top;
    u8 occupied;
};
constexpr Physical view(const State& s, unsigned top, u8 occupied) {
    Physical p{{}, top, occupied};
    for (unsigned i = 0; i < 8; ++i) p.r[(top + i) % 8] = st(s, i);
    return p;
}
constexpr bool agrees(const Physical& p, const FpStack& f, const State& s) {
    if (f.fault() != Status::ok || f.active() || f.top() != p.top || f.occupied() != p.occupied)
        return false;
    for (unsigned i = 0; i < 8; ++i)
        if (!eq(st(s, i), p.r[(p.top + i) % 8])) return false;
    return true;
}

// Fill from empty, overflow, drain with and without a result, underflow, refill.
constexpr int cycle(unsigned top) {
    State s = filled();
    const State original = s;
    FpStack f(static_cast<u8>(top), 0);
    Physical p = view(s, top, 0);
    for (unsigned n = 0; n < 8; ++n) {
        const F80 value = tagged(static_cast<u8>(0x80 + n));
        CHECK(f.x87_begin(here, push, s) == Status::ok);
        rotate_push(s, value);
        f.x87_commit(here, push, s);
        p.top = (p.top + 7) % 8;
        p.r[p.top] = value;
        p.occupied = static_cast<u8>(p.occupied | 1u << p.top);
        CHECK(agrees(p, f, s));
    }
    const State full = s;
    CHECK(f.occupied() == 0xff && f.top() == top);
    CHECK(f.x87_begin(here, push, s) == FpStack::stack_overflow);
    CHECK(s.bytes == full.bytes && agrees(p, f, s));
    for (unsigned n = 0; n < 8; ++n) {
        const bool binary = n % 2 == 0;
        const X87Shape shape = binary ? pop_binary : pop;
        CHECK(f.x87_begin(here, shape, s) == Status::ok);
        CHECK(f.arithmetic_status() == (binary ? Status::ok : FpStack::unsupported_shape));
        if (binary) {
            const F80 result = tagged(static_cast<u8>(0xc0 + n));
            put(s, 1, result);
            p.r[(p.top + 1) % 8] = result;
        }
        rotate_pop(s);
        f.x87_commit(here, shape, s);
        p.occupied = static_cast<u8>(p.occupied & ~(1u << p.top));
        p.top = (p.top + 1) % 8;
        CHECK(agrees(p, f, s));  // includes the popped bytes at ST7
    }
    CHECK(f.occupied() == 0 && f.top() == top);
    CHECK(f.x87_begin(here, pop, s) == FpStack::stack_underflow);
    CHECK(f.x87_begin(here, unary, s) == FpStack::stack_underflow);
    CHECK(f.x87_begin(here, push, s) == Status::ok);  // a refusal is not permanent
    // Only the ten bytes of each ST register may differ: not padding, not the
    // integer sign flag (0x207), not the control block at 0x10a0..0x10af.
    for (std::size_t i = 0; i < s.bytes.size(); ++i)
        if (i < 0x1100 || i % 16 >= 10) CHECK(s.bytes[i] == original.bytes[i]);
    return 0;
}

// With one register present, an operand below it is empty.
constexpr int partial(unsigned top) {
    State s = filled();
    FpStack f(static_cast<u8>(top), static_cast<u8>(1u << top));
    CHECK(f.x87_begin(here, pop_binary, s) == FpStack::stack_underflow);
    CHECK(f.x87_begin(here, X87Shape{1, 2}, s) == FpStack::stack_underflow);
    CHECK(f.x87_begin(here, unary, s) == Status::ok);
    put(s, 0, tagged(0xe0));
    f.x87_commit(here, unary, s);
    CHECK(f.fault() == Status::ok && f.top() == top && f.occupied() == 1u << top);
    CHECK(eq(st(s, 0), tagged(0xe0)));
    CHECK(f.x87_begin(here, X87Shape{1, 1}, s) == Status::ok);
    rotate_push(s, st(s, 0));
    f.x87_commit(here, X87Shape{1, 1}, s);
    CHECK(f.fault() == Status::ok && f.top() == (top + 7) % 8);
    return 0;
}

constexpr int aborts() {
    for (const X87Shape shape : {push, pop_binary}) {
        State s = filled();
        const State original = s;
        FpStack f(6, 0xc0);
        CHECK(f.x87_begin(here, shape, s) == Status::ok);
        if (shape.stack_delta > 0) rotate_push(s, tagged(0xf0)); else rotate_pop(s);
        s = original;  // as emitted code does before the call
        f.x87_abort(Site{here.va, here.length, 4});
        CHECK(!f.active() && f.fault() == Status::ok && f.top() == 6 && f.occupied() == 0xc0);
        FpStack lost = f;
        CHECK(f.x87_begin(here, shape, s) == Status::ok);  // retry
        put(s, 3, tagged(0xf0));                           // restoration incomplete
        CHECK(lost.x87_begin(here, shape, s) == FpStack::image_mismatch);
        CHECK(lost.x87_begin(here, shape, original) == FpStack::image_mismatch);
        CHECK(lost.fault() == FpStack::image_mismatch);
    }
    return 0;
}

constexpr int shapes() {
    const State s = filled();
    FpStack f(0, 0x7f);
    for (const X87Shape bad : {X87Shape{-2, 3}, X87Shape{2, 0}, X87Shape{0, 0}, X87Shape{-1, 0},
                               X87Shape{-1, 2}, X87Shape{0, 7}, X87Shape{1, 3}}) {
        CHECK(f.x87_begin(here, bad, s) == FpStack::unsupported_shape);
        CHECK(!f.active() && f.fault() == Status::ok);
    }
    CHECK(FpStack(8, 0).x87_begin(here, push, s) == FpStack::bad_state);
    CHECK(FpStack(5, 0).status_word(0xc7ff) == 0xefff);
    CHECK(FpStack::fninit().top() == 0 && FpStack::fninit().occupied() == 0);
    return 0;
}

constexpr int wrong_images() {
    {   // push that did not move the stack
        State s = filled();
        FpStack f(0, 0);
        CHECK(f.x87_begin(here, push, s) == Status::ok);
        put(s, 0, tagged(0xf0));
        f.x87_commit(here, push, s);
        CHECK(f.fault() == FpStack::image_mismatch && f.top() == 0 && f.occupied() == 0);
        CHECK(f.x87_begin(here, push, s) == FpStack::image_mismatch);
    }
    {   // pop that did not move the stack
        State s = filled();
        FpStack f(0, 1);
        CHECK(f.x87_begin(here, pop, s) == Status::ok);
        f.x87_commit(here, pop, s);
        CHECK(f.fault() == FpStack::image_mismatch && f.top() == 0 && f.occupied() == 1);
    }
    {   // pop where ST7 was already changed
        State s = filled();
        FpStack f(0, 1);
        CHECK(f.x87_begin(here, pop, s) == Status::ok);
        rotate_pop(s);
        put(s, 7, tagged(0xf0));
        f.x87_commit(here, pop, s);
        CHECK(f.fault() == FpStack::image_mismatch);
    }
    {   // FST ST(3): destination is not in the shape
        State s = filled();
        FpStack f(0, 1);
        CHECK(f.x87_begin(here, unary, s) == Status::ok);
        put(s, 3, st(s, 0));
        f.x87_commit(here, unary, s);
        CHECK(f.fault() == FpStack::image_mismatch);
    }
    {   // result written to the last register, then popped
        State s = filled();
        const F80 popped = st(s, 0);
        FpStack f(0, 0x81);
        const X87Shape last{-1, 0x81};
        CHECK(f.x87_begin(here, last, s) == Status::ok);
        put(s, 7, tagged(0xf0));
        rotate_pop(s);
        f.x87_commit(here, last, s);
        CHECK(f.fault() == Status::ok && f.top() == 1 && f.occupied() == 0x80);
        CHECK(eq(st(s, 6), tagged(0xf0)) && eq(st(s, 7), popped));
    }
    return 0;
}

constexpr int phases() {
    State s = filled();
    const Site other{here.va + 2, here.length, whole};
    FpStack idle(0, 0);
    CHECK(idle.arithmetic_status() == FpStack::bad_phase && idle.fault() == Status::ok);
    FpStack open = idle;
    CHECK(open.x87_begin(here, push, s) == Status::ok);
    FpStack f = open;
    CHECK(f.x87_begin(here, push, s) == FpStack::bad_phase && !f.active());
    f = open; f.x87_commit(other, push, s);
    CHECK(f.fault() == FpStack::bad_phase);
    f = open; f.x87_commit(here, X87Shape{1, 1}, s);
    CHECK(f.fault() == FpStack::bad_phase);
    f = open; f.x87_abort(other);
    CHECK(f.fault() == FpStack::bad_phase);
    f = idle; f.x87_commit(here, push, s);
    CHECK(f.fault() == FpStack::bad_phase);
    f = idle; f.x87_abort(here);
    CHECK(f.fault() == FpStack::bad_phase);
    f = idle;
    CHECK(f.x87_begin(Site{here.va, here.length, 0}, push, s) == FpStack::bad_phase);
    CHECK(s.bytes == filled().bytes);
    return 0;
}

// Signature check only: these members are never defined or called.
struct Declared : FpStack {
    using FpStack::FpStack;
    Status load(Site, u32, u32&);
    Status store(Site, u32, u32);
    Status float2float(Site, F32, F80&);
    Status float2float(Site, F80, F32&);
    Status float_add(Site, F80, F80, F80&);
    Status float_mult(Site, F80, F80, F80&);
    void add_adjust_flag(Site, u32, u32);
};
static_assert(Host<Declared, State>);

static_assert(partial(0) == 0);
static_assert(shapes() == 0);
static_assert(phases() == 0);

}  // namespace

int main() {
    int line = 0;
    for (unsigned top = 0; top < 8 && !line; ++top) {
        line = cycle(top);
        if (!line) line = partial(top);
    }
    if (!line) line = aborts();
    if (!line) line = shapes();
    if (!line) line = wrong_images();
    if (!line) line = phases();
    if (line) std::printf("FAIL test_FpStack.cpp:%d\n", line);
    else std::puts("PASS test_FpStack");
    return line != 0;
}
