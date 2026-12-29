#include "image.hpp"

#include <utility>

namespace whole {

void map_image(pcode::GuestMemory& ram) {
    // GuestMemory has no unmap. Stage setup so even a late alias preserves
    // any existing mappings and cannot leave a partially available image.
    auto staged = ram;
    constexpr pcode::u32 iat_base = 0x8a4000, iat_size = 0xa48;
    for (const auto& page : image_detail::pages()) {
        const pcode::Site setup{page.va, 0, pcode::Site::whole_instruction};
        // The erased IAT is a hole, not a source of successful null-pointer reads.
        const auto first = page.va == iat_base ? iat_size : 0u;
        if (staged.map_page(setup, page.va, page.rights, page.initial, first) != pcode::Status::ok)
            throw *staged.last_fault();
    }
    ram = std::move(staged);
}

}  // namespace whole
