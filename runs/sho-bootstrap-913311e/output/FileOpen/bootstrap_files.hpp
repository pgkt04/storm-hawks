#pragma once

#include "vfs_reader.hpp"

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>
#include <variant>

namespace whole {

// Single-owner backend, not a service or a FILE* representation. Trusted setup
// binds one RAM and immutable catalog for the lifetime of the table. A caller
// must independently prove the scope, full path, ABI and permissible ranges.
class BootstrapFiles {
    using u32 = pcode::u32;
    using Status = pcode::Status;
    using Site = pcode::Site;

public:
    enum class Scope { module, resources };
    enum class Refusal { bad_mode, full, exhausted, bad_handle, unsupported_seek, unsupported_read };
    static constexpr std::size_t capacity = VfsReader::max_records;

    // Opaque runtime metadata, not serializable through any guest interface.
    class Handle {
        friend class BootstrapFiles;
        std::uint64_t stamp_ = 0;
        explicit Handle(std::uint64_t stamp) noexcept : stamp_(stamp) {}
    public:
        Handle() noexcept = default;
    };

    using Open = std::variant<Refusal, VfsError, Status, Handle>;
    using Number = std::variant<Refusal, Status, u32>;
    using Update = std::variant<Refusal, std::monostate>;

    BootstrapFiles(pcode::GuestMemory& ram, VfsReader::Payload module_paths,
                   const VfsReader& resources) noexcept
        : ram_(ram), module_(module_paths), resources_(resources) {}
    BootstrapFiles(pcode::GuestMemory&, VfsReader::Payload, const VfsReader&&) = delete;
    BootstrapFiles(const BootstrapFiles&) = delete;
    BootstrapFiles& operator=(const BootstrapFiles&) = delete;

    // Count excludes the mandatory NUL. The module spelling is the reviewed
    // forward-slash guest name after directory construction, not a CWD-relative
    // leaf. Resources take only the VFS key; no basename stripping or root override.
    [[nodiscard]] Open open(Site site, Scope scope, u32 key, u32 length, u32 mode) noexcept {
        if (module_.empty() || module_.size() > VfsReader::max_file_bytes || !resources_.valid())
            return VfsError::invalid_manifest;
        std::string_view expected;
        switch (scope) {
        case Scope::module: expected = "C:/Storm Hawks Sky Race/dev/game/paths.xml"; break;
        case Scope::resources: expected = "resources.xml"; break;
        default: return VfsError::invalid_scope;
        }
        if (!key || length != expected.size()) return VfsError::invalid_name;
        if (!mode) return Refusal::bad_mode;
        const auto name_ok = matches(site, key, expected);
        if (const auto* fault = std::get_if<Status>(&name_ok)) return *fault;
        if (!std::get<bool>(name_ok)) return VfsError::invalid_name;
        const auto mode_ok = matches(site, mode, "rb");
        if (const auto* fault = std::get_if<Status>(&mode_ok)) return *fault;
        if (!std::get<bool>(mode_ok)) return Refusal::bad_mode;

        Slot* free = find(0);
        if (!free) return Refusal::full;
        std::optional<VfsReader::Cursor> cursor;
        if (scope == Scope::resources) {
            const auto result = resources_.open(ram_, site, key, length);
            if (const auto* fault = std::get_if<Status>(&result)) return *fault;
            if (const auto* error = std::get_if<VfsError>(&result)) return *error;
            cursor = std::get<VfsReader::Cursor>(result);
        }
        const auto stamp = issue();
        if (!stamp) return Refusal::exhausted;
        *free = Slot{stamp, cursor, 0};
        return Handle{stamp};
    }

    // Only binary fseek(stream, 0, SEEK_SET/SEEK_END), not arbitrary CRT IO.
    [[nodiscard]] Update seek(Handle handle, u32 offset, u32 whence) noexcept {
        auto* slot = active(handle);
        if (!slot) return Refusal::bad_handle;
        if (offset || (whence != 0 && whence != 2)) return Refusal::unsupported_seek;
        if (slot->resource) {
            const auto from = whence == 0 ? VfsReader::From::begin : VfsReader::From::end;
            if (!slot->resource->seek(from, 0)) return Refusal::unsupported_seek;
        } else {
            slot->module_position = whence == 0 ? 0 : static_cast<u32>(module_.size());
        }
        return std::monostate{};
    }

    [[nodiscard]] Number tell(Handle handle) noexcept {
        const auto* slot = active(handle);
        if (!slot) return Refusal::bad_handle;
        return slot->position();
    }

    // fread(destination, width, 1, stream). Do not simulate short elements,
    // EOF/error flags or invalid-parameter handlers. The only possible store
    // preflights its entire extent; nothing fallible follows that store.
    [[nodiscard]] Number read(Site site, u32 destination, u32 width, u32 count, Handle handle) noexcept {
        auto* slot = active(handle);
        if (!slot) return Refusal::bad_handle;
        const auto size = slot->resource ? slot->resource->size() : static_cast<u32>(module_.size());
        if (!destination || slot->position() != 0 || width != size || count != 1)
            return Refusal::unsupported_read;
        if (slot->resource) {
            const auto result = slot->resource->read(ram_, site, destination, width);
            if (result.status != Status::ok) return result.status;
            return result.count / width;
        }
        const auto status = ram_.store_bytes(site, destination, module_);
        if (status != Status::ok) return status;
        slot->module_position = static_cast<u32>(module_.size());
        return slot->module_position / width;
    }

    [[nodiscard]] Update close(Handle handle) noexcept {
        auto* slot = active(handle);
        if (!slot) return Refusal::bad_handle;
        *slot = {};
        return std::monostate{};
    }

private:
    struct Slot {
        std::uint64_t stamp{};
        std::optional<VfsReader::Cursor> resource;
        u32 module_position{};
        u32 position() const noexcept { return resource ? resource->tell() : module_position; }
    };
    pcode::GuestMemory& ram_;
    VfsReader::Payload module_;
    const VfsReader& resources_;
    std::array<Slot, capacity> slots_{};

    // A private, non-wrapping identity, not a guest-visible sequence number.
    // Even constructing a new table at the same address cannot revive a copy.
    static std::uint64_t issue() noexcept {
        static std::atomic<std::uint64_t> last{0};
        auto prior = last.load(std::memory_order_relaxed);
        while (prior != UINT64_MAX) {
            if (last.compare_exchange_strong(prior, prior + 1, std::memory_order_relaxed)) return prior + 1;
        }
        return 0;
    }
    Slot* find(std::uint64_t stamp) noexcept {
        for (auto& slot : slots_) if (slot.stamp == stamp) return &slot;
        return nullptr;
    }
    Slot* active(Handle h) noexcept { return h.stamp_ ? find(h.stamp_) : nullptr; }

    std::variant<Status, bool> matches(Site site, u32 address, std::string_view expected) const noexcept {
        if (expected.size() > UINT32_MAX - address) return pcode::GuestMemory::wrap;
        for (u32 i = 0; i <= expected.size(); ++i) {
            pcode::u8 byte;
            const auto cursor = address + i;
            if (i && cursor % pcode::GuestMemory::page_size == 0) {
                // A word straddling the boundary also proves a common RAM
                // origin. Two adjacent heap allocations cannot supply one name.
                pcode::u16 pair;
                const auto status = ram_.load(site, cursor - 1, pair);
                if (status != Status::ok) return status;
                byte = static_cast<pcode::u8>(pair >> 8);
            } else {
                const auto status = ram_.load(site, cursor, byte);
                if (status != Status::ok) return status;
            }
            if (byte != (i == expected.size() ? 0 : expected[i])) return false;
        }
        return true;
    }
};

}  // namespace whole
