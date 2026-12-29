#pragma once

#include "service.hpp"
#include <array>
#include <cstdio>
#include <cstdlib>

namespace precision_fixture {
using namespace whole;
using Rights = GuestMemory::Rights;
inline constexpr Site setup{0x401020, 0, Site::whole_instruction};
inline constexpr Site call_site{0x695748, 5, Site::whole_instruction};
inline constexpr u32 base = 0x100000, boundary = base + GuestMemory::page_size;
inline constexpr u32 end = boundary + GuestMemory::page_size, sp = base + 0x400;
inline constexpr u32 guard = 0xa35d79ec;
inline constexpr std::array<CallEdge, 1> edges{{{0x401040, 0x402000, 0x401045}}};

inline void check(bool condition, const char* expression, int line) {
    if (!condition) {
        std::fprintf(stderr, "line %d: %s\n", line, expression);
        std::exit(EXIT_FAILURE);
    }
}
#define PREC_CHECK(x) ::precision_fixture::check(static_cast<bool>(x), #x, __LINE__)
inline void ok(Status s) { PREC_CHECK(s == Status::ok); }
inline Client client() { return Client(edges, 0x401000, 0x700000, base, end, 20); }
inline void map(Client& m, u32 page, Rights rights = Rights::read_write) {
    ok(m.ram.map_page(setup, page, rights));
}
inline void put(Client& m, u32 where, u32 word) { ok(m.ram.store(setup, where, word)); }
inline u32 get(Client& m, u32 where) { u32 word; ok(m.ram.load(setup, where, word)); return word; }
inline void reg(Client& m, unsigned offset, u32 word) {
    for (unsigned i = 0; i < 4; ++i) m.regs.gpr[offset+i] = u8(word >> (8*i));
}
inline void args(Client& m, u32 pointer, u32 out, u32 value, u32 mask) {
    reg(m, esp, pointer);
    put(m, pointer, out); put(m, pointer+4, value); put(m, pointer+8, mask);
}
inline X87Unit::Image image() {
    X87Unit::Image x{};
    x.cw = 0x037f; x.sw = 0x5f61; x.occupied = 0xa9; x.fip = 0x404230;
    for (unsigned i = 0; i < 8; ++i)
        for (unsigned j = 0; j < 10; ++j) x.physical[i].bytes[j] = u8(31*i + 7*j + 3);
    return x;
}
inline bool same_image(const X87Unit::Image& a, const X87Unit::Image& b) {
    if (a.cw != b.cw || a.sw != b.sw || a.occupied != b.occupied || a.fip != b.fip) return false;
    for (unsigned i = 0; i < 8; ++i) if (a.physical[i].bytes != b.physical[i].bytes) return false;
    return true;
}
inline bool same_site(std::optional<Site> a, std::optional<Site> b) {
    if (a.has_value() != b.has_value()) return false;
    return !a || (a->va == b->va && a->length == b->length && a->op == b->op);
}
inline bool same_regs(const Registers& a, const Registers& b) {
    if (a.gpr != b.gpr || a.flags != b.flags) return false;
    for (unsigned i = flags_base; i < flags_end; ++i)
        if (a.known.defined(i) != b.known.defined(i)) return false;
    return true;
}
inline bool same_xmm(const XmmFile& a, const XmmFile& b) {
    for (unsigned i = 0; i < a.size(); ++i)
        if (a[i].known != b[i].known || a[i].lanes != b[i].lanes) return false;
    return true;
}
inline void seed_registers(Client& m) {
    for (unsigned i = 0; i < m.regs.gpr.size(); ++i) m.regs.gpr[i] = u8(3*i + 9);
    for (unsigned i = flags_base; i < flags_end; ++i) {
        if (i != 0x204 && i != 0x208) m.regs.known.define(i);
        m.regs.flags[i-flags_base] = u8(i % 2);
    }
    for (unsigned i = 0; i < m.xmm.size(); ++i) {
        m.xmm[i].known = u8((3*i + 5) & 15u);
        for (unsigned j = 0; j < m.xmm[i].lanes.size(); ++j) m.xmm[i].lanes[j] = guard + i*17 + j;
    }
}
inline void normal(Client& m) {
    map(m, base); seed_registers(m); args(m, sp, 0, 0x10000, 0x30000);
    put(m, sp-8, ~guard); put(m, sp-4, guard); put(m, sp+12, guard);
    ok(m.x87.restore(image()));
}
template<class F> bool blocked(F action) {
    try { action(); } catch (const Blocked& b) { return b.site == call_site.va; }
    return false;
}
template<class F> bool fault(Stop why, Status status, F action, CallStatus call = CallStatus::unknown) {
    try { action(); } catch (const Fault& f) {
        return f.pc == call_site.va && f.reason == why && f.memory == status && f.call == call;
    }
    return false;
}
} // namespace precision_fixture
