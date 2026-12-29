#pragma once

#include "app_strchr.hpp"

namespace whole::text_calls {

// These are translator-owned witnesses, never values decoded from guest RAM.
// Only emit bind/invoke after exact bytes, p-code, IAT identity, owner, use,
// continuation and local def-use flow have passed the static recognizer.
using Definition = pcode::integer::ImportDefinition;
inline constexpr Definition slash{0x623e00, 0x623e3e, 0x8a46b0, 12};
struct Use {
    Definition definition;
    u32 call_pc;
};

// The intersection of the checked IAT service table and the existing cdecl
// string services. A slot is an image-specific name, not a callable address.
inline Service approved_service(u32 slot, u32 pc) {
    switch (slot) {
    case 0x008a46bc: return Service::string_token;
    case 0x008a4590: return Service::memory_move;
    default: throw Blocked{pc, "import", "not an approved string import slot"};
    }
}

inline void bind(Client& m, u32 owner, u32 pc, const Definition& def) {
    if (!owner || owner != def.owner || pc != def.load_pc ||
        ((owner == slash.owner || pc == slash.load_pc) && def != slash))
        throw Blocked{pc, "MOV", "mismatched string import definition"};
    if (def == slash) check_app_strchr_bind(m, pc);
    else (void)approved_service(def.slot, pc);
    Step step(m, pc, 6);  // 8B /r, mod=00 r/m=101 + disp32
    step.retire_import(def);
}

// A two-byte CALL to the register named by the certified use, NOT an indirect
// Transfer and NOT an arbitrary-length overload of the direct import ABI.
void invoke(Client& m, u32 owner, u32 pc, const Use& use);

} // namespace whole::text_calls
