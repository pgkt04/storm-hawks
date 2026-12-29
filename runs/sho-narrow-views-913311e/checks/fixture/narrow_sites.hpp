#pragma once
#include "pcode_runtime.hpp"
#include <array>

// No live MSVCP80 object lifetime has a grant. Synthetic boundary tests
// supply their own invented, explicitly scoped input spans.
namespace whole::narrow_detail {
using pcode::u32;
struct Rule { u32 pc, delta; };
inline constexpr std::array<Rule, 0> rules{};
}
