#pragma once

#include "pcode_runtime.hpp"

namespace whole {

// Only guest addresses. The three intervening words are not modeled fields.
struct ThreadPrefix32 {
    pcode::u32 exception_list;
    pcode::u32 stack_base;
    pcode::u32 stack_limit;
    std::array<pcode::u32, 3> reserved;
    pcode::u32 self;
};
static_assert(offsetof(ThreadPrefix32, exception_list) == 0x00);
static_assert(offsetof(ThreadPrefix32, stack_base) == 0x04);
static_assert(offsetof(ThreadPrefix32, stack_limit) == 0x08);
static_assert(offsetof(ThreadPrefix32, self) == 0x18);
static_assert(sizeof(ThreadPrefix32) == 0x1c);

// initialize_thread validates then maps the full [stack_lo, stack_hi) interval.
constexpr auto thread_prefix(pcode::u32 guest_base, pcode::u32 stack_lo, pcode::u32 stack_hi) {
    constexpr pcode::u32 empty_exception_list = 0xffffffffu;
    const ThreadPrefix32 tib{empty_exception_list, stack_hi, stack_lo, {}, guest_base};
    return std::bit_cast<std::array<pcode::u8, sizeof(tib)>>(tib);
}

}  // namespace whole
