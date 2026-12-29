#pragma once

#include "program.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>

namespace whole {

// MSVCR80!_acmdln is data: a bound IAT entry would hold the address of a char*.
// The guest IAT stays zero and read-only. Only the statically matched MOV gets
// this cell's guest address; the cell itself is ordinary, read-only guest RAM.
class AcmdlnImport {
    u32 slot{};
    u32 cell{};

public:
    static constexpr u32 text_limit = 32767;  // bytes, including the NUL

    AcmdlnImport() = default;  // unbound: every load is refused

    // Trusted setup, after the image and the command text are mapped. The cell
    // takes a fresh page. Mapping is last, so a refusal leaves guest RAM as it was.
    AcmdlnImport(GuestMemory& ram, u32 iat_slot, u32 page, u32 text) {
        const Site setup{iat_slot, 0, Site::whole_instruction};
        if (!page || !text) throw Blocked{iat_slot, "_acmdln", "null guest address"};

        u32 entry{};
        if (ram.load(setup, iat_slot, entry) != Status::ok) throw *ram.last_fault();
        if (entry) throw Blocked{iat_slot, "_acmdln", "IAT entry is not zero"};

        const auto end = std::min(std::uint64_t{text} + text_limit, std::uint64_t{1} << 32);
        std::uint64_t at = text;
        for (u8 byte = 1; byte; ++at) {
            if (at == end) throw Blocked{iat_slot, "_acmdln", "unterminated command line"};
            if (ram.load(setup, static_cast<u32>(at), byte) != Status::ok) throw *ram.last_fault();
        }

        const auto pointer = std::bit_cast<std::array<u8, sizeof(text)>>(text);
        if (ram.map_page(setup, page, GuestMemory::Rights::read, pointer) != Status::ok)
            throw *ram.last_fault();
        slot = iat_slot;
        cell = page;
    }

    // A1 imm32: MOV EAX,[iat_slot]. Flags are unchanged; nothing retires on refusal.
    void load(Machine& machine, u32 pc, u32 iat_slot) const {
        if (!cell || iat_slot != slot) throw Blocked{pc, "MOV", "no cell for this data import"};
        Step step(machine, pc, 5);
        if (step.load(iat_slot, 4) != 0) throw Blocked{pc, "MOV", "IAT entry is not zero"};
        step.put(0, 4, cell);
        step.retire();
    }
};

}  // namespace whole
