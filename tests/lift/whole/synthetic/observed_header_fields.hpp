// Synthetic stand-in with the generated file's interface. No value here comes from a client image.
#pragma once

#include "header_field_view.hpp"

namespace whole {
namespace header_detail {
inline constexpr HeaderField observed[] = {
    {0x402000u, 0x500010u, 2u, 0xbeefu},
    {0x402010u, 0x500020u, 4u, 0xf1e2d3c4u},
    {0x402020u, 0x500020u, 2u, 0xd3c4u},
    {0x402030u, 0x500030u, 4u, 0x0u},
};
}  // namespace header_detail

[[nodiscard]] constexpr std::optional<std::uint32_t> load_observed_header(
        std::uint32_t pc, std::uint64_t address, unsigned width) noexcept {
    return header_detail::read_field(header_detail::observed, pc, address, width);
}
}  // namespace whole
