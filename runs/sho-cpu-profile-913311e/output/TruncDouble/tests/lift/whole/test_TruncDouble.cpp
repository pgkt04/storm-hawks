// Invented raw binary64 encodings and thread state. No host FP operations.
#include "trunc_double.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <optional>

namespace {
using namespace pcode;
using namespace pcode::integer;
namespace cvt = whole::sse32;

#define CHECK(e) do { if (!(e)) { std::fprintf(stderr, "TruncDouble:%d: %s\n", __LINE__, #e); std::abort(); } } while (false)

constexpr u32 pc = 0x1230, page = 0x3000, slot = page + 17;
constexpr u32 ie = 1, pe = 0x20, reset = 0x1f80, indefinite = 0x80000000u;
constexpr Site site{pc, 5, Site::whole_instruction};
constexpr ImportDefinition tag{0x1100, 0x1110, 0x7000, 28};

void define(Registers& regs, unsigned off, u32 value) {
    for (unsigned i = 0; i < 4; ++i) regs.gpr[off + i] = u8(value >> (8 * i));
    regs.gpr_known |= 15u << off;
}

struct Thread : Machine {
    Thread() : Machine({}, 0x1000, 0x2000, page, 0x5000, 4096) {
        for (unsigned i = 0; i < regs.gpr.size(); ++i) regs.gpr[i] = u8(0x50 + i);
        regs.gpr_known = 0xaaaaaaaau;
        define(regs, esp, slot);
        regs.flags.fill(0xa5);
        regs.known.define(flags_base);
        regs.flags[0] = 1;
        for (unsigned i = 0; i < xmm_count; ++i)
            xmm[i] = {{{0x7f800001u + i, 0xdead0000u + i, 23, 37}}, u8(i)};
        mxcsr = reset;
        callers[0] = 0x1770;
        CHECK(ram.map_page(site, page, GuestMemory::Rights::read_write) == Status::ok);
    }

    void convert(Step& s, unsigned dst = 0) {
        cvt::cvttsd2si_mem(*this, s, pc, dst, s.reg(esp, 4));
    }
};

struct State {
    Registers regs;
    XmmFile xmm;
    std::optional<u32> csr;
    Word budget;
    u32 owner;

    explicit State(const Thread& m)
        : regs(m.regs), xmm(m.xmm), csr(m.mxcsr), budget(m.remaining), owner(m.opaque_owner()) {}

    void check(const Thread& m) const {
        CHECK(m.regs.gpr == regs.gpr && m.regs.gpr_known == regs.gpr_known);
        CHECK(m.regs.flags == regs.flags);
        for (unsigned i = flags_base; i < flags_end; ++i)
            CHECK(m.regs.known.defined(i) == regs.known.defined(i));
        for (unsigned i = 0; i < xmm_count; ++i)
            CHECK(m.xmm[i].lanes == xmm[i].lanes && m.xmm[i].known == xmm[i].known);
        CHECK(m.remaining == budget && m.mxcsr == csr && m.opaque_owner() == owner);
        CHECK(m.callers[0] == 0x1770 && m.policy.depth() == 0 && m.policy.remaining() == 4096);
    }
};

void success(Thread& m, unsigned dst, u32 result, u32 raised) {
    State after(m);
    define(after.regs, dst, result);
    *after.csr |= raised;
    --after.budget;
    if (dst == tag.reg_offset) after.owner = 0;
    Step s(m, pc, site.length);
    m.convert(s, dst);
    after.check(m);
}

void refused(Thread& m, auto run, Stop why = Stop::unsupported, Status detail = Status::ok) {
    const State before(m);
    try {
        Step s(m, pc, site.length);
        run(s);
    } catch (const Fault& fault) {
        CHECK(fault.pc == pc && fault.reason == why && fault.memory == detail);
        before.check(m);
        return;
    }
    CHECK(false);
}

void boundaries() {
    struct Case { Word raw; u32 result, raised; };
    constexpr Case cases[] = {
        {0, 0, 0}, {0x8000000000000000ull, 0, 0},
        {1, 0, pe}, {0x800fffffffffffffull, 0, pe}, {0x0010000000000000ull, 0, pe},
        {0x3fefffffffffffffull, 0, pe}, {0xbff0000000000000ull, 0xffffffff, 0},
        {0x3ff0000000000001ull, 1, pe}, {0xbfffffffffffffffull, 0xffffffff, pe},
        {0x4170000010000000ull, 0x01000001, 0},  // 2^24+1: no intermediate binary32
        {0x41dfffffffc00000ull, 0x7fffffff, 0}, {0x41dfffffffffffffull, 0x7fffffff, pe},
        {0xc1dfffffffffffffull, 0x80000001, pe},
        {0xc1e0000000000000ull, 0x80000000, 0},  // -2^31
        {0xc1e0000000000001ull, 0x80000000, pe},
        {0xc1e00000001fffffull, 0x80000000, pe}, // last fractional tail before -2^31-1
        {0xc1e0000000200000ull, indefinite, ie}, {0xc1e0000000200001ull, indefinite, ie},
        {0x41e0000000000000ull, indefinite, ie}, {0x41e0000000000001ull, indefinite, ie},
        {0x41f0000000000000ull, indefinite, ie}, {0xffefffffffffffffull, indefinite, ie},
    };
    Thread m;
    for (const auto& c : cases) {
        CHECK(m.ram.store(site, slot, c.raw) == Status::ok);
        for (u32 mask : {0u, ie, pe, ie | pe}) for (u32 prior : {0x12u, 0x3fu}) {
            m.mxcsr = (mask << 7) | prior;
            m.regs.gpr_known &= ~15u;
            if (c.raised & ~mask) refused(m, [&](Step& s) { m.convert(s); });
            else success(m, 0, c.result, c.raised);
        }
        Word unchanged{};
        CHECK(m.ram.load(site, slot, unchanged) == Status::ok && unchanged == c.raw);
    }
}

void missing_evidence() {
    Thread m;
    const auto run = [&](Step& s) { m.convert(s); };
    m.mxcsr.reset();
    refused(m, run);
    for (unsigned bit = 6; bit < 32; ++bit) {
        if (bit >= 7 && bit < 13) continue;
        m.mxcsr = reset | (1u << bit);
        refused(m, run);
    }
    m.mxcsr = reset;
    for (unsigned dst : {1u, 30u, 32u, 0xfffffffcu})
        refused(m, [&](Step& s) { m.convert(s, dst); });
    for (Word raw : {0x7ff0000000000000ull, 0xfff0000000000000ull,
                     0x7ff0000000000001ull, 0xfff8000000001234ull}) {
        CHECK(m.ram.store(site, slot, raw) == Status::ok);
        refused(m, run, Stop::unsupported, cvt::refused_nonfinite);
    }
    m.regs.gpr_known &= ~(1u << (esp + 3));
    refused(m, run, Stop::undefined_gpr);
}

void memory() {
    Thread m;
    const auto run = [&](Step& s) { m.convert(s); };
    const auto failure = [&](u32 address, Status detail, Word failed_at) {
        define(m.regs, esp, address);
        refused(m, run, Stop::memory, detail);
        const auto f = m.ram.last_fault();
        CHECK(f && f->access == GuestMemory::Access::load && f->status == detail);
        CHECK(f->address == address && f->size == 8 && f->failed_at == failed_at);
        CHECK(f->site.va == pc && f->site.length == site.length && f->site.op == site.op);
    };
    constexpr u32 split = page + GuestMemory::page_size - 3;
    failure(split, GuestMemory::unmapped, split + 3);
    CHECK(m.ram.map_page(site, split + 3, GuestMemory::Rights::read_write) == Status::ok);
    CHECK(m.ram.store(site, split, Word{0x3ff0000000000001ull}) == Status::ok);
    success(m, esp, 1, pe); // read through the old, unaligned ESP before defining ESP
    constexpr std::array<u8, 7> prefix{};
    CHECK(m.ram.store_partial(site, split, prefix, 8) == Status::ok);
    failure(split, GuestMemory::uninitialized, split + 7);
    CHECK(m.ram.map_page(site, 0xfffff000u, GuestMemory::Rights::read) == Status::ok);
    define(m.regs, esp, 0xfffffff8u);
    success(m, 24, 0, 0);
    failure(0xfffffff9u, GuestMemory::wrap, Word{1} << 32);
    refused(m, [&](Step& s) { cvt::cvttsd2si_mem(m, s, pc, 0, Word{1} << 32); },
            Stop::memory, GuestMemory::wrap);
    constexpr std::array<u8, 9> bytes{0, 0, 0, 0, 0, 0, 0, 4, 0xc0}; // -2.5 at offset one
    CHECK(m.ram.map_page(site, 0x6000, GuestMemory::Rights::read, bytes, 1, 9) == Status::ok);
    failure(0x6002, GuestMemory::denied, 0x6002);
    define(m.regs, esp, 0x6001);
    m.mxcsr = reset | ie;
    success(m, 12, 0xfffffffe, pe);
}

void retirement() {
    Thread m;
    CHECK(m.ram.store(site, slot, Word{0x400c000000000000ull}) == Status::ok); // +3.5
    Step(m, tag.load_pc, 6).retire_import(tag);
    const auto replace = [&](Step& s) { m.convert(s, tag.reg_offset); };
    m.mxcsr = 0;
    refused(m, replace);
    m.mxcsr = reset;
    // A staged write to a read-only page forces the last possible refusal.
    // Step forwards the same-sized load; neither PE nor the tag kill may leak.
    CHECK(m.ram.map_page(site, 0x6000, GuestMemory::Rights::read) == Status::ok);
    refused(m, [&](Step& s) {
        s.store(0x6000, 8, 0x400c000000000000ull);
        cvt::cvttsd2si_mem(m, s, pc, tag.reg_offset, 0x6000);
    }, Stop::memory, GuestMemory::denied);
    success(m, 8, 3, pe);
    CHECK(Step(m, pc, site.length).holds_import(tag));
    m.mxcsr = reset;
    m.remaining = 1;
    success(m, tag.reg_offset, 3, pe);
    m.mxcsr = reset;
    refused(m, [&](Step& s) { m.convert(s, 4); }, Stop::exhausted);
    define(m.regs, esp, 0x9000);
    refused(m, replace, Stop::exhausted);
    const auto fault = m.ram.last_fault();
    CHECK(fault && fault->access == GuestMemory::Access::store && fault->address == 0x6000);
}
}  // namespace

int main() {
    boundaries();
    missing_evidence();
    memory();
    retirement();
}
