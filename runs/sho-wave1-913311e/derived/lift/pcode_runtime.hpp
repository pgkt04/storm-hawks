// Support code for mechanically emitted Ghidra raw P-Code. Contains P-Code
// semantics and the host contract only: no game logic, no host implementation.
#pragma once

#include <array>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <type_traits>

namespace pcode {

static_assert(std::endian::native == std::endian::little,
              "varnode storage is little-endian");

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;

// Raw encodings. No host floating-point type is ever used for guest values.
struct F32 { u32 bits; };
struct F80 { std::array<u8, 10> bytes; };
static_assert(sizeof(F32) == 4 && sizeof(F80) == 10);

// Ghidra register space; aliasing registers overlap here as they do there.
// The caller supplies every byte: there is no default machine state.
template <std::size_t Size>
struct RegisterFile { std::array<u8, Size> bytes; };

template <class T, u32 Offset>
struct Register {};

template <std::size_t Size, class T, u32 Offset>
[[nodiscard]] T get(const RegisterFile<Size>& s, Register<T, Offset>) noexcept {
    static_assert(Offset + sizeof(T) <= Size);
    T value;
    std::memcpy(&value, s.bytes.data() + Offset, sizeof(T));
    return value;
}

template <std::size_t Size, class T, u32 Offset>
void set(RegisterFile<Size>& s, Register<T, Offset>,
         const std::type_identity_t<T>& value) noexcept {
    static_assert(Offset + sizeof(T) <= Size);
    std::memcpy(s.bytes.data() + Offset, &value, sizeof(T));
}

template <std::unsigned_integral T>
[[nodiscard]] constexpr T int_add(T a, T b) noexcept { return static_cast<T>(a + b); }

template <std::unsigned_integral T>
[[nodiscard]] constexpr T int_sub(T a, T b) noexcept { return static_cast<T>(a - b); }

template <std::unsigned_integral T>
[[nodiscard]] constexpr T int_and(T a, T b) noexcept { return static_cast<T>(a & b); }

template <std::unsigned_integral T>
[[nodiscard]] constexpr u8 int_equal(T a, T b) noexcept { return a == b; }

template <std::unsigned_integral T>
[[nodiscard]] constexpr u8 int_sless(T a, T b) noexcept {
    return static_cast<std::make_signed_t<T>>(a) < static_cast<std::make_signed_t<T>>(b);
}

template <std::unsigned_integral T>
[[nodiscard]] constexpr u8 int_carry(T a, T b) noexcept {
    return static_cast<T>(a + b) < a;
}

template <std::unsigned_integral T>
[[nodiscard]] constexpr u8 int_scarry(T a, T b) noexcept {
    const T r = static_cast<T>(a + b);
    return static_cast<u8>(static_cast<T>((a ^ r) & (b ^ r)) >>
                           (std::numeric_limits<T>::digits - 1));
}

template <std::unsigned_integral T>
[[nodiscard]] constexpr u8 popcount(T a) noexcept {
    return static_cast<u8>(std::popcount(a));
}

// Position of an effect: instruction VA, its byte length, P-Code op index.
struct Site {
    static constexpr u16 whole_instruction = 0xffff;
    u32 va;
    u8 length;
    u16 op;
};

struct Insn {
    u32 va;
    u8 length;
    [[nodiscard]] constexpr Site at(u16 op) const noexcept { return {va, length, op}; }
};

// Every value except ok is defined by the host and stops the instruction.
enum class Status : u32 { ok = 0 };

// x87 stack use derived from the P-Code of one instruction. Bit i of
// st_read is ST(i) as numbered before the instruction.
struct X87Shape {
    std::int8_t stack_delta;  // +1 push, -1 pop
    u8 st_read;
};

enum class ExitKind : u8 {
    call,         // target = callee, continuation = return address already pushed
    ret,          // target = EIP value loaded by the return
    fallthrough,  // target = first address after the region
    stopped,      // host refused site; guest registers are as before the instruction
    not_entry,    // target is not an emitted instruction boundary
};

struct Exit {
    ExitKind kind;
    Site site;
    u32 target;
    u32 continuation;
    Status status;
};

// Effects the P-Code leaves open. There is deliberately no default host.
//
// load/store: guest linear access, including fault detection. A failed store
//   must leave memory unchanged. Bytes are little-endian.
// float2float/float_add/float_mult: x87 arithmetic on raw encodings under the
//   current control word (precision and rounding), including NaN, denormal,
//   invalid and empty-register responses. Operand order is P-Code order.
//   Return non-ok when an unmasked exception suppresses the result.
// x87_begin: before any guest change. Checks device availability and pending
//   exceptions and opens a transaction. Non-ok means no transaction is open.
// x87_commit: closes it. The host applies what P-Code omits: TOP, tags, status
//   and condition bits, last opcode, data pointer, selectors. After a pop the
//   P-Code leaves a copy of ST7 where hardware exposes the popped register.
// x87_abort: discards it; emitted code has restored the guest registers.
// add_adjust_flag: P-Code for ADD has no AF. Operands are the pre-add values.
template <class H, class State>
concept Host = requires(H& h, State& s, const State& cs, Site site, u32 word,
                        u32& word_out, F32 single, F32& single_out, F80 ext,
                        F80& ext_out, X87Shape shape) {
    { h.load(site, word, word_out) } -> std::same_as<Status>;
    { h.store(site, word, word) } -> std::same_as<Status>;
    { h.float2float(site, single, ext_out) } -> std::same_as<Status>;
    { h.float2float(site, ext, single_out) } -> std::same_as<Status>;
    { h.float_add(site, ext, ext, ext_out) } -> std::same_as<Status>;
    { h.float_mult(site, ext, ext, ext_out) } -> std::same_as<Status>;
    { h.x87_begin(site, shape, cs) } -> std::same_as<Status>;
    { h.x87_commit(site, shape, s) } -> std::same_as<void>;
    { h.x87_abort(site) } -> std::same_as<void>;
    { h.add_adjust_flag(site, word, word) } -> std::same_as<void>;
};

}  // namespace pcode
