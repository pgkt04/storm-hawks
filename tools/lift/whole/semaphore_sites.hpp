#pragma once

#include "pcode_runtime.hpp"

// Creation only, from the approved synchronization roots. No wait or close.
namespace whole::semaphore_guest {
using pcode::u32;
struct Rule { u32 pc, save, cell; };
inline constexpr Rule rules[] = {
    {0x89725bu, 0x897266u, 0xa67558u},
    {0x89728bu, 0x897296u, 0xa6755cu},
};
} // namespace whole::semaphore_guest
