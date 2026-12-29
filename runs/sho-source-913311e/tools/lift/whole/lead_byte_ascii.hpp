#pragma once

#include "service.hpp"

namespace whole {

// MSVCR80!_ismbblead(unsigned int), only for the command-tail scan in CRT main.
// 694e4d zero-extends the scanned byte; 694e58 tests the result against zero.
inline constexpr u32 lead_byte_site = 0x694e51;
inline constexpr u8 lead_byte_length = 6;

// No double-byte Windows code page has a lead byte below 80h, so
// the answer for 01..7f does not depend on the CRT code page. All other values
// need that code page, or cannot come from this site, and are refused.
// Reads one guest word. Writes nothing. cdecl: the guest pops its argument.
inline void lead_byte_service(Frame& frame) {
    if (frame.site.va != lead_byte_site || frame.site.length != lead_byte_length)
        frame.reject("_ismbblead outside the reviewed command-tail site");
    const u32 character = frame.arg(0);
    if (character == 0) frame.reject("_ismbblead of NUL cannot come from this site");
    if (character > 0x7f) frame.reject("_ismbblead beyond ASCII depends on the CRT code page");
    frame.set_result(0);
}

}  // namespace whole
