#pragma once

#include "integer/machine.hpp"
#include "service.hpp"

namespace whole {

// Win32 LONG is a guest dword. Single-owner guest RAM cannot interleave another
// access during this service; no native locks, atomics, or address translation.
inline void atomic_service(Frame& frame, Service service) {
    const bool compare = service == Service::interlocked_compare_exchange;
    if (!compare && service != Service::interlocked_exchange)
        frame.reject("not an interlocked service");

    const u32 destination = frame.arg(0);
    const u32 replacement = frame.arg(1);
    if (destination % sizeof(u32) != 0)
        throw pcode::integer::Fault{pcode::integer::Stop::memory, frame.site.va,
                                    GuestMemory::bad_alignment};

    const u32 old = frame.get32(destination);
    if (compare && old != frame.arg(2)) {
        // A mismatch leaves bytes unchanged but still requires an R/W operand.
        const auto status = frame.ram.check_word_store(frame.site, destination);
        if (status != Status::ok)
            throw pcode::integer::Fault{pcode::integer::Stop::memory, frame.site.va, status};
    } else {
        frame.put32(destination, replacement);
    }
    frame.set_result(old);
}

}  // namespace whole
