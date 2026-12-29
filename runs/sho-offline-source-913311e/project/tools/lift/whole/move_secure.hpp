#pragma once

#include "guest_heap.hpp"
#include "string_services.hpp"

#include <cstring>
#include <span>

namespace whole {

// Success body only. The caller must prove the wrapper, parent and pushed
// subranges. No import grant, invalid-parameter path or instruction retirement.
inline void move_secure(Client& m, Frame& f) {
    const auto site = f.site;
    if ((site.va != 0x7b2822 && site.va != 0x50aac3) || site.length != 6 ||
        site.op != Site::whole_instruction || &f.ram != &m.ram ||
        &f.environment != &m.environment || f.has_result())
        f.reject("unconfirmed memmove_s frame");

    // The entire stack, including the pending return word and all four
    // arguments, must be disjoint from both ledger-backed spans below.
    static_assert(command_page <= GuestHeap::base);
    constexpr u32 word = sizeof(u32), args = 4 * word;
    const u32 sp = f.stack_pointer();
    if (Step(m, site.va, site.length).reg(esp, word) != sp || sp % word ||
        m.stack.end > command_page || std::uint64_t{m.stack.begin} + word > sp ||
        std::uint64_t{sp} + args > m.stack.end || !m.policy.fits_service(sp, args))
        throw Fault{Stop::bad_call, site.va, Status::ok, CallStatus::stack_bounds};
    if (const auto status = f.ram.check_word_store(site, sp - word); status != Status::ok)
        throw Fault{Stop::memory, site.va, status};

    // Byte counts, not element counts. Admit only nonempty moves; both
    // extents must fit a single live allocation, not just mapped pages.
    const u32 destination = f.arg(0), capacity = f.arg(1);
    const u32 source = f.arg(2), count = f.arg(3);
    if (!count || count > capacity || capacity > GuestHeap::storage_remaining(f.ram, destination) ||
        count > GuestHeap::storage_remaining(f.ram, source))
        f.reject("memmove_s outside live guest storage");

    // Check every source byte before the sole atomic write, even for overlap.
    // An exact self-move needs the same reads but no staging or publication.
    const auto collect = [&](std::span<u8> bytes) {
        u32 i = 0;
        for (; count - i >= word; i += word) {
            const auto value = f.get32(source + i);
            if (!bytes.empty()) std::memcpy(bytes.data() + i, &value, word);
        }
        for (; i < count; ++i) {
            const auto value = f.get8(source + i);
            if (!bytes.empty()) bytes[i] = value;
        }
    };
    if (destination == source) collect({});
    else string_detail::commit(f, destination, count, collect);
    f.set_result(0); // errno_t, not the destination address
}

} // namespace whole
