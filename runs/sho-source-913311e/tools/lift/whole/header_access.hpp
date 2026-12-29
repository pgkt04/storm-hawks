#pragma once

#include "program.hpp"
#include "observed_header_fields.hpp"

namespace whole {

// Only instructions with observed scalar PE-field reads use this step. They
// may not fall back to general memory when the dynamic effective address differs.
class HeaderStep : public Step {
    u32 address_;
public:
    HeaderStep(Machine& m, u32 pc, u8 length) : Step(m, pc, length), address_(pc) {}
    Word load(Word where, unsigned bytes) const {
        if (const auto value = load_observed_header(address_, where, bytes)) return *value;
        throw Fault{Stop::memory, address_, GuestMemory::unmapped};
    }
};

}  // namespace whole
