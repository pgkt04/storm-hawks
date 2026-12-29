#pragma once

#include <cstdint>

namespace pcode::integer {

// Validity only: check each consumed flag before reading its register byte.
// The producer must invalidate architecturally undefined flags even if the
// p-code has no output (or supplies a concrete but undefined value) for them.
class FlagState {
    std::uint32_t known_ = 0;

    // Ghidra one-byte x86 flag registers, not an aggregate EFLAGS value.
    static constexpr std::uint32_t bit(unsigned reg_offset) noexcept {
        switch (reg_offset) {
        case 0x200: // CF
        case 0x202: // PF
        case 0x204: // AF
        case 0x206: // ZF
        case 0x207: // SF
        case 0x208: // TF
        case 0x209: // IF
        case 0x20a: // DF
        case 0x20b: // OF
        case 0x20d: // NT
        case 0x211: // AC
        case 0x212: // VIF
        case 0x213: // VIP
        case 0x214: // ID
            return std::uint32_t{1} << (reg_offset - 0x200u);
        default:
            return 0;
        }
    }

public:
    [[nodiscard]] constexpr bool defined(unsigned reg_offset) const noexcept {
        return (known_ & bit(reg_offset)) != 0;
    }

    constexpr void define(unsigned reg_offset) noexcept {
        known_ |= bit(reg_offset);
    }

    constexpr void invalidate(unsigned reg_offset) noexcept {
        known_ &= ~bit(reg_offset);
    }
};

} // namespace pcode::integer
