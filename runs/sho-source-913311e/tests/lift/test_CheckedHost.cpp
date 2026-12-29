#include "checked_host.hpp"
#include <cstdio>

using namespace pcode;
using State = RegisterFile<FpStack::st_base + 8 * FpStack::st_stride>;
static_assert(Host<CheckedHost, State>);
static constexpr Register<F80, FpStack::st_base> st0{};
static constexpr Site instruction{0x1000, 3, Site::whole_instruction};
static constexpr Site operand{0x1000, 3, 2};
static constexpr X87Shape store{0, 1};

#define REQUIRE(expr) do { if (!(expr)) { std::fprintf(stderr, "failure on line %d: %s\n", __LINE__, #expr); return 1; } } while (0)

int main() {
    State state{};
    CheckedHost host(FpStack(0, 1));
    REQUIRE(host.fp.restore(0x037f, 0x0200) == Status::ok);
    REQUIRE(host.memory.map_page(operand, 0, GuestMemory::Rights::read_write) == Status::ok);
    const F32 one{0x3f800000};
    F80 ext{};
    REQUIRE(fp_widen(one, ext) == Status::ok);
    set(state, st0, ext);
    F32 result{};
    REQUIRE(host.x87_begin(instruction, store, state) == Status::ok);
    REQUIRE(host.float2float(operand, ext, result) == Status::ok && result.bits == one.bits);
    REQUIRE(host.store(operand, 4095, result.bits) == GuestMemory::unmapped);
    host.x87_abort(operand);
    REQUIRE(host.fp.status() == 0x0200 && host.stack.occupied() == 1);
    REQUIRE(host.x87_begin(instruction, store, state) == Status::ok);
    REQUIRE(host.float2float(operand, ext, result) == Status::ok);
    REQUIRE(host.store(operand, 5, result.bits) == Status::ok);
    u32 word = 1;
    REQUIRE(host.load(operand, 5, word) == Status::ok && word == 0);
    host.x87_commit(instruction, store, state);
    REQUIRE(host.load(operand, 5, word) == Status::ok && word == one.bits);
    REQUIRE(host.fp.status() == 0 && host.stack.top() == 0);
    REQUIRE(host.x87_begin(instruction, store, state) == Status::ok);
    F80 widened{}, multiplied{};
    REQUIRE(host.float2float(operand, F32{0x40000000}, widened) == Status::ok);
    REQUIRE(host.float_mult(operand, ext, widened, multiplied) == Status::ok);
    REQUIRE(multiplied.bytes == widened.bytes);
    set(state, st0, multiplied);
    host.x87_commit(instruction, store, state);
    REQUIRE(host.fp.set_control(0x027f) == Status::ok);
    REQUIRE(host.x87_begin(instruction, store, state) == Status::ok);
    REQUIRE(host.float2float(operand, one, widened) == Status::ok);
    REQUIRE(host.float_mult(operand, multiplied, widened, ext) == FpStatus::unsupported);
    host.x87_abort(operand);
    REQUIRE(host.fp.set_control(0x037f) == Status::ok);
    host.add_adjust_flag(operand, 15, 1);
    REQUIRE(host.flags.read(Flags::af) == Flags::af);
    host.imul_flags(0);
    REQUIRE(!host.flags.read(Flags::af) && host.flags.read(Flags::cf | Flags::of) == 0);
    REQUIRE(host.x87_begin(instruction, store, state) == Status::ok);
    REQUIRE(host.float2float(operand, multiplied, result) == Status::ok);
    REQUIRE(host.store(operand, 5, result.bits) == Status::ok);
    set(state, st0, F80{});
    try {
        host.x87_commit(instruction, store, state);
        return 1;
    } catch (CommitError err) {
        REQUIRE(err.status == FpStack::image_mismatch);
        REQUIRE(host.load(operand, 5, word) == Status::ok && word == one.bits);
    }
    return 0;
}
