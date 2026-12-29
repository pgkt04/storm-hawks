// Link the real local service dispatcher; no generated owner, image or host input.
#include "service.hpp"
#include "guest_heap.hpp"

#include <cstdio>
#include <cstdlib>

namespace whole { LocalInput sample_input() { std::abort(); } }

namespace {
using namespace whole;
using Rights = GuestMemory::Rights;
using Image = X87Unit::Image;
constexpr auto ok = Status::ok;
constexpr Site setup{0x2100, 1, Site::whole_instruction};
constexpr u32 pc = 0x2220, guard = 0xbadecafe;
constexpr u32 lo = 0x9000, split = lo + GuestMemory::page_size, hi = split + GuestMemory::page_size;
constexpr u32 sp = split - 8;
constexpr CallEdge edge[]{{0x1120, 0x2000, 0x1125}};
constexpr ImportDefinition tag{0x2000, 0x2108, 0x8000, 24};
constexpr Word input = 0xbff0000000000001ull; // next double below -1; low dword changes floor
constexpr Word unit = Word{1} << 63;
constexpr unsigned volatile_flags[]{512, 514, 516, 518, 519, 523};
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "FloatReceipt:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

struct Case {
    Service service;
    u8 length, bytes;
    u16 se;
    Word significand, stored;
};
constexpr Case cases[]{
    {Service::limits_max,     6, 0, 0x407e, 0xffffff0000000000ull, 0x7f7fffff},
    {Service::limits_epsilon, 6, 0, 0x3fe8, unit, 0x34000000},
    {Service::floor_value,    5, 8, 0xc000, unit, 0xc000000000000000ull},
    {Service::ceil_value,     6, 8, 0xbfff, unit, 0xbff0000000000000ull},
};

Image empty(unsigned top = 0) {
    Image a{};
    a.cw = 0x027f;
    a.sw = static_cast<u16>((top << 11) | 0x4721u); // masked IE and PE; old conditions all set
    a.known = FpStatus::conditions;
    a.fip = 0x21f0;
    // Invalid as live numbers: a tag, not plausible payload bytes, decides emptiness.
    for (unsigned i = 0; i < 8; ++i) a.physical[i].bytes[0] = static_cast<u8>(i + 1);
    return a;
}

void same_site(std::optional<Site> a, std::optional<Site> b) {
    CHECK(bool(a) == bool(b));
    if (a) CHECK(a->va == b->va && a->op == b->op && a->length == b->length);
}

struct Fixture : Client {
    explicit Fixture(u32 at = sp, u32 base = lo, u32 end = hi)
        : Client(edge, 0x1000, 0x3000, base, end, 32) {
        stack = {base, end};
        regs.gpr.fill(0xa5);
        Step seed(*this, tag.load_pc, 6);
        seed.put(esp, 4, at);
        seed.invalidate_gpr32<20>();
        for (auto off : volatile_flags) seed.set_flag(off, 1);
        seed.set_flag(522, 0); // DF is not a result flag
        seed.retire_import(tag);
        for (auto& x : xmm) x = {{11, 22, 33, 44}, xmm_all_lanes};
        mxcsr = 0x1fa0;
        CHECK(x87.restore(empty()) == ok);
    }
    void page(u32 base = lo, Rights rights = Rights::read_write) {
        CHECK(ram.map_page(setup, base, rights) == ok);
    }
    template<GuestMemoryWord T> void put(u32 address, T value) {
        CHECK(ram.store(setup, address, value) == ok);
    }
    template<GuestMemoryWord T = u32> T get(u32 address) {
        T value;
        CHECK(ram.load(setup, address, value) == ok);
        return value;
    }
    void seed_stack() {
        page();
        put(sp - 4, guard);
        put(sp, input);
    }
    void intact() {
        CHECK(get(sp - 4) == guard && get<Word>(sp) == input);
    }

    // With no Stop, expect a service rejection, not some unrelated memory fault.
    void refuse(Service s, std::optional<Stop> stop = {}, Status detail = ok, u32 site = pc) {
        const auto r = regs;
        const auto simd = xmm;
        const auto control = mxcsr;
        const auto before = x87.snapshot();
        const auto initialized = x87.initialized();
        const auto last = x87.last_fault_site(), fip = x87.fip_site();
        const auto steps = remaining, calls = policy.remaining();
        const auto depth = policy.depth();
        try { local_call(*this, site, s); CHECK(false); }
        catch (const Blocked& b) { CHECK(!stop && b.site == site); }
        catch (const Fault& f) {
            CHECK(stop && f.reason == *stop && f.pc == site);
            if (*stop == Stop::bad_call) CHECK(f.call == CallStatus::stack_bounds);
            if (*stop == Stop::memory) CHECK(f.memory == detail);
        }
        CHECK(steps == remaining && calls == policy.remaining() && depth == policy.depth());
        CHECK(r.gpr == regs.gpr && r.gpr_known == regs.gpr_known && r.flags == regs.flags);
        for (unsigned i = flags_base; i < flags_end; ++i) CHECK(r.known.defined(i) == regs.known.defined(i));
        CHECK(opaque_owner() == tag.owner && (!remaining || Step(*this, setup.va, 1).holds_import(tag)));
        for (unsigned i = 0; i < xmm_count; ++i)
            CHECK(xmm[i].known == simd[i].known && xmm[i].lanes == simd[i].lanes);
        CHECK(mxcsr == control && x87.initialized() == initialized);
        const auto after = x87.snapshot();
        CHECK(after.cw == before.cw && after.sw == before.sw && after.known == before.known);
        CHECK(after.fip == before.fip && after.occupied == before.occupied);
        for (unsigned i = 0; i < 8; ++i) CHECK(after.physical[i].bytes == before.physical[i].bytes);
        same_site(last, x87.last_fault_site());
        same_site(fip, x87.fip_site());
    }
};

void publication(const Case& c) {
    for (unsigned top = 0; top < 8; ++top) {
        const u32 p = split - c.bytes;
        Fixture m(p, lo, split); // exactly the declared frame; next byte not mapped
        m.page();
        m.put(p - 8, ~guard);
        m.put(p - 4, guard);
        if (c.bytes) m.put(p, input);
        auto a = empty(top);
        if (top & 1) a.cw = 0x037f;
        CHECK(m.x87.restore(a) == ok);
        const auto regs = m.regs;
        const auto steps = m.remaining, calls = m.policy.remaining();
        local_call(m, pc, c.service);
        CHECK(m.remaining == steps - 1 && m.policy.remaining() == calls && !m.policy.depth());
        CHECK(m.get(p - 8) == ~guard && m.get(p - 4) == pc + c.length);
        if (c.bytes) CHECK(m.get<Word>(p) == input);
        const Step seen(m, setup.va, 1);
        CHECK(seen.reg(esp, 4) == p && seen.holds_import(tag));
        CHECK(m.regs.gpr_known == (regs.gpr_known & ~u32{0xfff}));
        for (unsigned i = 12; i < 32; ++i) CHECK(m.regs.gpr[i] == regs.gpr[i]);
        for (auto off : volatile_flags) CHECK(!m.regs.known.defined(off));
        CHECK(seen.flag(522) == 0 && m.mxcsr == 0x1fa0);
        for (const auto& x : m.xmm) CHECK(!x.known);

        const auto out = m.x87.snapshot();
        const unsigned lane = (top + 7) % 8;
        CHECK(m.x87.initialized() && out.occupied == (1u << lane));
        CHECK(out.cw == a.cw && (out.sw & 0x3800u) == (lane << 11) && (out.sw & 0x80ffu) == (a.sw & 0x80ffu));
        CHECK(!out.known && !out.fip && !m.x87.fip_site());
        for (unsigned i = 0; i < 8; ++i) if (i != lane) CHECK(out.physical[i].bytes == a.physical[i].bytes);
        const auto& bits = out.physical[lane].bytes;
        for (unsigned i = 0; i < 8; ++i) CHECK(bits[i] == u8(c.significand >> (8 * i)));
        CHECK(bits[8] == u8(c.se) && bits[9] == u8(c.se >> 8));

        // Consume ST0 through a synthetic host store, including caller reuse of
        // the original argument slot. The return address must not move with it.
        auto host = m.x87.with_memory(m.ram);
        if (c.bytes) {
            CHECK(host.fstp_m64({0x2310, 3}, 1, 2, 3, p) == ok);
            CHECK(m.get<Word>(p) == c.stored);
        } else {
            CHECK(host.fstp_m32({0x2310, 3}, 1, 2, 3, p - 8) == ok);
            CHECK(m.get(p - 8) == c.stored);
        }
        const auto popped = m.x87.snapshot();
        CHECK(!popped.occupied && ((popped.sw >> 11) & 7u) == top && m.get(p - 4) == pc + c.length);
        CHECK(popped.fip == 0x2310);
    }
}

void refusal(const Case& c) {
    Fixture m;
    m.seed_stack();
    m.x87 = X87Unit{};
    m.refuse(c.service, Stop::unsupported);
    for (unsigned i = 0; i < 8; ++i) {
        auto a = empty(3);
        a.occupied = u8(1u << i); // including a non-TOP lane not touched by a push
        a.physical[i] = {};
        CHECK(m.x87.restore(a) == ok);
        m.refuse(c.service, Stop::unsupported);
    }
    for (unsigned bit = 0; bit < 6; ++bit) {
        auto a = empty();
        a.cw = u16(a.cw & ~(1u << bit));
        a.sw = 0x4720; // unmasked but not pending, except PE below
        if (bit == 5) a.sw |= 0x8080;
        CHECK(m.x87.restore(a) == ok);
        m.refuse(c.service, Stop::unsupported);
    }
    auto a = empty();
    a.cw |= 0x0800; // stale non-nearest control with all traps masked
    CHECK(m.x87.restore(a) == ok);
    m.refuse(c.service, Stop::unsupported);
    CHECK(m.x87.restore(empty()) == ok);
    m.mxcsr.reset();
    m.refuse(c.service);
    for (u32 bad : {0x1fe0u, 0x9fa0u, 0x3fa0u, 0x1f20u}) {
        m.mxcsr = bad;
        m.refuse(c.service);
    }
    m.mxcsr = 0x1fa0;
    m.refuse(c.service, {}, ok, 0);
    m.refuse(c.service, {}, ok, UINT32_MAX - c.length + 1);
    m.intact();
    m.regs.gpr_known &= ~(1u << (esp + 3));
    m.refuse(c.service, Stop::undefined_gpr);
    m.intact();
    m.regs.gpr_known |= 1u << (esp + 3);
    m.remaining = 1;
    local_call(m, pc, c.service);
    CHECK(!m.remaining && m.get(sp - 4) == pc + c.length);
    m.refuse(c.service, Stop::exhausted, ok, pc + 16);
    CHECK(m.get(sp - 4) == pc + c.length && m.get<Word>(sp) == input);

    for (u32 bad : {0u, lo + 3, hi + 4, UINT32_MAX - 3}) {
        Fixture outside(bad);
        outside.refuse(c.service, Stop::bad_call);
    }
    Fixture read_only;
    read_only.page(lo, Rights::read);
    read_only.refuse(c.service, Stop::memory, GuestMemory::denied);
    const auto f = read_only.ram.last_fault();
    CHECK(f && f->address == sp - 4 && f->access == GuestMemory::Access::store && f->site.length == c.length);
}

void bounds_and_holds(const Case& c) {
    Fixture m;
    m.seed_stack();
    m.stack = {};
    m.refuse(c.service, Stop::bad_call);
    m.stack = {sp - 3, hi}; // one byte short on the pending write
    m.refuse(c.service, Stop::bad_call);
    m.stack = {lo, sp + c.bytes - 1};
    m.refuse(c.service, Stop::bad_call);
    m.stack = {lo, hi};
    m.init.emplace(m.ram, m.stack);
    m.refuse(c.service);
    CHECK(m.init.has_value());
    m.init.reset();
    m.page(split);
    const auto parent = m.policy.call(CallKind::direct, edge->site, edge->target, edge->resume, split + 4);
    CHECK(parent.status == CallStatus::ok && parent.esp == split);
    m.put(split, u32(edge->resume));
    m.init_frame = m.policy.hold_return();
    CHECK(m.policy.balanced_hold(m.init_frame) && m.policy.fits_service(sp, c.bytes));
    m.refuse(c.service);
    CHECK(m.policy.balanced_hold(m.init_frame) && m.get(split) == edge->resume);
    m.intact();

    Fixture unaligned(sp - 1);
    unaligned.page();
    unaligned.put(sp - 5, guard);
    unaligned.put(sp - 1, input);
    unaligned.refuse(c.service, Stop::bad_call);
    CHECK(unaligned.get(sp - 5) == guard && unaligned.get<Word>(sp - 1) == input);
}

void operands(const Case& c) {
    Fixture m;
    m.seed_stack();
    auto a = empty();
    a.sw &= u16(~0x20u);
    CHECK(m.x87.restore(a) == ok);
    m.refuse(c.service); // x87 PE missing
    m.intact();
    CHECK(m.x87.restore(empty()) == ok);
    m.mxcsr = 0x1f80;
    m.refuse(c.service); // SIMD PE missing
    m.intact();
    m.mxcsr = 0x1fa0;
    for (Word bad : {1ull, 0x7ff0000000000000ull, 0xfff8000000000001ull}) {
        m.put(sp, bad);
        m.refuse(c.service);
        CHECK(m.get(sp - 4) == guard && m.get<Word>(sp) == bad);
    }
    for (unsigned i = 0; i < 8; ++i) {
        m.put(sp, input);
        CHECK(m.ram.store_partial(setup, sp + i, {}, 1) == ok);
        m.refuse(c.service, Stop::memory, GuestMemory::uninitialized);
        const auto f = m.ram.last_fault();
        CHECK(f && f->address == sp && f->size == 8 && f->failed_at == sp + i && f->site.length == c.length);
        CHECK(m.get(sp - 4) == guard);
    }
    // A real parent slot occupies the high half of an otherwise readable qword.
    const auto held = m.policy.call(CallKind::direct, edge->site, edge->target, edge->resume, split);
    CHECK(held.status == CallStatus::ok && held.esp == sp + 4);
    m.put(sp, u32(input));
    m.put(sp + 4, u32(edge->resume));
    m.refuse(c.service, Stop::bad_call);
    CHECK(m.get(sp - 4) == guard && m.get(sp) == u32(input) && m.get(sp + 4) == edge->resume);
    CHECK(m.policy.direct_frame(edge->site, edge->target, edge->resume, sp + 4));

    Fixture short_read(split - 4);
    short_read.page();
    short_read.put(split - 8, guard);
    short_read.put(split - 4, u32(input));
    short_read.refuse(c.service, Stop::memory, GuestMemory::unmapped);
    CHECK(short_read.get(split - 8) == guard && short_read.get(split - 4) == u32(input));

    // The same bytes can straddle pages but never unrelated storage origins.
    constexpr u32 base = GuestHeap::base, p = base + GuestMemory::page_size - 4;
    for (bool separate : {false, true}) {
        Fixture b(p, base, base + 2 * GuestMemory::page_size);
        u32 origin;
        CHECK(GuestHeap::allocate(b.ram, setup, (separate ? 1u : 2u) * GuestMemory::page_size, origin) == ok);
        CHECK(origin == base);
        if (separate) {
            CHECK(GuestHeap::allocate(b.ram, setup, GuestMemory::page_size, origin) == ok);
            CHECK(origin == p + 4);
        }
        b.put(p - 4, guard);
        b.put(p, u32(input));
        b.put(p + 4, u32(input >> 32));
        if (separate) {
            b.refuse(c.service, Stop::memory, GuestMemory::denied);
            CHECK(b.get(p - 4) == guard);
        } else {
            local_call(b, pc, c.service);
            CHECK(b.get(p - 4) == pc + c.length);
        }
        CHECK(b.get(p) == u32(input) && b.get(p + 4) == u32(input >> 32));
    }
}
} // namespace

int main() {
    for (const auto& c : cases) {
        publication(c);
        refusal(c);
        bounds_and_holds(c);
        if (c.bytes) operands(c);
    }
}
