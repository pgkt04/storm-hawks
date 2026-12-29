#pragma once

#include "pcode_runtime.hpp"
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>

namespace pcode {

using u64 = std::uint64_t;

namespace int_ops_detail {
template<class T>
concept Word = std::unsigned_integral<T> &&
    (sizeof(T) == 1 || sizeof(T) == 2 || sizeof(T) == 4 || sizeof(T) == 8) &&
    (std::numeric_limits<T>::digits == 8 * sizeof(T));
} // namespace int_ops_detail

template<int_ops_detail::Word T>
[[nodiscard]] constexpr T int_mult(T a, T b) noexcept {
    // Small unsigned types would otherwise promote to signed int.
    return static_cast<T>(static_cast<u64>(a) * static_cast<u64>(b));
}

template<int_ops_detail::Word T>
[[nodiscard]] constexpr u8 int_notequal(T a, T b) noexcept {
    return static_cast<u8>(a != b);
}

template<int_ops_detail::Word To, int_ops_detail::Word From>
    requires (sizeof(To) > sizeof(From))
[[nodiscard]] constexpr To int_zext(From a) noexcept {
    return static_cast<To>(a);
}

template<int_ops_detail::Word To, int_ops_detail::Word From>
    requires (sizeof(To) > sizeof(From))
[[nodiscard]] constexpr To int_sext(From a) noexcept {
    constexpr u64 sign = u64{1} << (std::numeric_limits<From>::digits - 1);
    return static_cast<To>((static_cast<u64>(a) ^ sign) - sign);
}

template<int_ops_detail::Word To, std::size_t ByteOffset, int_ops_detail::Word From>
    requires (sizeof(To) <= sizeof(From) && ByteOffset <= sizeof(From) - sizeof(To))
[[nodiscard]] constexpr To subpiece(From a) noexcept {
    return static_cast<To>(static_cast<u64>(a) >> (8 * ByteOffset));
}

} // namespace pcode
