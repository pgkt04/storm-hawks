#pragma once

#include "guest_memory.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>

namespace whole::cursor_resource {
using pcode::GuestMemory;
using pcode::Site;
using pcode::Status;
using pcode::u16;
using pcode::u32;

// Trusted loader input, never guest arguments. Directory 2 in the sealed PE32
// optional header, wholly inside the *initialized* read-only resource section.
// The page padding after size and the unmapped PE headers are not resources.
struct Directory { u32 module, rva, size; };

enum class Refusal {
    module, integer_id, extent, not_read_only, malformed, selection,
    language, group, link, bitmap, exhausted
};

namespace detail {
// A single shared object borrows the immutable guest data, not a copied asset.
struct Object {
    u32 group, language, image;
    u32 payload_va, payload_bytes;
};

class Reader {
    struct Span { u32 at, size; };
    struct Entry { u32 id, at; };
    struct Leaf { u32 name, language; Span bytes; };

    GuestMemory& ram_;
    const Site site_;
    const Directory d_;
    u32 base_{};
    // Include every directory, data entry and payload, even for unrelated
    // types. A second claim on the same bytes cannot mint another identity.
    std::array<Span, 64> seen_{};
    std::size_t used_{};

    template<pcode::GuestMemoryWord T>
    T get(u32 at) const {
        if (at > d_.size || sizeof(T) > d_.size - at) throw Refusal::extent;
        T value{};
        if (auto s = ram_.load(site_, base_ + at, value); s != Status::ok) throw s;
        return value;
    }
    u16 half(u32 at) const { return get<u16>(at); }
    u32 word(u32 at) const { return get<u32>(at); }

    void validate_mapping() {
        // Fixed-base, non-large-address-aware image. A bounded number of
        // immutable, contiguous page intervals must cover the logical extent.
        constexpr u32 max_bytes = 256 * GuestMemory::page_size;
        if (!d_.module || d_.module % GuestMemory::page_size || !d_.rva || d_.rva % 4 ||
            d_.size < 16 || d_.size > max_bytes ||
            std::uint64_t{d_.module} + d_.rva + d_.size > 0x80000000u) throw Refusal::extent;
        base_ = d_.module + d_.rva;
        for (u32 at = 0; at < d_.size;) {
            const u32 va = base_ + at;
            if (!ram_.is_read_only(va)) throw Refusal::not_read_only;
            constexpr u32 page = GuestMemory::page_size;
            const u32 available = page - va % page;
            at += std::min(available, d_.size - at);
            // Read-only setup pages are fully defined inside [first, limit).
            // Test the far endpoint too, including any uninterpreted mask tail.
            (void)get<pcode::u8>(at - 1);
        }
    }

    void range(u32 at, u32 bytes) const {
        if (at % 4 || !bytes || at > d_.size || bytes > d_.size - at) throw Refusal::extent;
    }
    void claim(u32 at, u32 bytes) {
        range(at, bytes);
        if (used_ == seen_.size()) throw Refusal::selection;
        for (std::size_t i = 0; i < used_; ++i) {
            const auto prior = seen_[i];
            if (at < prior.at + prior.size && prior.at < at + bytes) throw Refusal::malformed;
        }
        seen_[used_++] = {at, bytes};
    }

    u32 directory(u32 at) {
        range(at, 16);
        if (word(at) || half(at + 12)) throw Refusal::malformed; // no named keys
        const auto count = half(at + 14);
        if (!count || count > 64) throw Refusal::selection;
        claim(at, 16u + 8u * count);
        return count;
    }
    Entry entry(u32 at, bool subtree) const {
        constexpr u32 flag = 0x80000000u;
        const u32 id = word(at), target = word(at + 4);
        if (!id || id > 0xffff || bool(target & flag) != subtree) throw Refusal::malformed;
        range(target & ~flag, 16);
        return {id, target & ~flag};
    }
    Leaf leaf(Entry name) {
        if (directory(name.at) != 1) throw Refusal::selection;
        const auto lang = entry(name.at + 16, false);
        const auto data = lang.at;
        claim(data, 16);
        // DataEntry.OffsetToData is image-relative, unlike directory links.
        const u32 rva = word(data), size = word(data + 4);
        if (rva < d_.rva || word(data + 12)) throw Refusal::malformed;
        const u32 at = rva - d_.rva;
        claim(at, size);
        return {name.id, lang.id, {at, size}};
    }

    void monochrome(Span bytes, u32 width, u32 doubled_height) const {
        // BITMAPINFOHEADER with two RGBQUADs and two DWORD-padded 1-bpp
        // masks. Only the single-mask biSizeImage convention is supported.
        if (!width || width > 256 || !doubled_height || doubled_height > 512 || doubled_height % 2)
            throw Refusal::bitmap;
        const auto height = doubled_height / 2;
        const auto plane = ((width + 31) / 32) * 4 * height;
        const auto at = bytes.at;
        if (bytes.size != 4 + 40 + 8 + 2 * plane || half(at) >= width || half(at + 2) >= height ||
            word(at + 4) != 40 || word(at + 8) != width || word(at + 12) != doubled_height ||
            half(at + 16) != 1 || half(at + 18) != 1 || word(at + 20) || word(at + 24) != plane ||
            word(at + 36) != 2 || word(at + 40) != 2) throw Refusal::bitmap;
    }

public:
    Reader(GuestMemory& ram, Site site, Directory d) noexcept : ram_(ram), site_(site), d_(d) {}

    Object read(u32 group) {
        validate_mapping();
        constexpr u32 rt_cursor = 1, rt_group_cursor = 12;
        const auto count = directory(0);
        Leaf cursor{}, selected{};
        u32 previous{};
        for (u32 i = 0; i < count; ++i) {
            const auto type = entry(16 + i * 8, true);
            if (type.id <= previous) throw Refusal::malformed;
            previous = type.id;
            const auto names = directory(type.at);
            if ((type.id == rt_cursor || type.id == rt_group_cursor) && names != 1)
                throw Refusal::selection;
            u32 prior_name{};
            for (u32 j = 0; j < names; ++j) {
                const auto name = entry(type.at + 16 + j * 8, true);
                if (name.id <= prior_name) throw Refusal::malformed;
                prior_name = name.id;
                const auto resource = leaf(name);
                if (type.id == rt_cursor) cursor = resource;
                if (type.id == rt_group_cursor) selected = resource;
            }
        }
        if (!selected.name || !cursor.name) throw Refusal::selection;
        if (selected.name != group) throw Refusal::link;
        const auto at = selected.bytes.at;
        if (selected.bytes.size != 20 || half(at) || half(at + 2) != 2 || half(at + 4) != 1 ||
            half(at + 10) != 1 || half(at + 12) != 1) throw Refusal::group;
        if (selected.language != cursor.language) throw Refusal::language;
        if (half(at + 18) != cursor.name || word(at + 14) != cursor.bytes.size) throw Refusal::link;
        monochrome(cursor.bytes, half(at + 6), half(at + 8));
        return {group, selected.language, cursor.name, base_ + cursor.bytes.at, cursor.bytes.size};
    }
};
} // namespace detail

// Setup once per nonmoving Client. Before loading, install the pinned image.
// RAM must outlive this table and must not be replaced or restored. Receipts
// must die before the table. One shared cursor for the module lifetime;
// no destroy, UI, import dispatch or callback operation.
class Table {
public:
    // Opaque local words, not native handles. As for StreamWords, each issuer
    // reserves a permanently inaccessible page, outside the guest user range.
    static constexpr u32 window_begin = 0x91000000, window_pages = 4096;

    class Handle {
        friend class Table;
        const Table* issuer_;
        u32 word_, group_;
        Handle(const Table& issuer, u32 word, u32 group) noexcept
            : issuer_(&issuer), word_(word), group_(group) {}
    public:
        [[nodiscard]] u32 word() const noexcept { return word_; }
        [[nodiscard]] u32 group() const noexcept { return group_; }
    };
    using Load = std::variant<Refusal, Status, Handle>;

    Table(GuestMemory& ram, Directory directory)
        : ram_(ram), epoch_(ram.snapshot_epoch()), directory_(directory), page_(issue_page()) {
        if (page_) setup_ = ram_.reserve_page({0, 0, Site::whole_instruction}, page_);
    }
    Table(const Table&) = delete;
    Table& operator=(const Table&) = delete;

    [[nodiscard]] bool bound_to(const GuestMemory& ram) const noexcept {
        return &ram == &ram_ && epoch_ == ram.snapshot_epoch();
    }

    // Receipt copies may only be transported by a separately proved producer
    // and use chain, never recovered by searching for an equal integer.
    [[nodiscard]] bool owns(const Handle& h, u32 module, u32 word) const noexcept {
        return bound_to(ram_) && object_ && h.issuer_ == this && h.group_ == object_->group && module == directory_.module &&
               word == page_ && h.word_ == word;
    }

    [[nodiscard]] Load load(Site site, u32 module, u32 group) noexcept {
        if (!bound_to(ram_) || !module || module != directory_.module) return Refusal::module;
        if (!group || group > 0xffff) return Refusal::integer_id;
        if (!page_) return Refusal::exhausted;
        if (setup_ != Status::ok) return setup_;
        if (!object_) {
            try {
                object_ = detail::Reader(ram_, site, directory_).read(group);
            } catch (Refusal refusal) {
                return refusal;
            } catch (Status fault) {
                return fault;
            }
        }
        if (object_->group != group) return Refusal::link;
        return Handle{*this, page_, group};
    }

private:
    GuestMemory& ram_;
    const std::uint64_t epoch_;
    const Directory directory_;
    const u32 page_;
    Status setup_{Status::ok};
    std::optional<detail::Object> object_;

    static u32 issue_page() noexcept {
        static std::atomic<u32> used{0};
        auto i = used.load(std::memory_order_relaxed);
        while (i != window_pages) {
            if (used.compare_exchange_weak(i, i + 1, std::memory_order_relaxed))
                return window_begin + i * GuestMemory::page_size;
        }
        return 0;
    }
};
} // namespace whole::cursor_resource
