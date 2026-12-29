#pragma once

#include "pcode_runtime.hpp"

#include <new>
#include <optional>
#include <span>
#include <unordered_map>

namespace pcode {

template <class T>
concept GuestMemoryWord = std::same_as<T, u8> || std::same_as<T, u16> ||
                           std::same_as<T, u32> || std::same_as<T, std::uint64_t>;

// Single-owner RAM part of Host. No address translation to host pointers,
// external backing, callbacks, implicit mappings, or effects on reads.
class GuestMemory {
public:
    static constexpr u32 page_size = 4096;
    enum class Rights : u8 { read = 1, write = 2, read_write = 3 };
    enum class Access : u8 { map, load, store };

    static constexpr Status bad_alignment = static_cast<Status>(0x101);
    static constexpr Status bad_rights    = static_cast<Status>(0x102);
    static constexpr Status oversized     = static_cast<Status>(0x103);
    static constexpr Status alias         = static_cast<Status>(0x104);
    static constexpr Status unmapped      = static_cast<Status>(0x105);
    static constexpr Status denied        = static_cast<Status>(0x106);
    static constexpr Status wrap          = static_cast<Status>(0x107);
    static constexpr Status no_memory     = static_cast<Status>(0x108);

    struct Fault {
        Status status;
        Site site;
        Access access;
        u32 address;
        std::size_t size;          // transfer width or supplied initialization length
        std::uint64_t failed_at;   // first inaccessible byte (may be 2^32); map base for setup errors
    };

    // Successful operations do not erase evidence of a previous refusal.
    [[nodiscard]] std::optional<Fault> last_fault() const noexcept { return fault_; }

    // Trusted setup only. Copy the prefix once; the rest of the page is zero.
    [[nodiscard]] Status map_page(Site site, u32 base, Rights rights,
                                  std::span<const u8> initial = {}) {
        const auto reject = [&](Status status) {
            return fail(status, site, Access::map, base, initial.size(), base);
        };
        if (base % page_size != 0) return reject(bad_alignment);
        if (rights != Rights::read && rights != Rights::write && rights != Rights::read_write)
            return reject(bad_rights);
        if (initial.size() > page_size) return reject(oversized);
        try {
            if (!pages_.try_emplace(base / page_size, rights, initial).second)
                return reject(alias);
        } catch (const std::bad_alloc&) {
            return reject(no_memory);
        }
        return Status::ok;
    }

    template <GuestMemoryWord T>
    [[nodiscard]] Status load(Site site, u32 address, T& out) noexcept {
        return transfer<Access::load>(site, address, out);
    }

    template <GuestMemoryWord T>
    [[nodiscard]] Status store(Site site, u32 address, T value) noexcept {
        return transfer<Access::store>(site, address, value);
    }

private:
    struct Page {
        Rights rights;
        std::array<u8, page_size> bytes;

        Page(Rights mode, std::span<const u8> initial) noexcept : rights(mode) {
            if (!initial.empty()) std::memcpy(bytes.data(), initial.data(), initial.size());
            if (initial.size() < page_size)
                std::memset(bytes.data() + initial.size(), 0, page_size - initial.size());
        }
    };

    std::unordered_map<u32, Page> pages_;
    std::optional<Fault> fault_;

    Status fail(Status status, Site site, Access access, u32 address,
                std::size_t size, std::uint64_t failed_at) noexcept {
        fault_ = Fault{status, site, access, address, size, failed_at};
        return status;
    }

    Status locate(std::uint64_t address, Rights needed, Page*& result) noexcept {
        if (address > UINT32_MAX) return wrap;
        const auto it = pages_.find(static_cast<u32>(address) / page_size);
        if (it == pages_.end()) return unmapped;
        const auto rights = it->second.rights;
        if (rights != needed && rights != Rights::read_write) return denied;
        result = &it->second;
        return Status::ok;
    }

    template <Access op, GuestMemoryWord T>
    Status transfer(Site site, u32 address, T& value) noexcept {
        constexpr bool writing = op == Access::store;
        constexpr Rights needed = writing ? Rights::write : Rights::read;
        Page* first = nullptr;
        if (auto status = locate(address, needed, first); status != Status::ok)
            return fail(status, site, op, address, sizeof(T), address);
        const u32 offset = address % page_size;
        const u32 available = page_size - offset;
        auto* start = first->bytes.data() + offset;
        // pcode_runtime.hpp requires little-endian. memcpy permits unaligned words.
        if (sizeof(T) <= available) {
            if constexpr (writing) std::memcpy(start, &value, sizeof(T));
            else std::memcpy(&value, start, sizeof(T));
            return Status::ok;
        }

        // At most two pages. Validate both before changing RAM or the load result.
        const auto next = static_cast<std::uint64_t>(address) + available;
        Page* second = nullptr;
        if (auto status = locate(next, needed, second); status != Status::ok)
            return fail(status, site, op, address, sizeof(T), next);
        using Bytes = std::array<u8, sizeof(T)>;
        if constexpr (writing) {
            const auto bytes = std::bit_cast<Bytes>(value);
            std::memcpy(start, bytes.data(), available);
            std::memcpy(second->bytes.data(), bytes.data() + available, sizeof(T) - available);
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
