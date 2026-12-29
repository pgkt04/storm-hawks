#pragma once

#include "guest_memory.hpp"

namespace pcode {

// Guest addresses only. The ledger and initialization masks belong to one RAM
// snapshot; there is no allocator handle to rebind to another snapshot. This
// capability is for a checked service, not an instruction or indirect-call gate.
class GuestHeap {
    using Ram = GuestMemory;
    static constexpr u32 page = Ram::page_size;
    static constexpr auto ok = Status::ok;

public:
    using Size = std::optional<std::uint64_t>;
    static constexpr u32 base = Ram::heap_base;
    static constexpr u32 arena_bytes = 16u << 20; // offline VA budget, not a CRT limit
    static constexpr Status unknown_size   = static_cast<Status>(0x180);
    static constexpr Status zero_size      = static_cast<Status>(0x181);
    static constexpr Status invalid_origin = static_cast<Status>(0x182);
    static constexpr Status retired_origin = static_cast<Status>(0x183);
    static constexpr Status exhausted      = static_cast<Status>(0x184);
    static constexpr Status cpp_scalar_origin = static_cast<Status>(0x185);
    static constexpr Status cpp_array_origin  = static_cast<Status>(0x186);
    static constexpr Status c_origin          = static_cast<Status>(0x187);
    static constexpr Status aligned_c_origin  = static_cast<Status>(0x188);

private:
    static constexpr u32 limit = base + arena_bytes;
    static_assert(base && base % page == 0 && arena_bytes % page == 0 && limit > base);

    static Status refuse(Ram& ram, Site site, Status status, u32 address, Size size,
                         std::uint64_t at) noexcept {
        const auto n = std::min<std::uint64_t>(size.value_or(0), SIZE_MAX);
        return ram.fail(status, site, Ram::Access::heap, address, static_cast<std::size_t>(n), at);
    }

    // Check before narrowing, adding, rounding up, allocating a page, or writing out.
    static Status extent(Ram& ram, Site site, u32 origin, Size size, u32& end) noexcept {
        if (!size) return refuse(ram, site, unknown_size, origin, size, origin);
        if (!*size) return refuse(ram, site, zero_size, origin, size, origin);
        constexpr auto one_past_32 = std::uint64_t{1} << 32;
        if (*size > UINT32_MAX || *size > one_past_32 - origin)
            return refuse(ram, site, Ram::wrap, origin, size, one_past_32);
        const auto rounded = origin + ((*size + page - 1) / page) * page;
        if (rounded > limit) return refuse(ram, site, exhausted, origin, size, limit);
        end = static_cast<u32>(rounded);
        return ok;
    }

    // Used only on a ledger entry whose complete allocation previously succeeded.
    static constexpr u32 mapped_end(u32 origin, u32 bytes) noexcept {
        return origin + ((bytes + page - 1) / page) * page;
    }

    static Status lookup(Ram& ram, Site site, u32 origin, Ram::HeapFamily expected,
                         std::size_t& index) noexcept {
        const auto& blocks = ram.heap_blocks_;
        const auto found = std::lower_bound(blocks.begin(), blocks.end(), origin,
            [](const auto& block, u32 key) { return block.origin < key; });
        if (found == blocks.end() || found->origin != origin)
            return refuse(ram, site, invalid_origin, origin, {}, origin);
        if (!found->bytes) return refuse(ram, site, retired_origin, origin, {}, origin);
        if (found->family != expected) {
            const auto s = found->family == Ram::HeapFamily::c ? c_origin :
                           found->family == Ram::HeapFamily::aligned_c ? aligned_c_origin :
                           found->family == Ram::HeapFamily::cpp_scalar ? cpp_scalar_origin : cpp_array_origin;
            return refuse(ram, site, s, origin, {}, origin);
        }
        index = static_cast<std::size_t>(found - blocks.begin());
        return ok;
    }

    static void erase_pages(Ram& ram, u32 start, u32 end) noexcept {
        for (u32 p = start; p != end; p += page) ram.pages_.erase(p / page);
    }

    // All pages must be vacant, including partially accessible existing maps.
    // On host storage exhaustion roll back only nodes inserted by this call.
    // The caller publishes its ledger/frontier/old-page changes only on success.
    static Status append_pages(Ram& ram, Site site, u32 origin, u32 start, u32 end, u32 bytes) {
        for (u32 p = start; p != end; p += page)
            if (ram.pages_.contains(p / page)) return refuse(ram, site, Ram::alias, origin, bytes, p);
        u32 p = start;
        try {
            for (; p != end; p += page)
                ram.pages_.try_emplace(p / page, origin, std::min(page, origin + bytes - p));
        } catch (const std::bad_alloc&) {
            erase_pages(ram, start, p);
            return refuse(ram, site, Ram::no_memory, origin, bytes, p);
        }
        return ok;
    }

    static void retire(Ram& ram, std::size_t index) noexcept {
        auto& block = ram.heap_blocks_[index];
        erase_pages(ram, block.origin, mapped_end(block.origin, block.bytes));
        block.bytes = 0; // Never hand out this origin again in this RAM snapshot.
    }

    static Status release_as(Ram& ram, Site site, u32 ptr, Ram::HeapFamily family) noexcept {
        if (!ptr) return ok; // free(NULL), operator delete(nullptr), operator delete[](nullptr)
        std::size_t index;
        if (auto s = lookup(ram, site, ptr, family, index); s != ok) return s;
        retire(ram, index);
        return ok;
    }

    // Trim a retained heap page. Discard definitions as well as access rights,
    // so that growing after a shrink cannot make an old suffix readable again.
    static void truncate(Ram::Page& last, u32 bytes) noexcept {
        last.limit = bytes;
        const u32 bits = bytes % 64;
        if (bits) last.known[bytes / 64] &= (std::uint64_t{1} << bits) - 1;
        std::fill(last.known.begin() + (bytes + 63) / 64, last.known.end(), 0);
    }

    static Status allocate_as(Ram& ram, Site site, Size bytes, u32& out, Ram::HeapFamily family) {
        const u32 origin = ram.heap_frontier_;
        u32 end;
        if (auto s = extent(ram, site, origin, bytes, end); s != ok) return s;
        const auto size = static_cast<u32>(*bytes);
        if (auto s = append_pages(ram, site, origin, origin, end, size); s != ok) return s;
        try {
            ram.heap_blocks_.push_back({origin, size, family});
        } catch (const std::bad_alloc&) {
            erase_pages(ram, origin, end);
            return refuse(ram, site, Ram::no_memory, origin, bytes, origin);
        }
        ram.heap_frontier_ = end;
        out = origin;
        return ok;
    }

public:
    // Range witness only: no mapping, initialization, family conversion or
    // ownership transfer. The ledger, not address arithmetic or page rights,
    // decides whether a subspan is still inside a single live allocation.
    [[nodiscard]] static u32 live_scalar_size(const Ram& ram, u32 origin) noexcept {
        const auto& blocks = ram.heap_blocks_;
        const auto it = std::lower_bound(blocks.begin(), blocks.end(), origin,
            [](const auto& block, u32 key) { return block.origin < key; });
        if (it == blocks.end() || it->origin != origin || it->family != Ram::HeapFamily::cpp_scalar) return 0;
        return it->bytes; // retired origins always have zero length
    }

    [[nodiscard]] static u32 storage_remaining(const Ram& ram, u32 address) noexcept {
        if (address < base || address >= ram.heap_frontier_) return 0;
        const auto& blocks = ram.heap_blocks_;
        const auto after = std::upper_bound(blocks.begin(), blocks.end(), address,
            [](u32 value, const Ram::HeapBlock& block) { return value < block.origin; });
        if (after == blocks.begin()) return 0;
        const auto& block = *(after - 1);
        const auto offset = address - block.origin;
        return offset < block.bytes ? block.bytes - offset : 0;
    }

    [[nodiscard]] static Status allocate(Ram& ram, Site site, Size bytes, u32& out) {
        return allocate_as(ram, site, bytes, out, Ram::HeapFamily::c);
    }

    // Page-aligned origins already satisfy this one storage contract. Do not
    // pad the accessible extent, shift the origin or create a CRT header.
    [[nodiscard]] static Status allocate_aligned(Ram& ram, Site site, Size bytes,
                                                 u32 alignment, u32& out) {
        static_assert(page % 16 == 0);
        if (alignment != 16)
            return refuse(ram, site, Ram::bad_alignment, ram.heap_frontier_, bytes,
                          ram.heap_frontier_);
        return allocate_as(ram, site, bytes, out, Ram::HeapFamily::aligned_c);
    }

    // Storage only. Neither method is an operator-new service, grants a call,
    // starts an object lifetime, or supplies a throwing/new-handler contract.
    // A checked producer must select the family, never guest-supplied metadata.
    [[nodiscard]] static Status reserve_new_storage(Ram& ram, Site site, Size bytes, u32& out) {
        return allocate_as(ram, site, bytes, out, Ram::HeapFamily::cpp_scalar);
    }
    [[nodiscard]] static Status reserve_new_array_storage(Ram& ram, Site site, Size bytes, u32& out) {
        return allocate_as(ram, site, bytes, out, Ram::HeapFamily::cpp_array);
    }

    [[nodiscard]] static Status release(Ram& ram, Site site, u32 ptr) noexcept {
        return release_as(ram, site, ptr, Ram::HeapFamily::c);
    }
    [[nodiscard]] static Status release_aligned(Ram& ram, Site site, u32 ptr) noexcept {
        return release_as(ram, site, ptr, Ram::HeapFamily::aligned_c);
    }

    // Storage only: null is a no-op; otherwise require the live reservation
    // origin. No destructor calls, array cookie adjustment or family fallback.
    [[nodiscard]] static Status release_new_storage(Ram& ram, Site site, u32 ptr) noexcept {
        return release_as(ram, site, ptr, Ram::HeapFamily::cpp_scalar);
    }
    [[nodiscard]] static Status release_new_array_storage(Ram& ram, Site site, u32 ptr) noexcept {
        return release_as(ram, site, ptr, Ram::HeapFamily::cpp_array);
    }

    [[nodiscard]] static Status resize(Ram& ram, Site site, u32 ptr, Size bytes, u32& out) {
        if (!ptr) return allocate(ram, site, bytes, out);
        std::size_t index;
        if (auto s = lookup(ram, site, ptr, Ram::HeapFamily::c, index); s != ok) return s;
        u32 end;
        if (auto s = extent(ram, site, ptr, bytes, end); s != ok) return s;
        const u32 size = static_cast<u32>(*bytes), old = ram.heap_blocks_[index].bytes;
        if (size == old) { out = ptr; return ok; }
        const u32 old_end = mapped_end(ptr, old);
        if (end <= old_end) {
            erase_pages(ram, end, old_end);
            auto& last = ram.pages_.find(end / page - 1)->second;
            const u32 n = ptr + size - (end - page);
            if (size < old) truncate(last, n);
            else last.limit = n; // newly exposed bytes are still undefined
        } else if (old_end == ram.heap_frontier_) {
            if (auto s = append_pages(ram, site, ptr, old_end, end, size); s != ok) return s;
            ram.pages_.find(old_end / page - 1)->second.limit = page;
            ram.heap_frontier_ = end;
        } else {
            // No room in place without reusing a previously issued VA. Stage a
            // disjoint block instead. After allocate succeeds nothing can fail:
            // both extents and the private, pre-sized masks come from this RAM.
            u32 moved;
            if (auto s = allocate(ram, site, bytes, moved); s != ok) return s;
            for (u32 off = 0; off < old; off += page) {
                const auto& src = ram.pages_.find((ptr + off) / page)->second;
                auto& dst = ram.pages_.find((moved + off) / page)->second;
                const auto n = std::min(page, old - off);
                // Unknown guest bytes have harmless backing storage but stay
                // unknown: copy their definition bits without issuing a load.
                std::memcpy(dst.bytes.data(), src.bytes.data(), n);
                std::copy_n(src.known.begin(), (n + 63) / 64, dst.known.begin());
            }
            retire(ram, index);
            out = moved;
            return ok;
        }
        ram.heap_blocks_[index].bytes = size;
        out = ptr;
        return ok;
    }
};

} // namespace pcode
