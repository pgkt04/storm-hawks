#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

// Data plan only. No memory access, host pointer conversion or transfer of control.
namespace whole::tls32 {
struct GuestVa {
    std::uint32_t value;
    constexpr bool operator==(const GuestVa&) const = default;
};
struct Directory32 {
    GuestVa template_begin, template_end, index_cell, callback_table;
    std::uint32_t zero_fill, characteristics;
};
static_assert(sizeof(Directory32) == 24 && offsetof(Directory32, index_cell) == 8);
inline constexpr GuestVa directory_va{0x992e68};
inline constexpr Directory32 directory{{0xa75000}, {0xa75068}, {0xa6b0f4}, {0x8a68e8}, 0, 0};
inline constexpr std::uint32_t block_size = directory.template_end.value - directory.template_begin.value;
inline constexpr std::uint32_t module_index = 0;  // guest-private single-module choice; not an observed loader result
inline constexpr std::uint32_t page_size = 4096;
inline constexpr GuestVa teb{0x7ffde000};  // existing RW NT_TIB/TEB page; retain all other fields
inline constexpr std::uint32_t vector_field_offset = 0x2c;

enum class Rights { read, read_write };
struct PagePlan { GuestVa base; Rights rights; std::uint32_t logical_bytes; };
inline constexpr PagePlan vector_page{{0x7ffdb000}, Rights::read, 4};
inline constexpr PagePlan block_page{{0x7ffda000}, Rights::read_write, block_size};
struct GuestPointerWord { GuestVa location, value; };
inline constexpr GuestPointerWord teb_vector{{teb.value + vector_field_offset}, vector_page.base};
inline constexpr GuestPointerWord module_slot{vector_page.base, block_page.base};
struct GuestIndexWord { GuestVa location; std::uint32_t value; };
inline constexpr GuestIndexWord index_binding{directory.index_cell, module_index};

constexpr std::array<std::uint8_t, 4> little_endian_word(std::uint32_t n) {
    return {static_cast<std::uint8_t>(n), static_cast<std::uint8_t>(n >> 8),
            static_cast<std::uint8_t>(n >> 16), static_cast<std::uint8_t>(n >> 24)};
}

// Exactly the immutable input bytes from the pinned PE template, not a view of guest .tls.
// Location +0x68 is outside this block, even though .tls has a 105th byte there.
inline constexpr auto initial_block = [] {
    std::array<std::uint8_t, block_size> bytes{};
    bytes[0x3c] = 1;
    return bytes;
}();

// Half-open guest ranges; 2^32 is a valid exclusive end, never a pointer.
struct Range { std::uint64_t begin, end; };
constexpr Range page_range(GuestVa va) { return {va.value, std::uint64_t{va.value} + page_size}; }
constexpr bool valid(Range r) { return r.begin < r.end && r.end <= (std::uint64_t{1} << 32); }
constexpr bool overlaps(Range a, Range b) { return a.begin < b.end && b.begin < a.end; }
inline constexpr Range image{0x400000, 0xa79000};  // SizeOfImage, includes all image pages

// Preflight only. Extra reservations include any other planned guest pages. Do not use
// a positive result to replace a map-once/alias check against the actual guest memory.
constexpr bool placement_ok(Range stack, GuestVa command, std::span<const Range> extra = {}) {
    const std::array regions{stack, page_range(command), image, page_range(teb),
                             page_range(vector_page.base), page_range(block_page.base)};
    for (std::size_t i = 0; i < regions.size(); ++i) {
        const auto r = regions[i];
        if (!valid(r) || r.begin % page_size || r.end % page_size || !r.begin) return false;
        for (std::size_t j = 0; j < i; ++j) if (overlaps(r, regions[j])) return false;
        for (auto reserved : extra) if (!valid(reserved) || overlaps(r, reserved)) return false;
    }
    return stack.end <= command.value;
}

// Call with actual checked guest values, not values substituted from this plan. A
// malicious/stale slot, modified index or transfer into page padding gets no address.
[[nodiscard]] constexpr std::optional<GuestVa> checked_slot(GuestVa fs_base, GuestVa vector,
                                                           std::uint64_t index) {
    if (fs_base != teb || vector != vector_page.base || index != module_index) return std::nullopt;
    return module_slot.location;  // only slot; never compute 4 * unvalidated index
}
[[nodiscard]] constexpr std::optional<GuestVa> checked_range(GuestVa block, std::uint64_t offset,
                                                            std::uint64_t bytes) {
    if (block != block_page.base || !bytes || offset >= block_size || bytes > block_size - offset)
        return std::nullopt;
    return GuestVa{block.value + static_cast<std::uint32_t>(offset)};
}
[[nodiscard]] constexpr std::optional<GuestVa> checked_access(GuestVa fs_base, GuestVa vector,
        std::uint64_t index, GuestVa slot_value, std::uint64_t offset, std::uint64_t bytes) {
    if (!checked_slot(fs_base, vector, index)) return std::nullopt;
    return checked_range(slot_value, offset, bytes);
}
static_assert(placement_ok({0x100000, 0x200000}, {0x7ffdd000}));
static_assert(block_size == 104 && directory.zero_fill == 0 && vector_page.logical_bytes == 4);
}  // namespace whole::tls32
