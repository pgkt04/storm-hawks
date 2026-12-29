#pragma once

#include <cstdint>
#include <optional>
#include <span>

namespace whole::header_detail {

struct HeaderField {
    std::uint32_t pc, va;
    unsigned width;
    std::uint32_t value;
};

// Read one observed scalar. This is not a memory map: a byte inside a
// known dword is not an observed byte transfer. Do not narrow `address`.
[[nodiscard]] constexpr std::optional<std::uint32_t> read_field(
        std::span<const HeaderField> fields, std::uint32_t pc,
        std::uint64_t address, unsigned width) noexcept {
    for (const auto& f : fields) {
        if (f.pc == pc && f.va == address && f.width == width) return f.value;
    }
    return std::nullopt;
}

}  // namespace whole::header_detail
