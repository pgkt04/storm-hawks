// Synthetic dwords and guest-state fixtures only. No host floating point.
#include "float_convert.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <optional>

namespace {
using namespace pcode;
using namespace pcode::integer;
namespace cvt = whole::sse32;
namespace math = cvt::convert_detail;

#define CHECK(e) do { if (!(e)) { std::fprintf(stderr, "FloatConvert:%d: %s\n", __LINE__, #e); std::abort(); } } while (false)

constexpr u32 sign = 0x80000000u, pe = 0x20, ie = 1, reset = 0x1f80;
constexpr u32 pc = 0x1200, page = 0x3000;
constexpr unsigned x = 7, g = 28;
constexpr Site site{pc, 4, Site::whole_instruction};

constexpr bool answer(auto convert, u32 input, u32 expected, u32 flags) {
    cvt::Result out{};
    return convert(input, out) == Status::ok && out.bits == expected && out.exceptions == flags;
}

static_assert(answer(math::from_integer, 0, 0, 0));
static_assert(answer(math::from_integer, 1, 0x3f800000, 0));
static_assert(answer(math::from_integer, 0xffffffff, 0xbf800000, 0));
static_assert(answer(math::from_integer, 0x80000000, 0xcf000000, 0));
static_assert(answer(math::from_integer, 0x7fffffff, 0x4f000000, pe));
static_assert(answer(math::from_integer, 0xffffff, 0x4b7fffff, 0));
static_assert(answer(math::from_integer, 0x01000001, 0x4b800000, pe));
static_assert(answer(math::from_integer, 0x01000003, 0x4b800002, pe));
static_assert(answer(math::to_integer, 0x80000000, 0, 0));
static_assert(answer(math::to_integer, 0x80000001, 0, pe));
static_assert(answer(math::to_integer, 0xbfffffff, 0xffffffff, pe));
static_assert(answer(math::to_integer, 0x4effffff, 0x7fffff80, 0));
static_assert(answer(math::to_integer, 0xceffffff, 0x80000080, 0));
static_assert(answer(math::to_integer, 0xcf000000, 0x80000000, 0));
static_assert(answer(math::to_integer, 0xcf000001, 0x80000000, ie));
static_assert(answer(math::to_integer, 0x4f000000, 0x80000000, ie));

void numbers() {
    for (const u32 neg : {0u, sign}) {
        // Integer distances to consecutive binary32 values, both parities,
        // every discarded tail and a carry into the next binade at each scale.
        for (u32 e = 0; e < 31; ++e) {
            const u32 power = 1u << e;
            CHECK(answer(math::from_integer, neg ? 0u - power : power, neg | ((127 + e) << 23), 0));
            if (e < 23) continue;
            const u32 spacing = power / 0x800000u;
            for (u32 fraction : {0u, 1u, 0x234567u, 0x7ffffeu, 0x7fffffu}) {
                const u32 base = power + fraction * spacing;
                const u32 lower = ((127 + e) << 23) | fraction;
                for (u32 d = 0; d < spacing; ++d) {
                    const u32 farther = spacing - d;
                    const u32 near = d < farther || (d == farther && !(lower & 1)) ? lower : lower + 1;
                    const u32 input = base + d;
                    CHECK(answer(math::from_integer, neg ? 0u - input : input, neg | near, d ? pe : 0));
                }
            }
        }
        // Exact rational division for each normal exponent in range. Include
        // both zero encodings, subnormals and all finite out-of-range scales.
        for (u32 e = 0; e < 255; ++e) {
            for (u32 f : {0u, 1u, 2u, 0x155555u, 0x3fffffu, 0x400000u, 0x7fffffu}) {
                const u32 input = neg | (e << 23) | f;
                if (e < 127) {
                    CHECK(answer(math::to_integer, input, 0, e || f ? pe : 0));
                } else if (e <= 158) {
                    const Word numerator = Word{0x800000u + f} << (e - 127);
                    const Word q = numerator / 0x800000u;
                    if (q > (neg ? 0x80000000u : 0x7fffffffu)) {
                        CHECK(answer(math::to_integer, input, sign, ie));
                    } else {
                        const u32 result = neg ? 0u - u32(q) : u32(q);
                        CHECK(answer(math::to_integer, input, result, numerator % 0x800000u ? pe : 0));
                    }
                } else {
                    CHECK(answer(math::to_integer, input, sign, ie));
                }
            }
        }
    }
}

void put_word(Registers& regs, unsigned off, u32 value) {
    for (unsigned i = 0; i < 4; ++i) regs.gpr[off + i] = u8(value >> (8 * i));
}

struct Thread : Machine {
    Thread() : Machine({}, 0x1000, 0x2000, 0x8000, 0x9000, 65536) {
        for (unsigned i = 0; i < regs.gpr.size(); ++i) regs.gpr[i] = u8(0x60 + i);
        for (unsigned i = 0; i < regs.flags.size(); ++i) {
            if (i % 3) regs.known.define(flags_base + i);
            regs.flags[i] = regs.known.defined(flags_base + i) ? u8(i & 1) : u8(0xa5);
        }
        for (unsigned i = 0; i < xmm_count; ++i)
            xmm[i] = {{{0x7f800001u + i, 0xdead0000u + i, 0x7fc00000u + i, 0xabcd0000u + i}}, u8(i)};
    }
};

struct Expected {
    Registers regs;
    XmmFile xmm;
    std::optional<u32> csr;
    Word budget;
    u32 opaque;
    explicit Expected(const Machine& m)
        : regs(m.regs), xmm(m.xmm), csr(m.mxcsr), budget(m.remaining), opaque(m.opaque_owner()) {}

    void check(const Machine& m) const {
        CHECK(m.remaining == budget && m.mxcsr == csr && m.opaque_owner() == opaque);
        CHECK(m.regs.gpr == regs.gpr && m.regs.flags == regs.flags);
        for (unsigned i = flags_base; i < flags_end; ++i)
            CHECK(m.regs.known.defined(i) == regs.known.defined(i));
        for (unsigned i = 0; i < xmm_count; ++i)
            CHECK(m.xmm[i].lanes == xmm[i].lanes && m.xmm[i].known == xmm[i].known);
    }
};

void refused(Machine& m, auto run, Stop why = Stop::unsupported, Status detail = Status::ok) {
    const Expected before(m);
    try {
        Step s(m, pc, site.length);
        run(s);
    } catch (const Fault& fault) {
        CHECK(fault.reason == why && fault.memory == detail && fault.pc == pc);
        before.check(m);
        return;
    }
    CHECK(false);
}

enum class Target { xmm, gpr };
void success(Machine& m, Target dst, u32 value, u32 flags, auto run) {
    Expected after(m);
    --after.budget;
    *after.csr |= flags;
    if (dst == Target::xmm) {
        after.xmm[x].lanes[0] = value;
        after.xmm[x].known |= 1;
    } else {
        put_word(after.regs, g, value);
        after.opaque = 0;  // the only opaque fixture lives at g
    }
    Step s(m, pc, site.length);
    run(s);
    after.check(m);
}

void masks_and_lanes() {
    Thread m;
    const auto from = [&](Step& s) { cvt::cvtsi2ss_reg(m, s, pc, x, g); };
    const auto to = [&](Step& s) { cvt::cvttss2si_reg(m, s, pc, g, x); };
    for (u32 masks = 0; masks < 64; ++masks) for (u32 sticky = 0; sticky < 64; ++sticky) {
        const u32 csr = (masks << 7) | sticky;
        m.mxcsr = csr;
        m.xmm[x].known = u8(sticky & 15);
        put_word(m.regs, g, 0xfefffffdu);  // -(2^24 + 3), tie to the outer even neighbour
        if (masks & pe) success(m, Target::xmm, 0xcb800002, pe, from);
        else refused(m, from);
        m.mxcsr = csr;
        put_word(m.regs, g, sign);
        success(m, Target::xmm, 0xcf000000, 0, from);
        put_word(m.regs, g, 17);
        success(m, Target::gpr, sign, 0, to);  // exact -2^31, IM may be clear
        for (u32 source : {0x00000001u, 0x807fffffu, 0xbfc00000u}) {
            m.mxcsr = csr;
            m.xmm[x].lanes[0] = source;
            put_word(m.regs, g, 17);
            if (masks & pe) success(m, Target::gpr, source == 0xbfc00000u ? 0xffffffffu : 0u, pe, to);
            else refused(m, to);
        }
        m.mxcsr = csr;
        m.xmm[x].lanes[0] = 0x4f000000;
        put_word(m.regs, g, 17);
        if (masks & ie) success(m, Target::gpr, sign, ie, to);
        else refused(m, to);
    }
}

void checked_inputs() {
    Thread m;
    put_word(m.regs, g, 2);
    m.xmm[x].lanes[0] = 0x40000000;
    const auto from = [&](Step& s) { cvt::cvtsi2ss_reg(m, s, pc, x, g); };
    const auto to = [&](Step& s) { cvt::cvttss2si_reg(m, s, pc, g, x); };
    refused(m, from);
    refused(m, to);
    for (unsigned bit = 6; bit < 32; ++bit) {
        if (bit >= 7 && bit < 13) continue;
        m.mxcsr = reset | (1u << bit);
        refused(m, from);
        refused(m, to);
    }
    m.mxcsr = reset;
    for (u8 known = 0; known < 16; known += 2) {
        m.xmm[x].known = known;
        refused(m, to);
        success(m, Target::xmm, 0x40000000, 0, from);
    }
    for (u32 raw : {0x7f800000u, 0xff800000u, 0x7f800001u, 0xffc12345u}) {
        m.xmm[x].lanes[0] = raw;
        refused(m, to, Stop::unsupported, cvt::refused_nonfinite);
    }
    m.xmm[x].lanes[0] = 0x3f800000;
    refused(m, [&](Step& s) { cvt::cvttss2si_reg(m, s, pc, g, xmm_count); });
    refused(m, [&](Step& s) { cvt::cvtsi2ss_reg(m, s, pc, xmm_count, g); });
    for (unsigned bad : {1u, 32u, 0xfffffffcu}) {
        refused(m, [&](Step& s) { cvt::cvtsi2ss_reg(m, s, pc, x, bad); });
        refused(m, [&](Step& s) { cvt::cvttss2si_reg(m, s, pc, bad, x); });
    }
}

void memory_and_retirement() {
    Thread m;
    m.mxcsr = reset;
    m.xmm[x].known = 0xa;
    // Unaligned read-only dwords: +16777217, -2.5. No accessible padding.
    constexpr std::array<u8, 9> bytes{0, 1, 0, 0, 1, 0, 0, 0x20, 0xc0};
    CHECK(m.ram.map_page(site, page, GuestMemory::Rights::read, bytes, 1, 9) == Status::ok);
    CHECK(m.ram.map_page(site, 0xfffff000u, GuestMemory::Rights::read) == Status::ok);
    success(m, Target::xmm, 0x4b800000, pe, [&](Step& s) { cvt::cvtsi2ss_mem(m, s, pc, x, page + 1); });
    m.xmm[x].known = 0;
    m.mxcsr = reset | ie;
    put_word(m.regs, g, page + 5);
    success(m, Target::gpr, 0xfffffffe, pe, [&](Step& s) { cvt::cvttss2si_mem(m, s, pc, g, s.reg(g, 4)); });
    refused(m, [&](Step& s) { cvt::cvttss2si_mem(m, s, pc, g, page + 6); }, Stop::memory, GuestMemory::denied);
    const auto fault = m.ram.last_fault();
    CHECK(fault && fault->access == GuestMemory::Access::load && fault->address == page + 6 && fault->size == 4);
    CHECK(fault->site.va == pc && fault->site.length == site.length && fault->site.op == site.op);
    refused(m, [&](Step& s) { cvt::cvtsi2ss_mem(m, s, pc, x, 0xfffffffeu); }, Stop::memory, GuestMemory::wrap);
    refused(m, [&](Step& s) { cvt::cvttss2si_mem(m, s, pc, g, Word{1} << 32); }, Stop::memory, GuestMemory::wrap);
    m.mxcsr = 0;
    refused(m, [&](Step& s) { cvt::cvtsi2ss_mem(m, s, pc, x, page + 1); });
    refused(m, [&](Step& s) { cvt::cvttss2si_mem(m, s, pc, g, page + 5); });

    // Provoke a late retire failure. Neither XMM validity nor sticky PE
    // can leak from the attempted conversion into the next Step.
    m.mxcsr = reset;
    put_word(m.regs, g, 0x7fffffff);
    refused(m, [&](Step& s) {
        s.store(page + 1, 4, 0);
        cvt::cvtsi2ss_reg(m, s, pc, x, g);
    }, Stop::memory, GuestMemory::denied);
    constexpr ImportDefinition def{0x1100, pc, page, g};
    Step(m, pc, 6).retire_import(def);
    refused(m, [&](Step& s) { cvt::cvtsi2ss_reg(m, s, pc, x, g); });
    m.xmm[x].known = xmm_low_lane;
    m.xmm[x].lanes[0] = 0xc0200000;
    const auto to = [&](Step& s) { cvt::cvttss2si_reg(m, s, pc, g, x); };
    refused(m, [&](Step& s) {
        s.store(page + 1, 4, 0);
        to(s);
    }, Stop::memory, GuestMemory::denied);
    CHECK(Step(m, pc, 4).holds_import(def));
    m.remaining = 1;
    success(m, Target::gpr, 0xfffffffe, pe, to);
    refused(m, to, Stop::exhausted);
}
}  // namespace

int main() {
    numbers();
    masks_and_lanes();
    checked_inputs();
    memory_and_retirement();
}
