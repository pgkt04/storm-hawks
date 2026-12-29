#pragma once

#include "guest_heap.hpp"
#include "service.hpp"

namespace whole::scale_storage {

inline constexpr u32 owner = 0x7b2480, call_site = 0x7b2495;
inline constexpr u32 caller = 0x622070, entry_call = 0x622119, entry_resume = 0x62211e;

// Only the already-bound scalar service can enter. Inspect live service inputs;
// this does not implement the owner's branch, divide, LEA, push, or cleanup.
inline void reserve(Client& m, Frame& frame, const Step& step, Service service) {
    if (service != Service::allocate_new || frame.site.va != call_site ||
        frame.site.length != 5 || frame.site.op != Site::whole_instruction || &frame.ram != &m.ram)
        frame.reject("unconfirmed scaled scalar service");

    // From the pre-service ESP: pushed argument +0, twelve local bytes +4,
    // owner's return slot +16, incoming (unsigned count, zero) at +20, +24.
    constexpr u32 slot_offset = 16, arg_bytes = 8;
    const u32 sp = frame.stack_pointer();
    const auto slot = std::uint64_t{sp} + slot_offset;
    // The protected ordinary E8 call proves the exact stack slot and both
    // incoming words are below the previous frame's ceiling. Never accept a
    // numerically identical argument from another caller of the same owner.
    if (!m.policy.fits_service(sp, slot_offset) ||
        !m.policy.direct_frame(entry_call, owner, entry_resume, slot, arg_bytes) ||
        m.callers[m.policy.depth() - 1] != caller)
        frame.reject("scaled allocation caller frame");
    if (frame.get32(static_cast<u32>(slot)) != entry_resume || frame.get32(sp + 24) != 0)
        frame.reject("scaled allocation caller words");
    const u32 count = frame.get32(sp + 20);
    const auto edi = step.reg(28, 4), ecx = step.reg(4, 4), edx = step.reg(8, 4);
    const auto pushed = frame.arg(0);
    const auto bytes = std::uint64_t{count} * 4;
    if (!count || edi != count || ecx != count || bytes > UINT32_MAX || bytes != edx || bytes != pushed)
        frame.reject("scaled scalar extent does not match guest inputs");

    // The arena enforces the offline budget and scalar provenance. An
    // exhausted arena is a stop, not guest null or a synthetic exception.
    u32 pointer;
    const auto status = GuestHeap::reserve_new_storage(frame.ram, frame.site, pushed, pointer);
    if (status != Status::ok) throw Fault{Stop::memory, frame.site.va, status};
    frame.set_result(pointer);
}

} // namespace whole::scale_storage
