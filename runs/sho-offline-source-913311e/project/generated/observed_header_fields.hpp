// Generated PE data fields, not an image mapping or instruction implementation.
#pragma once

#include "header_field_view.hpp"

namespace whole {
namespace header_detail {
inline constexpr HeaderField observed[] = {
    {0x694ec8u, 0x400000u, 2u, 0x5a4du},
    {0x694ed7u, 0x40003cu, 4u, 0x108u},
    {0x694edcu, 0x400108u, 4u, 0x4550u},
    {0x694ee8u, 0x400120u, 2u, 0x10bu},
    {0x694f12u, 0x40017cu, 4u, 0x10u},
    {0x694f1du, 0x4001f0u, 4u, 0x0u},
};
}  // namespace header_detail

[[nodiscard]] constexpr std::optional<std::uint32_t> load_observed_header(
        std::uint32_t pc, std::uint64_t address, unsigned width) noexcept {
    return header_detail::read_field(header_detail::observed, pc, address, width);
}
}  // namespace whole
