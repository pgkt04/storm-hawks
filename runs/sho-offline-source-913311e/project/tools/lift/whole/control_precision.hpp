#pragma once

#include "service.hpp"

namespace whole {

// Service body only. The static caller must identify the named import and its
// direct E8 call; local_call owns the three-word cdecl frame, return-slot
// preflight, integer result, ABI clobbers and instruction retirement.
inline void control_precision(Client& m, Frame& frame) {
    if (&frame.ram != &m.ram || frame.site.length != 5 || frame.site.op != Site::whole_instruction)
        frame.reject("expected the client's near-call service frame");

    // MSVCR80 x86 encodings, NOT the hardware control-word encodings. A null
    // currentControl means no output word. Refuse even extra bits outside the
    // mask: neither other callers nor the invalid-parameter path are modeled.
    constexpr u32 pc_53 = 0x00010000, mcw_pc = 0x00030000;
    if (frame.arg(0) != 0 || frame.arg(1) != pc_53 || frame.arg(2) != mcw_pc)
        frame.reject("only _controlfp_s(nullptr, _PC_53, _MCW_PC) is modeled");

    // No restore/reset, no host control word, no change to MXCSR or ST(i).
    // Failure leaves the ledger and the frame result alone; no invented errno.
    if (const auto s = m.x87.select_precision53(); s != Status::ok)
        throw Fault{Stop::unsupported, frame.site.va, s};
    frame.set_result(0);
}

} // namespace whole
