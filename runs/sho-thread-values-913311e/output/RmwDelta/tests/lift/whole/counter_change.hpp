#pragma once

#include "guest_heap.hpp"

// Diagnostic only. No caller, import, site permit, guest machine or external RAM.
namespace whole::counter_test {
using pcode::GuestHeap;
using pcode::GuestMemory;
using pcode::Site;
using pcode::Status;
using pcode::u8;
using pcode::u32;

enum class Delta : u8 { increment, decrement };

[[nodiscard]] constexpr bool valid(Delta op) noexcept {
    return op == Delta::increment || op == Delta::decrement;
}

// LONG result bits, not a carry, sign classification or the pre-change value.
[[nodiscard]] constexpr std::optional<u32> changed(u32 old, Delta op) noexcept {
    if (!valid(op)) return std::nullopt;
    return op == Delta::increment ? pcode::int_add(old, u32{1}) : pcode::int_sub(old, u32{1});
}

// One invented issuer with a private scalar allocation. The only authority is
// this instance, never a plausible address, byte pattern or storage size. No
// other writer can replace the snapshot or restore a withdrawn definition.
class Counter final {
    static constexpr u32 extent = 12;
    GuestMemory ram_;
    u32 origin_{}; // retained after retirement: this issuer cannot be reused

    [[nodiscard]] bool live() const noexcept {
        return GuestHeap::live_scalar_size(ram_, origin_) == extent;
    }

public:
    Counter() = default;
    Counter(const Counter&) = delete;
    Counter& operator=(const Counter&) = delete;

    [[nodiscard]] u32 address() const noexcept { return origin_; }

    [[nodiscard]] Status issue(Site site, u32 initial) {
        if (origin_) return GuestMemory::denied;
        const auto status = GuestHeap::reserve_new_storage(ram_, site, extent, origin_);
        if (status != Status::ok) return status;
        // Leave both neighboring words undefined. A range is not a value.
        return ram_.store(site, origin_, initial);
    }

    [[nodiscard]] Status retire(Site site) noexcept {
        if (!live()) return GuestMemory::denied;
        return GuestHeap::release_new_storage(ram_, site, origin_);
    }

    [[nodiscard]] Status change(Site site, const Counter& source, u32 address,
                                Delta op, u32& eax) noexcept {
        if (!valid(op) || &source != this || address != origin_ || address % sizeof(u32) || !live())
            return GuestMemory::denied;
        u32 old{};
        if (auto s = ram_.load(site, address, old); s != Status::ok) return s;
        const auto next = *changed(old, op); // direction checked before probing the operand
        // Single-owner RAM: one checked store, then an infallible publication.
        if (auto s = ram_.store(site, address, next); s != Status::ok) return s;
        eax = next;
        return Status::ok;
    }

    [[nodiscard]] Status withdraw(Site site, std::size_t byte) noexcept {
        if (byte >= sizeof(u32) || !live()) return GuestMemory::denied;
        return ram_.store_partial(site, origin_ + static_cast<u32>(byte), {}, 1);
    }

    [[nodiscard]] Status load(Site site, u32 address, u32& out) noexcept {
        return ram_.load(site, address, out);
    }
    [[nodiscard]] Status load_byte(Site site, u32 address, u8& out) noexcept {
        return ram_.load(site, address, out);
    }
};
} // namespace whole::counter_test
