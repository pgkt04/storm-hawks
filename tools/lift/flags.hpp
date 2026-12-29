#pragma once

#include "pcode_runtime.hpp"

#include <optional>

namespace pcode {

namespace flag_detail {
template<class T>
concept Word = std::same_as<T, u8> || std::same_as<T, u16> ||
               std::same_as<T, u32> || std::same_as<T, std::uint64_t>;

template<Word T>
inline constexpr T sign = T{1} << (std::numeric_limits<T>::digits - 1);
} // namespace flag_detail

// Arithmetic subset of EFLAGS. A default instance claims no architectural bits.
// Copy the value together with the register file for an instruction transaction.
class Flags {
public:
    static constexpr u16 cf = 0x001, pf = 0x004, af = 0x010;
    static constexpr u16 zf = 0x040, sf = 0x080, of = 0x800;
    static constexpr u16 arithmetic = cf | pf | af | zf | sf | of;

    [[nodiscard]] constexpr u16 defined_mask() const noexcept { return defined_; }

    // Packed (not normalized) EFLAGS bits. A known zero is distinct from a
    // missing value. Mixed known/unknown requests cannot return a partial mask.
    [[nodiscard]] constexpr std::optional<u16> read(u16 mask) const noexcept {
        if ((defined_ & mask) != mask) return std::nullopt;
        return static_cast<u16>(bits_ & mask);
    }

    // Both arguments are the original, same-width operands. No carry-in (ADD).
    template<flag_detail::Word T>
    constexpr void add(T a, T b) noexcept {
        constexpr T sign = flag_detail::sign<T>;
        const T sum = int_add(a, b);
        bits_ = static_cast<u16>((sum < a ? cf : 0) |
            ((popcount(static_cast<u8>(sum)) & 1) == 0 ? pf : 0) |
            adjust(a, b) | (sum == 0 ? zf : 0) | ((sum & sign) ? sf : 0) |
            (((a ^ sum) & (b ^ sum) & sign) ? of : 0));
        defined_ = arithmetic;
    }

    // W1 Host hook: P-Code handles the other bits. Neither change their value
    // nor promote them to defined. The caller must commit only on success.
    constexpr void add_adjust_flag(Site, u32 a, u32 b) noexcept {
        bits_ = static_cast<u16>((bits_ & ~af) | adjust(a, b));
        defined_ |= af;
    }

    // Supply the two equal-width halves of the exact signed product, low first.
    // The low half fits as a signed result iff it sign-extends to the full product.
    // SF/ZF/AF/PF are architecturally undefined, not preserved or set to zero.
    template<flag_detail::Word T>
    constexpr void imul_from_halves(T low, T high) noexcept {
        const T required_high = (low & flag_detail::sign<T>)
            ? std::numeric_limits<T>::max() : T{0};
        imul_flags(high != required_high);
    }

    constexpr void imul_flags(u8 overflow) noexcept {
        defined_ = cf | of;
        bits_ = overflow ? defined_ : u16{0};
    }

private:
    template<flag_detail::Word T>
    [[nodiscard]] static constexpr u16 adjust(T a, T b) noexcept {
        return ((a & 0xfu) + (b & 0xfu) > 0xfu) ? af : u16{0};
    }

    u16 bits_{};
    u16 defined_{};
};

} // namespace pcode
