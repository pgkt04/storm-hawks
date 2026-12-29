#pragma once

#include "guest_memory.hpp"

#include <span>

namespace whole {

// Trusted setup only. An alias or refused page throws GuestMemory::Fault;
// no part of a refused image is installed.
void map_image(pcode::GuestMemory& ram);

namespace image_detail {

struct Page {
    pcode::u32 va;
    pcode::GuestMemory::Rights rights;
    std::span<const pcode::u8> initial;
};

// Defined by the generated translation unit, or by the synthetic test instead.
std::span<const Page> pages() noexcept;

}  // namespace image_detail
}  // namespace whole
