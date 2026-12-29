#pragma once

#include "guest_heap.hpp"
#include "service.hpp"

namespace whole {

// The three scalar allocation calls have literal size arguments. The array
// request is a checked, terminated stack string. No C allocation or delete
// operation can adopt these addresses. Storage is undefined until written.
inline void reserve_storage(Client& m, Frame& frame, Service service) {
    if (frame.site.length != 5 || &m.ram != &frame.ram)
        frame.reject("unconfirmed allocation frame");
    const auto count = frame.arg(0);
    if (service == Service::allocate_array) {
        constexpr u32 extent = 0x160 + 4 * 4; // local frame, three saved registers and argument
        constexpr u32 first = 0x68, capacity = 260;
        static_assert(first + capacity == extent - 4); // cookie, not buffer space
        const u32 sp = frame.stack_pointer();
        if (frame.site.va != 0x401212 || !count || count > capacity || !m.policy.depth() ||
            !m.policy.fits_service(sp, extent) || m.policy.fits_service(sp, extent + 1))
            frame.reject("unconfirmed array extent");
        for (u32 i = 0; i < count; ++i) {
            if ((frame.get8(sp + first + i) == 0) != (i == count - 1))
                frame.reject("array length does not match the guest string");
        }
    } else if (service != Service::allocate_new ||
               !((frame.site.va == 0x811b82 && count == 0x30) ||
                 (frame.site.va == 0x62317e && count == 0x200) ||
                 (frame.site.va == 0x41f14f && count == 0x31138))) {
        frame.reject("unconfirmed scalar allocation");
    }
    u32 pointer;
    const auto status = service == Service::allocate_array
        ? GuestHeap::reserve_new_array_storage(frame.ram, frame.site, count, pointer)
        : GuestHeap::reserve_new_storage(frame.ram, frame.site, count, pointer);
    // Failure is not a null return. No throwing allocator or new-handler is available.
    if (status != Status::ok) throw Fault{Stop::memory, frame.site.va, status};
    frame.set_result(pointer);
}

} // namespace whole
