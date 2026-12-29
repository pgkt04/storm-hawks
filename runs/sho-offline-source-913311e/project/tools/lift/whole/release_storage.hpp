#pragma once

#include "guest_heap.hpp"
#include "service.hpp"

namespace whole {

// Effect only, not a call grant. The caller must independently admit the exact
// owner/PC/fallthrough/E8-target/import-slot/service tuple. No indirect entry,
// destructor, cookie adjustment, C free, or object/argument provenance inference.
inline void release_storage(Client& m, Frame& frame, Service service) {
    const auto site = frame.site;
    if ((service != Service::release_new && service != Service::release_array) ||
        !site.va || site.length != 5 || site.va > UINT32_MAX - site.length ||
        site.op != Site::whole_instruction || &frame.ram != &m.ram ||
        &frame.environment != &m.environment || frame.has_result())
        frame.reject("unconfirmed C++ release frame");

    // initialize_thread places the entire stack below command_page. Heap page
    // retirement starts at or above GuestHeap::base. Thus neither [sp-4,sp)
    // nor [sp,sp+4), nor any enclosing return word, can be in a retired page.
    static_assert(command_page <= GuestHeap::base);
    constexpr u32 word = sizeof(u32);
    const u32 sp = frame.stack_pointer();
    if (Step(m, site.va, site.length).reg(esp, word) != sp || sp % word ||
        m.stack.end > command_page || std::uint64_t{m.stack.begin} + word > sp ||
        std::uint64_t{sp} + word > m.stack.end || !m.policy.fits_service(sp, word))
        throw Fault{Stop::bad_call, site.va, Status::ok, CallStatus::stack_bounds};
    if (const auto s = frame.ram.check_word_store(site, sp - word); s != Status::ok)
        throw Fault{Stop::memory, site.va, s};

    // Read even for null: an undefined or missing argument is not a null
    // pointer. Only the selected family operation can retire the exact origin.
    const u32 ptr = frame.arg(0);
    const auto status = service == Service::release_new
        ? GuestHeap::release_new_storage(frame.ram, site, ptr)
        : GuestHeap::release_new_array_storage(frame.ram, site, ptr);
    if (status != Status::ok) throw Fault{Stop::memory, site.va, status};
    // Void cdecl. No result, ESP update, clobber, or return-word write here.
}

} // namespace whole
