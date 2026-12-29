#pragma once

#include "guest_heap.hpp"
#include "string_services.hpp"

namespace whole {

// Translator-side object witness, not an extra guest argument. The caller
// must establish the exact current string extent, INCLUDING its first NUL.
// In particular, a readable page is not evidence for a string object.
struct StringExtent {
    u32 start, bytes;
};

// cdecl (const char*, int) -> guest pointer or null. This is only a service
// body. The checked site supplies provenance and the fused external-call
// boundary owns the stack, return address, clobbers and instruction retirement.
inline void bounded_strchr(Frame& f, StringExtent extent) {
    const auto start = f.arg(0);
    const auto needle = static_cast<u8>(f.arg(1));
    if (!start || start != extent.start || !extent.bytes ||
        extent.bytes - 1 > string_detail::string_limit || extent.bytes - 1 > UINT32_MAX - start)
        f.reject("invalid guest string extent");
    // Single-byte loads alone could silently cross adjacent live allocations.
    if (start < GuestHeap::base + GuestHeap::arena_bytes &&
        start + (extent.bytes - 1) >= GuestHeap::base &&
        GuestHeap::storage_remaining(f.ram, start) < extent.bytes)
        f.reject("guest string outside one live allocation");

    u32 first = 0;
    for (u32 i = 0; i < extent.bytes; ++i) {
        const u8 byte = f.get8(start + i);
        if (!first && byte == needle) first = start + i;
        if ((byte == 0) != (i == extent.bytes - 1))
            f.reject("guest string terminator differs from proven extent");
    }
    // Publish only after validating every byte through and including NUL,
    // even when the very first byte matched.
    f.set_result(first);
}

} // namespace whole
