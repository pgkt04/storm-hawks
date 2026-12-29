#pragma once

#include "pcode_runtime.hpp"

// Projection of runs/sho-string-sentinels-913311e/approved.tsv, SHA-256
// 444c7c8455ee507748b2592ec8fc1ba69fe620ad578bef77750c370bef86b5ba. Only literal caller metadata.
namespace whole::npos_guest {
using pcode::u32;
struct Rule { u32 pc, slot, reg; };
inline constexpr Rule rules[] = {
    {0x401751u, 0x8a434cu, 0x0u},
    {0x4017c1u, 0x8a434cu, 0x0u},
    {0x401821u, 0x8a434cu, 0x0u},
    {0x8974b0u, 0x8a434cu, 0x0u},
};
} // namespace whole::npos_guest
