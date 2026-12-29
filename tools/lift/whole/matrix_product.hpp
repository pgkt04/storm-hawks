#pragma once

#include "matrix_wire.hpp"
#include "scalar32.hpp"

#include <array>
#include <cstddef>
#include <span>

namespace whole::matrix_wire {

using Vector = std::array<u32, 3>;
static_assert(sizeof(Vector) == 12);

namespace detail {
[[nodiscard]] inline bool exact(sse32::Op op, u32 a, u32 b, u32& out) noexcept {
    sse32::Result result;
    if (sse32::compute(op, a, b, result) != pcode::Status::ok || result.exceptions) return false;
    out = result.bits;
    return true;
}

// Row-vector times matrix, under the boundary's round-to-nearest-even profile.
// Check all four columns, including a possible packed fourth lane for N == 3.
template<std::size_t N>
[[nodiscard]] inline bool exact_row(std::span<u32, N> staged, std::span<const u32, N> row,
                                    const Matrix& right) noexcept {
    static_assert(N == 3 || N == 4);
    for (std::size_t col = 0; col < 4; ++col) {
        // Each new bit extends every nonempty subset already checked. This
        // proves representability once per subset: every node in any other
        // reduction adds disjoint subsets to the very same exact real sum.
        std::array<u32, 1u << N> sums;
        for (std::size_t i = 0; i < N; ++i) {
            const std::size_t bit = 1u << i;
            if (!exact(sse32::Op::mul, row[i], right[4 * i + col], sums[bit])) return false;
            for (std::size_t mask = 1; mask < bit; ++mask) {
                if (!exact(sse32::Op::add, sums[mask], sums[bit], sums[bit + mask])) return false;
            }
        }
        // Exact cancellation or any +0 among zero terms gives +0. Only
        // all -0 products yield -0; an initial +0 would change that sign.
        if (sums.back() == 0x80000000u) return false;
        if (col < N) staged[col] = sums.back();
    }
    return true;
}
} // namespace detail

[[nodiscard]] inline bool multiply(Matrix& out, const Matrix& left, const Matrix& right) noexcept {
    Matrix staged;
    for (std::size_t i = 0; i < left.size(); i += 4) {
        const std::span<const u32, 4> row(left.data() + i, 4);
        const std::span<u32, 4> dst(staged.data() + i, 4);
        if (!detail::exact_row(dst, row, right)) return false;
    }
    out = staged;
    return true;
}

[[nodiscard]] inline bool transform_normal(Vector& out, const Vector& in, const Matrix& right) noexcept {
    // No translation. A homogeneous zero times any admissible fourth-row
    // word contributes only a signed zero; no fourth vector word is read.
    for (std::size_t i = 12; i < right.size(); ++i) {
        if (!detail::admissible(right[i])) return false;
    }
    Vector staged;
    if (!detail::exact_row<3>(staged, in, right)) return false;
    out = staged;
    return true;
}

} // namespace whole::matrix_wire
