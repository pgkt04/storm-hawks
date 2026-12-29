#pragma once

#include "pcode_runtime.hpp"

#include <array>
#include <cstddef>

namespace whole::matrix_wire {

using pcode::u32;
using Matrix = std::array<u32, 16>;
static_assert(sizeof(Matrix) == 64);

namespace detail {
inline constexpr u32 one = 0x3f800000u;

[[nodiscard]] constexpr bool admissible(u32 word) noexcept {
    const u32 magnitude = word & 0x7fffffffu;
    return magnitude == 0 || (magnitude >= 0x00800000u && magnitude < 0x7f800000u);
}
} // namespace detail

// D3DX uses row vectors: translation occupies _41, _42, _43.
[[nodiscard]] constexpr bool translation(Matrix& out, u32 x, u32 y, u32 z) noexcept {
    if (!detail::admissible(x) || !detail::admissible(y) || !detail::admissible(z)) return false;
    out = {detail::one, 0, 0, 0,
           0, detail::one, 0, 0,
           0, 0, detail::one, 0,
           x, y, z, detail::one};
    return true;
}

[[nodiscard]] constexpr bool scaling(Matrix& out, u32 x, u32 y, u32 z) noexcept {
    if (!detail::admissible(x) || !detail::admissible(y) || !detail::admissible(z)) return false;
    out = {x, 0, 0, 0,
           0, y, 0, 0,
           0, 0, z, 0,
           0, 0, 0, detail::one};
    return true;
}

[[nodiscard]] constexpr bool transpose(Matrix& out, const Matrix& in) noexcept {
    Matrix staged;
    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t col = 0; col < 4; ++col) {
            const u32 word = in[4 * row + col];
            if (!detail::admissible(word)) return false;
            staged[4 * col + row] = word;
        }
    }
    // All source reads precede publication, including when &in == &out.
    out = staged;
    return true;
}

} // namespace whole::matrix_wire
