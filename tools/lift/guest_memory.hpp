#pragma once

#include "pcode_runtime.hpp"

#include <algorithm>
#include <new>
#include <optional>
#include <span>
#include <unordered_map>
#include <utility>
#include <vector>

namespace pcode {

template <class T>
concept GuestMemoryWord = std::same_as<T, u8> || std::same_as<T, u16> ||
                           std::same_as<T, u32> || std::same_as<T, std::uint64_t>;

// Single-owner RAM part of Host. No address translation to host pointers,
// external backing, callbacks, implicit mappings, or effects on reads.
class GuestMemory {
public:
    using Bytes16 = std::array<u8, 16>;
    static_assert(sizeof(Bytes16) == 16);
    static constexpr u32 page_size = 4096;
    enum class Rights : u8 { read = 1, write = 2, read_write = 3 };
    enum class Access : u8 { map, load, store, heap };

    static constexpr Status bad_alignment = static_cast<Status>(0x101);
    static constexpr Status bad_rights    = static_cast<Status>(0x102);
    static constexpr Status oversized     = static_cast<Status>(0x103);
    static constexpr Status alias         = static_cast<Status>(0x104);
    static constexpr Status unmapped      = static_cast<Status>(0x105);
    static constexpr Status denied        = static_cast<Status>(0x106);
    static constexpr Status wrap          = static_cast<Status>(0x107);
    static constexpr Status no_memory     = static_cast<Status>(0x108);
    static constexpr Status uninitialized = static_cast<Status>(0x109);

    struct Fault {
        Status status;
        Site site;
        Access access;
        u32 address;
        std::size_t size;          // transfer width, initialization length, or requested heap bytes
        std::uint64_t failed_at;   // first inaccessible byte (may be 2^32); map base for setup errors
    };

    GuestMemory() = default;
    GuestMemory(const GuestMemory&) = default;
    GuestMemory(GuestMemory&& other) { swap(other); }
    // Pages, heap ledger and frontier are one snapshot. Copy failure must
    // leave them all unchanged; a moved-from RAM is an empty snapshot.
    GuestMemory& operator=(GuestMemory other) noexcept {
        swap(other);
        return *this;
    }

    // Successful operations do not erase evidence of a previous refusal.
    [[nodiscard]] std::optional<Fault> last_fault() const noexcept { return fault_; }
    // Borrowers must invalidate receipts when their backing snapshot is replaced.
    [[nodiscard]] std::uint64_t snapshot_epoch() const noexcept { return epoch_; }

    // Permission at one address, not a substitute for a checked load. In
    // particular, reserved handle pages have read rights but an empty window.
    [[nodiscard]] bool is_read_only(u32 address) const noexcept {
        const auto it = pages_.find(address / page_size);
        if (it == pages_.end() || it->second.rights != Rights::read) return false;
        const u32 offset = address % page_size;
        return it->second.first <= offset && offset < it->second.limit;
    }

    // Trusted setup only. Copy the prefix once; the rest of the page is zero.
    [[nodiscard]] Status map_page(Site site, u32 base, Rights rights,
                                  std::span<const u8> initial = {},
                                  u32 first = 0, u32 limit = page_size) {
        const auto reject = [&](Status status) {
            return fail(status, site, Access::map, base, initial.size(), base);
        };
        if (base % page_size != 0) return reject(bad_alignment);
        if (rights != Rights::read && rights != Rights::write && rights != Rights::read_write)
            return reject(bad_rights);
        if (initial.size() > page_size || first >= limit || limit > page_size) return reject(oversized);
        return insert_page(site, base, rights, initial, first, limit);
    }

    // Trusted setup, once per snapshot. No Page objects are needed. Even a
    // narrow window or an inaccessible reserve_page forbids claiming the band.
    static constexpr u32 mutex_band_begin = 0xd4000000u, mutex_band_end = 0xd5000000u;
    static_assert(mutex_band_begin % page_size == 0 && mutex_band_end % page_size == 0);
    [[nodiscard]] bool reserve_mutex_band() noexcept {
        if (mutex_band_ != MutexBand::vacant) return false;
        mutex_band_ = MutexBand::reserved;
        return true;
    }

    // Trusted setup only. Permanently hold one page with no accessible byte:
    // every load and store is denied, and no later mapping can take its place.
    [[nodiscard]] Status reserve_page(Site site, u32 base) {
        if (base % page_size != 0) return fail(bad_alignment, site, Access::map, base, 0, base);
        return insert_page(site, base, Rights::read, {}, 0, 0);
    }

    // Trusted issuance preflight. Alignment means a dword lies in one page.
    // A revoked registration remains spent for this snapshot.
    [[nodiscard]] bool can_watch_word(u32 cell) const noexcept {
        if (cell % sizeof(u32) || watches_.used == watches_.entries.size() || find_watch(cell))
            return false;
        const auto it = pages_.find(cell / page_size);
        if (it == pages_.end()) return false;
        const auto& page = it->second;
        const auto offset = cell % page_size;
        return !page.origin && page.rights == Rights::read_write && offset >= page.first &&
               offset + sizeof(u32) <= page.limit && page.readable_prefix(offset, sizeof(u32)) == sizeof(u32);
    }

    // Requires a successful can_watch_word on this unchanged, single-owner RAM.
    void watch_word(u32 cell, u32 expected_store_pc, u32 word) noexcept {
        watches_.entries[watches_.used++] = {cell, expected_store_pc, word, WatchPhase::armed};
    }

    [[nodiscard]] bool witnessed_word(u32 cell, u32 expected_store_pc, u32 word) const noexcept {
        const auto* watch = find_watch(cell);
        return watch && watch->phase == WatchPhase::witnessed && watch->pc == expected_store_pc &&
               watch->word == word;
    }

    // Caller supplies non-aliasing bytes. Validate every page first: a fault
    // on the last byte must not leave a partial guest ABI record behind.
    [[nodiscard]] Status store_bytes(Site site, u32 address, std::span<const u8> bytes) noexcept {
        if (bytes.size() > (std::uint64_t{1} << 32) - address)
            return fail(wrap, site, Access::store, address, bytes.size(), std::uint64_t{1} << 32);
        for (bool write : {false, true}) {
            std::size_t done = 0;
            u32 origin = 0;
            while (done < bytes.size()) {
                const std::uint64_t cursor = std::uint64_t{address} + done;
                Page* page = nullptr;
                const auto offset = cursor % page_size;
                const auto count = std::min<std::size_t>(page_size - offset, bytes.size() - done);
                if (auto s = locate(cursor, Rights::write, page, count); s != Status::ok)
                    return fail(s, site, Access::store, address, bytes.size(), cursor);
                if (!done) origin = page->origin;
                else if (origin != page->origin)
                    return fail(denied, site, Access::store, address, bytes.size(), cursor);
                if (write) {
                    std::memcpy(page->bytes.data() + offset, bytes.data() + done, count);
                    page->mark_known(offset, count);
                }
                done += count;
            }
        }
        if (watches_.used && !bytes.empty()) observe_write(address, bytes.size());
        return Status::ok;
    }

    // Small ABI records only. Publish the defined prefix and withdraw every
    // prior definition in the suffix, without writing invented bytes there.
    // Validate the whole record (including a shared allocation origin) and
    // stage any new masks before changing either bytes or definition bits.
    [[nodiscard]] Status store_partial(Site site, u32 address, std::span<const u8> prefix,
                                       std::size_t extent) noexcept {
        if (prefix.size() > extent || extent > page_size)
            return fail(oversized, site, Access::store, address, extent, address);
        if (prefix.size() == extent) return store_bytes(site, address, prefix);
        if (extent > (std::uint64_t{1} << 32) - address)
            return fail(wrap, site, Access::store, address, extent, std::uint64_t{1} << 32);

        struct Part {
            Page* page;
            std::size_t offset, count, defined;
            std::vector<std::uint64_t> initial;
        };
        std::array<Part, 2> parts{}; // extent <= page_size, possibly unaligned
        std::size_t used = 0;
        for (std::size_t done = 0; done < extent;) {
            auto& part = parts[used++];
            const auto cursor = std::uint64_t{address} + done;
            part.offset = cursor % page_size;
            part.count = std::min(page_size - part.offset, extent - done);
            part.defined = done < prefix.size() ? std::min(prefix.size() - done, part.count) : 0;
            if (auto s = locate(cursor, Rights::write, part.page, part.count); s != Status::ok)
                return fail(s, site, Access::store, address, extent, cursor);
            if (part.page->origin != parts.front().page->origin)
                return fail(denied, site, Access::store, address, extent, cursor);
            done += part.count;
        }
        for (std::size_t i = 0; i < used; ++i) {
            auto& part = parts[i];
            if (part.defined == part.count || !part.page->known.empty()) continue;
            try {
                part.initial.assign(page_size / 64, UINT64_MAX);
            } catch (const std::bad_alloc&) {
                return fail(no_memory, site, Access::store, address, extent,
                            std::uint64_t{address} + (i ? parts.front().count : 0));
            }
        }
        for (std::size_t i = 0; i < used; ++i) {
            auto& part = parts[i];
            auto& page = *part.page;
            if (!part.initial.empty()) page.known.swap(part.initial);
            if (part.defined) {
                std::memcpy(page.bytes.data() + part.offset, prefix.data(), part.defined);
                page.mark_known(part.offset, part.defined);
                prefix = prefix.subspan(part.defined);
            }
            page.mark_known(part.offset + part.defined, part.count - part.defined, false);
        }
        if (watches_.used) observe_write(address, extent); // includes withdrawn definitions
        return Status::ok;
    }

    template <GuestMemoryWord T>
    [[nodiscard]] Status load(Site site, u32 address, T& out) noexcept {
        return transfer<Access::load>(site, address, out);
    }

    [[nodiscard]] Status load(Site site, u32 address, Bytes16& out) noexcept {
        return transfer<Access::load>(site, address, out);
    }

    [[nodiscard]] Status check_word_store(Site site, u32 address) noexcept {
        u32 value{};
        return transfer<Access::store, u32, true>(site, address, value);
    }

    template <GuestMemoryWord T>
    [[nodiscard]] Status store(Site site, u32 address, T value) noexcept {
        const auto status = transfer<Access::store>(site, address, value);
        if (watches_.used && status == Status::ok)
            observe_write(address, sizeof(T), std::same_as<T, u32> && site.length == 5 &&
                          site.op == Site::whole_instruction, site.va, static_cast<u32>(value));
        return status;
    }

private:
    friend class GuestHeap; // only whole live origins can release/resize pages
    enum class HeapFamily : u8 { c, cpp_scalar, cpp_array, aligned_c };
    struct HeapBlock { u32 origin, bytes; HeapFamily family; }; // zero bytes: retired origin
    static constexpr u32 heap_base = 0x20000000;
    u32 heap_frontier_ = heap_base; // monotonically allocated VA, never reused
    enum class MutexBand : u8 { vacant, mapped, reserved };
    MutexBand mutex_band_{};
    static constexpr bool in_mutex_band(std::uint64_t address) noexcept {
        return mutex_band_begin <= address && address < mutex_band_end;
    }
    std::vector<HeapBlock> heap_blocks_; // per-RAM, ordered by origin

    enum class WatchPhase : u8 { armed, witnessed, revoked };
    struct Watch { u32 cell, pc, word; WatchPhase phase; };
    struct WordWatches {
        std::array<Watch, 32> entries;
        unsigned used{};
        WordWatches() = default;
        WordWatches(const WordWatches&) noexcept {} // copy the RAM contents, never its authority
    } watches_;

    const Watch* find_watch(u32 cell) const noexcept {
        for (unsigned i = 0; i < watches_.used; ++i)
            if (watches_.entries[i].cell == cell) return &watches_.entries[i];
        return nullptr;
    }

    // Called only after a nonempty write commits. Byte/record writes cannot
    // witness a scalar store, even if all four bytes and the site match.
    void observe_write(u32 address, std::size_t size, bool exact_word = false,
                       u32 pc = 0, u32 word = 0) noexcept {
        const auto end = std::uint64_t{address} + size;
        for (unsigned i = 0; i < watches_.used; ++i) {
            auto& w = watches_.entries[i];
            if (w.cell < end && address < std::uint64_t{w.cell} + sizeof(u32))
                w.phase = w.phase == WatchPhase::armed && exact_word && w.cell == address &&
                          w.pc == pc && w.word == word ? WatchPhase::witnessed : WatchPhase::revoked;
        }
    }

    struct Page {
        Rights rights;
        u32 first, limit;
        std::array<u8, page_size> bytes;
        u32 origin = 0; // zero for trusted setup; nonzero = guest allocation origin
        std::vector<std::uint64_t> known; // initially empty (all known) on non-heap pages

        Page(u32 allocation, u32 hi)
            : rights(Rights::read_write), first(0), limit(hi), bytes{}, origin(allocation), known(page_size / 64) {}

        std::size_t readable_prefix(std::size_t offset, std::size_t width) const noexcept {
            if (!known.empty()) {
                for (std::size_t i = 0; i < width; ++i) { // at most 16 guest bytes
                    const auto bit = offset + i;
                    if (!(known[bit / 64] & (std::uint64_t{1} << (bit % 64)))) return i;
                }
            }
            return width;
        }

        void mark_known(std::size_t offset, std::size_t count, bool defined = true) noexcept {
            if (known.empty()) return;
            while (count) {
                const auto bit = offset % 64;
                const auto n = std::min(count, 64 - bit);
                const auto mask = (UINT64_MAX >> (64 - n)) << bit;
                if (defined) known[offset / 64] |= mask;
                else known[offset / 64] &= ~mask;
                offset += n;
                count -= n;
            }
        }

        Page(Rights mode, std::span<const u8> initial, u32 lo, u32 hi) noexcept
            : rights(mode), first(lo), limit(hi) {
            if (!initial.empty()) std::memcpy(bytes.data(), initial.data(), initial.size());
            if (initial.size() < page_size)
                std::memset(bytes.data() + initial.size(), 0, page_size - initial.size());
        }
    };

    std::unordered_map<u32, Page> pages_;
    std::optional<Fault> fault_;
    std::uint64_t epoch_{};

    void swap(GuestMemory& other) noexcept {
        watches_.used = other.watches_.used = 0;
        ++epoch_;
        ++other.epoch_;
        std::swap(heap_frontier_, other.heap_frontier_);
        heap_blocks_.swap(other.heap_blocks_);
        pages_.swap(other.pages_);
        std::swap(mutex_band_, other.mutex_band_);
        fault_.swap(other.fault_);
    }

    Status fail(Status status, Site site, Access access, u32 address,
                std::size_t size, std::uint64_t failed_at) noexcept {
        fault_ = Fault{status, site, access, address, size, failed_at};
        return status;
    }

    // Arguments already checked. An empty [first, limit) grants no access.
    Status insert_page(Site site, u32 base, Rights rights, std::span<const u8> initial,
                       u32 first, u32 limit) {
        // Setup cannot replace a live allocation or resurrect a retired address.
        const bool in_band = in_mutex_band(base);
        if ((in_band && mutex_band_ == MutexBand::reserved) || (base >= heap_base && base < heap_frontier_))
            return fail(alias, site, Access::map, base, initial.size(), base);
        try {
            if (!pages_.try_emplace(base / page_size, rights, initial, first, limit).second)
                return fail(alias, site, Access::map, base, initial.size(), base);
        } catch (const std::bad_alloc&) {
            return fail(no_memory, site, Access::map, base, initial.size(), base);
        }
        if (in_band) mutex_band_ = MutexBand::mapped;
        return Status::ok;
    }

    Status locate(std::uint64_t address, Rights needed, Page*& result, std::size_t width) noexcept {
        if (address > UINT32_MAX) return wrap;
        const auto it = pages_.find(static_cast<u32>(address) / page_size);
        if (it == pages_.end())
            return mutex_band_ == MutexBand::reserved && in_mutex_band(address) ? denied : unmapped;
        const auto rights = it->second.rights;
        if (rights != needed && rights != Rights::read_write) return denied;
        const auto within = address % page_size;
        if (within < it->second.first || within + width > it->second.limit) return denied;
        result = &it->second;
        return Status::ok;
    }

    template <Access op, class T, bool validate_only = false>
        requires (GuestMemoryWord<T> || (op == Access::load && std::same_as<T, Bytes16>))
    Status transfer(Site site, u32 address, T& value) noexcept {
        constexpr bool writing = op == Access::store;
        constexpr Rights needed = writing ? Rights::write : Rights::read;
        const u32 offset = address % page_size;
        const u32 available = page_size - offset;
        Page* first = nullptr;
        if (auto status = locate(address, needed, first, std::min<std::size_t>(available, sizeof(T))); status != Status::ok)
            return fail(status, site, op, address, sizeof(T), address);
        if constexpr (!writing) {
            const auto n = std::min<std::size_t>(available, sizeof(T));
            if (const auto k = first->readable_prefix(offset, n); k != n)
                return fail(uninitialized, site, op, address, sizeof(T), std::uint64_t{address} + k);
        }
        auto* start = first->bytes.data() + offset;
        // pcode_runtime.hpp requires little-endian. memcpy permits unaligned words.
        if (sizeof(T) <= available) {
            if constexpr (validate_only) return Status::ok;
            if constexpr (writing) {
                std::memcpy(start, &value, sizeof(T));
                first->mark_known(offset, sizeof(T));
            } else std::memcpy(&value, start, sizeof(T));
            return Status::ok;
        }

        // At most two pages. Validate both before changing RAM or the load result.
        const auto next = static_cast<std::uint64_t>(address) + available;
        Page* second = nullptr;
        if (auto status = locate(next, needed, second, sizeof(T) - available); status != Status::ok)
            return fail(status, site, op, address, sizeof(T), next);
        if (first->origin != second->origin) return fail(denied, site, op, address, sizeof(T), next);
        if constexpr (!writing) {
            const auto n = sizeof(T) - available;
            if (const auto k = second->readable_prefix(0, n); k != n)
                return fail(uninitialized, site, op, address, sizeof(T), next + k);
        }
        if constexpr (validate_only) return Status::ok;
        using Bytes = std::array<u8, sizeof(T)>;
        if constexpr (writing) {
            const auto bytes = std::bit_cast<Bytes>(value);
            std::memcpy(start, bytes.data(), available);
            std::memcpy(second->bytes.data(), bytes.data() + available, sizeof(T) - available);
            first->mark_known(offset, available);
            second->mark_known(0, sizeof(T) - available);
        } else {
            Bytes bytes;
            std::memcpy(bytes.data(), start, available);
            std::memcpy(bytes.data() + available, second->bytes.data(), sizeof(T) - available);
            value = std::bit_cast<T>(bytes);
        }
        return Status::ok;
    }
};

}  // namespace pcode
