#pragma once

#include "guest_memory.hpp"
#include "vfs_gate.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>
#include <variant>

namespace whole {

// Trusted setup supplies parallel, immutable arrays in VfsGate order. A key's
// approval covers the payload at exactly that index. The backing storage must
// outlive the reader and its cursors; no guest address ever denotes that storage.
class VfsReader {
    using Address = pcode::u32;

public:
    using Payload = std::span<const pcode::u8>;
    static constexpr std::size_t max_records = 3;
    static constexpr std::size_t max_file_bytes = 8192;

    enum class From { begin, current, end };
    struct Read {
        pcode::Status status;
        pcode::u32 count;
    };

    class Cursor {
        friend class VfsReader;
        VfsOrigin origin_;
        Payload bytes_;
        pcode::u32 position_ = 0;

        constexpr Cursor(VfsOrigin origin, Payload bytes) noexcept : origin_(origin), bytes_(bytes) {}

    public:
        [[nodiscard]] constexpr VfsOrigin origin() const noexcept { return origin_; }
        [[nodiscard]] constexpr pcode::u32 size() const noexcept { return static_cast<pcode::u32>(bytes_.size()); }
        [[nodiscard]] constexpr pcode::u32 tell() const noexcept { return position_; }

        // The endpoint is legal. Check both bounds before adding, even for INT64_MIN.
        [[nodiscard]] constexpr bool seek(From from, std::int64_t offset) noexcept {
            std::int64_t base;
            switch (from) {
            case From::begin: base = 0; break;
            case From::current: base = position_; break;
            case From::end: base = size(); break;
            default: return false;
            }
            if (offset < -base || offset > size() - base) return false;
            position_ = static_cast<pcode::u32>(base + offset);
            return true;
        }

        // Validate and publish only the available prefix, never an EOF suffix.
        // GuestMemory checks every page before writing. No other effect can fail.
        [[nodiscard]] Read read(pcode::GuestMemory& ram, pcode::Site site, Address destination,
                                pcode::u32 requested) noexcept {
            const auto count = std::min(requested, size() - position_);
            if (!count) return {pcode::Status::ok, 0};
            const auto status = ram.store_bytes(site, destination, bytes_.subspan(position_, count));
            if (status != pcode::Status::ok) return {status, 0};
            position_ += count;
            return {status, count};
        }
    };

    using Open = std::variant<VfsError, pcode::Status, Cursor>;

    // Bootstrap resource data only: neither profile entries nor module paths.xml
    // are supplied here. VfsGate still checks tags, origin, spelling and order.
    constexpr VfsReader(std::span<const VfsKey> keys, std::span<const Payload> payloads) noexcept
        : keys_(keys), payloads_(payloads) {
        if (keys.size() > max_records || keys.size() != payloads.size()) return;
        for (std::size_t i = 0; i < keys.size(); ++i) {
            const auto& key = keys[i];
            if (key.origin == VfsOrigin::profile || key.approval != VfsApproval::data ||
                !key.name.ends_with(".xml") || payloads[i].empty() || payloads[i].size() > max_file_bytes)
                return;
        }
        gate_.emplace(keys);
    }

    [[nodiscard]] constexpr bool valid() const noexcept { return gate_ && gate_->valid(); }

    // The caller supplies the full guest name length excluding a terminator. No
    // scan past the range, normalization, fallback root, or host path conversion.
    [[nodiscard]] Open open(pcode::GuestMemory& ram, pcode::Site site, Address name,
                            pcode::u32 length) const noexcept {
        if (!valid()) return VfsError::invalid_manifest;
        if (!length || length > vfs_detail::max_name_bytes) return VfsError::invalid_name;
        if (length - 1 > UINT32_MAX - name) return pcode::GuestMemory::wrap;
        std::array<char, vfs_detail::max_name_bytes> buffer;
        for (pcode::u32 i = 0; i < length; ++i) {
            pcode::u8 byte;
            const auto status = ram.load(site, name + i, byte);
            if (status != pcode::Status::ok) return status;
            buffer[i] = static_cast<char>(byte);
        }
        const auto result = gate_->resolve(VfsScope::resources, std::string_view{buffer.data(), length});
        if (const auto* error = std::get_if<VfsError>(&result)) return *error;
        const auto& selected = std::get<VfsKey>(result);
        for (std::size_t i = 0; i < keys_.size(); ++i) {
            if (keys_[i].origin == selected.origin && keys_[i].name == selected.name)
                return Cursor{selected.origin, payloads_[i]};
        }
        return VfsError::invalid_manifest;
    }

private:
    std::span<const VfsKey> keys_;
    std::span<const Payload> payloads_;
    std::optional<VfsGate> gate_;
};

}  // namespace whole
