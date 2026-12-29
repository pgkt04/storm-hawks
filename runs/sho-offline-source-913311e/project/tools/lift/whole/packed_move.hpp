#pragma once

#include "integer/xmm_ops.hpp"

namespace whole::packed_move {

// These are bit transports, not FP arithmetic. The XMM file already carries
// one validity bit per dword. Never substitute a numeric zero for an unknown.
inline void load(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                 unsigned dst, pcode::integer::Word ea) {
    using namespace pcode;
    using namespace pcode::integer;
    if (dst >= xmm_count) throw Fault{Stop::unsupported, pc};
    GuestMemory::Bytes16 bytes;
    s.load(ea, bytes);
    s.retire();
    m.xmm[dst] = {std::bit_cast<decltype(XmmRegister::lanes)>(bytes), xmm_all_lanes};
}

inline void load_aligned(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                         unsigned dst, pcode::integer::Word ea) {
    using namespace pcode::integer;
    if ((ea & 15u) != 0) throw Fault{Stop::unsupported, pc};
    load(m, s, pc, dst, ea);
}
inline void store(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                  unsigned src, pcode::integer::Word ea) {
    using namespace pcode;
    using namespace pcode::integer;
    if (src >= xmm_count || m.xmm[src].known != xmm_all_lanes)
        throw Fault{Stop::unsupported, pc};
    s.retire(ea, std::bit_cast<GuestMemory::Bytes16>(m.xmm[src].lanes));
}

inline void shuffle(pcode::integer::Machine& m, pcode::integer::Step& s, pcode::u32 pc,
                    unsigned dst, unsigned src, unsigned imm) {
    using namespace pcode;
    using namespace pcode::integer;
    if (dst >= xmm_count || src >= xmm_count || imm > 0xffu)
        throw Fault{Stop::unsupported, pc};
    XmmRegister result;
    for (unsigned out = 0; out < xmm_lanes; ++out, imm >>= 2) {
        const auto& from = m.xmm[out < 2 ? dst : src];
        const unsigned lane = imm & 3u;
        result.lanes[out] = from.lanes[lane];
        result.known |= u8(((from.known >> lane) & 1u) << out);
    }
    s.retire();
    m.xmm[dst] = result;  // both operands were read before writing an aliased lane
}

} // namespace whole::packed_move
