#pragma once

#include "guest_heap.hpp"
#include "service.hpp"
#include "ctor_storage.hpp"
#include <algorithm>

namespace whole {

// Only the calls in the sealed manifest receive a rule, never an IAT slot.
inline bool storage_permitted(const Client& m, u32 pc, Service service, u32 size) noexcept {
    const auto i = std::lower_bound(m.storage.begin(), m.storage.end(), pc,
        [](const StorageRule& rule, u32 key) { return rule.pc < key; });
    return i != m.storage.end() && i->pc == pc && i->service == service && i->size == size;
}

// The original command-line array has a dynamic, fully checked string length.
// Other new/new[] calls require the exact immediate, even at a verified site.
inline void reserve_storage(Client& m, Frame& frame, Service service) {
    if (frame.site.length != 5 || &m.ram != &frame.ram)
        frame.reject("unconfirmed allocation frame");
    const auto count = frame.arg(0);
    if (service == Service::allocate_array && frame.site.va == 0x401212) {
        constexpr u32 extent = 0x160 + 4 * 4; // local frame, three saved registers and argument
        constexpr u32 first = 0x68, capacity = 260;
        static_assert(first + capacity == extent - 4); // cookie, not buffer space
        const u32 sp = frame.stack_pointer();
        if (!count || count > capacity || !m.policy.depth() ||
            !m.policy.fits_service(sp, extent) || m.policy.fits_service(sp, extent + 1))
            frame.reject("unconfirmed array extent");
        for (u32 i = 0; i < count; ++i) {
            if ((frame.get8(sp + first + i) == 0) != (i == count - 1))
                frame.reject("array length does not match the guest string");
        }
    } else if ((service != Service::allocate_new && service != Service::allocate_array) ||
               !storage_permitted(m, frame.site.va, service, count)) {
        frame.reject("unconfirmed literal allocation");
    }
    if (frame.site.va == ctor_pair::second)
        ctor_pair::require_second(m, frame, service, count);
    u32 pointer;
    const auto status = service == Service::allocate_array
        ? GuestHeap::reserve_new_array_storage(frame.ram, frame.site, count, pointer)
        : GuestHeap::reserve_new_storage(frame.ram, frame.site, count, pointer);
    // Failure is not a null return. No throwing allocator or new-handler is available.
    if (status != Status::ok) throw Fault{Stop::memory, frame.site.va, status};
    frame.set_result(pointer);
}

} // namespace whole
