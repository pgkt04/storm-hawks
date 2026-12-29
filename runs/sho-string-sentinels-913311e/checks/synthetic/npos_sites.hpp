#pragma once

#include "pcode_runtime.hpp"
#include <array>

// Fixture only. These are invented PCs, not addresses in any image or program.
#if !defined(SENTINEL_GUARD_SET) || SENTINEL_GUARD_SET < 1 || SENTINEL_GUARD_SET > 3
#error Select 1 (narrow), 2 (wide), or 3 (both) in the isolated synthetic include root
#endif

namespace whole::npos_guest {
using pcode::u32;
struct Rule { u32 pc, slot, reg; };
#if defined(SENTINEL_GUARD_BAD) && SENTINEL_GUARD_BAD == 8
inline constexpr std::array<Rule, 0> rules{};
#else
inline constexpr Rule rules[] = {
#if defined(SENTINEL_GUARD_BAD) && SENTINEL_GUARD_BAD == 7
    {0, 0x8a434c, 0},
#endif
#if SENTINEL_GUARD_SET & 1
    {0x1100, 0x8a434c, 0}, {0x1220, 0x8a434c, 8}, {0x1380, 0x8a434c, 4},
#endif
#if SENTINEL_GUARD_SET & 2
    {0x1440, 0x8a4258, 4}, {0x1510, 0x8a4258, 0}, {0x16c0, 0x8a4258, 8},
#endif
#if defined(SENTINEL_GUARD_BAD)
#if SENTINEL_GUARD_BAD == 1
    {0x1800, 0x8a425c, 0}, // adjacent, unauthorized profile selector
#elif SENTINEL_GUARD_BAD == 2
    {0x1800, 0x8a434c, 12}, // unsupported register
#elif SENTINEL_GUARD_BAD == 3
    {0x16c0, 0x8a434c, 0}, // duplicate PC, different destination and slot
#elif SENTINEL_GUARD_BAD == 4
    {0x16c5, 0x8a434c, 0}, // previous six-byte interval still active
#elif SENTINEL_GUARD_BAD == 5
    {0xfffffffb, 0x8a434c, 0}, // no representable successor
#elif SENTINEL_GUARD_BAD == 6
    {0x1090, 0x8a434c, 0}, // nonoverlapping but descending
#elif SENTINEL_GUARD_BAD != 7
#error Unknown negative fixture
#endif
#endif
};
#endif
} // namespace whole::npos_guest
