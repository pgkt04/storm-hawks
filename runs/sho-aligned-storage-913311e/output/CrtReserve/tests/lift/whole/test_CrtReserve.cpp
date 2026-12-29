// Invented metadata and RAM only. No local_call, generated owner or host input.
#include "crt_reserve.hpp"
#include <cstdio>
#include <cstdlib>

namespace {
using namespace whole;
using crt_reserve_detail::Rule;
using crt_reserve_detail::canonical;
using crt_reserve_detail::reserve;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "CrtReserve:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr u32 lo = 0x18000, hi = lo + GuestMemory::page_size, sp = lo + 0x300;
constexpr u32 pc = 0x7010, apc = 0x7050, n = 27, pending = 0xccaadcce;
constexpr Site plain{pc, 6, Site::whole_instruction}, aligned{apc, 6, Site::whole_instruction};
constexpr Rule permits[]{{pc, n, 0}, {apc, n, 16}};
static_assert(canonical(permits) && canonical({}));
constexpr bool malformed_tables_refused() {
    for (Rule bad : {Rule{0, n, 0}, {pc, n, 16}, {pc - 1, n, 0},
                     {apc, 0, 16}, {apc, n, 8}, {UINT32_MAX - 5, n, 0}}) {
        const Rule rows[]{permits[0], bad};
        if (canonical(rows)) return false;
    }
    return true;
}
static_assert(malformed_tables_refused());

void pointer(Client& m, u32 value) {
    for (unsigned i = 0; i < 4; ++i) m.regs.gpr[esp + i] = static_cast<u8>(value >> (8 * i));
}
u32 load(GuestMemory& ram, u32 address) {
    u32 value;
    CHECK(ram.load(plain, address, value) == Status::ok);
    return value;
}
void store(GuestMemory& ram, u32 address, u32 value) {
    CHECK(ram.store(plain, address, value) == Status::ok);
}

struct Fixture {
    Client m{{}, 0x7000, 0x8000, lo, hi, 73};
    Fixture() {
        m.stack = {lo, hi};
        pointer(m, sp);
        CHECK(m.ram.map_page(plain, lo, GuestMemory::Rights::read_write) == Status::ok);
        store(m.ram, sp - 4, pending);
        store(m.ram, sp, n);
        store(m.ram, sp + 4, 16);
    }
    // Each check compares against state *after* deliberately poisoning a field:
    // rejection must preserve that state, not silently repair it.
    void refuse(Frame& f, Service service, std::span<const Rule> rows = permits,
                std::optional<Stop> stop = {}, Status memory = Status::ok) {
        auto& ram = m.ram;
        const auto size = load(ram, sp), align = load(ram, sp + 4);
        const auto regs = m.regs;
        const auto budget = m.remaining, calls = m.policy.remaining();
        const auto depth = m.policy.depth();
        const bool has = f.has_result(), pair = f.has_high_result();
        const u32 first = has ? f.result() : 0, second = pair ? f.high_result() : 0;
        try { reserve(m, f, service, rows); std::abort(); }
        catch (const Blocked& b) { CHECK(!stop && b.site == f.site.va); }
        catch (const Fault& e) {
            CHECK(stop && e.reason == *stop && e.pc == f.site.va && e.memory == memory);
            if (*stop == Stop::bad_call) CHECK(e.call == CallStatus::stack_bounds);
        }
        CHECK(m.regs.gpr == regs.gpr && m.regs.gpr_known == regs.gpr_known && m.regs.flags == regs.flags);
        CHECK(m.remaining == budget && m.policy.remaining() == calls && m.policy.depth() == depth);
        CHECK(f.has_result() == has && (!has || f.result() == first));
        CHECK(f.has_high_result() == pair && (!pair || f.high_result() == second));
        CHECK(load(ram, sp - 4) == pending && load(ram, sp) == size && load(ram, sp + 4) == align);
        CHECK(GuestHeap::storage_remaining(ram, GuestHeap::base) == 0);
    }
};

void metadata_and_identity() {
    Fixture t;
    Frame c(t.m, t.m.environment, plain), a(t.m, t.m.environment, aligned);
    t.refuse(c, Service::c_allocate, {});
    t.refuse(c, Service::aligned_allocate);
    t.refuse(a, Service::c_allocate);
    for (auto other : {Service::allocate_new, Service::allocate_array, Service::release_new,
                       Service::release_array, Service::memory_set}) t.refuse(c, other);
    for (Site wrong : {Site{pc + 1, 6, Site::whole_instruction}, {pc, 5, Site::whole_instruction},
                       {pc, 6, 0}, {0, 6, Site::whole_instruction}, {UINT32_MAX - 4, 6, Site::whole_instruction}}) {
        Frame f(t.m, t.m.environment, wrong);
        t.refuse(f, Service::c_allocate);
    }
    for (u32 size : {0u, n - 1, n + 1, n | 0x80000000u}) {
        store(t.m.ram, sp, size);
        t.refuse(c, Service::c_allocate);
        t.refuse(a, Service::aligned_allocate);
    }
    store(t.m.ram, sp, n);
    for (u32 align : {0u, 8u, 32u, 0x10010u, 0x80000010u}) {
        store(t.m.ram, sp + 4, align);
        t.refuse(a, Service::aligned_allocate);
    }
    store(t.m.ram, sp + 4, 16);
    Fixture foreign;
    Frame wrong_ram(foreign.m, t.m.environment, plain), wrong_env(t.m, foreign.m.environment, plain);
    t.refuse(wrong_ram, Service::c_allocate);
    CHECK(!GuestHeap::storage_remaining(foreign.m.ram, GuestHeap::base));
    t.refuse(wrong_env, Service::c_allocate);
    a.set_result_pair(0xaabbccddu, 0xc001c0deu);
    t.refuse(a, Service::aligned_allocate);
    // An active walk object is not authority. No walk is begun or advanced.
    t.m.init.emplace(t.m.ram, t.m.stack);
    t.refuse(c, Service::c_allocate);
    t.m.init.reset();
    // No refusal above may consume even a retired origin or skip a page.
    reserve(t.m, c, Service::c_allocate, permits);
    CHECK(c.has_result() && c.result() == GuestHeap::base);
}

void cached_frame_is_not_authority() {
    Fixture t;
    Frame f(t.m, t.m.environment, plain);
    pointer(t.m, sp + 4);
    t.refuse(f, Service::c_allocate, permits, Stop::bad_call);
    pointer(t.m, sp);
    t.m.regs.gpr_known &= ~(u32{1} << (esp + 3));
    t.refuse(f, Service::c_allocate, permits, Stop::undefined_gpr);
    t.m.regs.gpr_known = UINT32_MAX;
    t.m.remaining = 0;
    t.refuse(f, Service::c_allocate, permits, Stop::exhausted);
}

void word_width_and_success() {
    // Last readable argument at the top of the stack: C must not probe a
    // second word. Aligned requires all four bytes of it, not just its low 16.
    for (bool two : {false, true}) {
        Client m{{}, 0x7000, 0x8000, lo, hi, 37};
        const u32 s = hi - (two ? 8u : 4u);
        m.stack = {lo, hi};
        pointer(m, s);
        CHECK(m.ram.map_page(plain, lo, GuestMemory::Rights::read_write) == Status::ok);
        store(m.ram, s - 4, pending);
        store(m.ram, s, n);
        if (two) store(m.ram, s + 4, 16);
        Frame f(m, m.environment, two ? aligned : plain);
        const auto saved = m.regs.gpr;
        reserve(m, f, two ? Service::aligned_allocate : Service::c_allocate, permits);
        CHECK(f.has_result() && !f.has_high_result() && f.result() == GuestHeap::base);
        CHECK(!two || !(f.result() % 16));
        CHECK(GuestHeap::storage_remaining(m.ram, f.result()) == n);
        u8 b = 0x5a;
        CHECK(m.ram.load(plain, f.result() + n - 1, b) == GuestMemory::uninitialized && b == 0x5a);
        CHECK(m.ram.store(plain, f.result() + n, b) == GuestMemory::denied);
        CHECK(load(m.ram, s - 4) == pending && load(m.ram, s) == n && (!two || load(m.ram, s + 4) == 16));
        CHECK(m.remaining == 37 && m.regs.gpr == saved && m.policy.depth() == 0);
        // A successfully published Frame cannot allocate twice.
        try { reserve(m, f, two ? Service::aligned_allocate : Service::c_allocate, permits); std::abort(); }
        catch (const Blocked& b2) { CHECK(b2.site == f.site.va); }
        CHECK(f.result() == GuestHeap::base && !GuestHeap::storage_remaining(m.ram, f.result() + GuestMemory::page_size));
    }
    Fixture t;
    Frame f(t.m, t.m.environment, aligned);
    // Withdraw only the highest byte of the alignment dword. Its low byte is
    // still 16; any truncated read would wrongly grant the reservation.
    constexpr std::array<u8, 3> prefix{16, 0, 0};
    CHECK(t.m.ram.store_partial(aligned, sp + 4, prefix, 4) == Status::ok);
    try { reserve(t.m, f, Service::aligned_allocate, permits); std::abort(); }
    catch (const Fault& e) { CHECK(e.reason == Stop::memory && e.memory == GuestMemory::uninitialized && e.pc == apc); }
    CHECK(!f.has_result() && load(t.m.ram, sp - 4) == pending && !GuestHeap::storage_remaining(t.m.ram, GuestHeap::base));
}

void return_slot_boundaries() {
    // One byte missing from the low/high declared extent, even though every
    // physical byte exists and policy would accept it.
    Fixture t;
    Frame a(t.m, t.m.environment, aligned);
    t.m.stack.begin = sp - 3;
    t.refuse(a, Service::aligned_allocate, permits, Stop::bad_call);
    t.m.stack = {lo, sp + 7};
    t.refuse(a, Service::aligned_allocate, permits, Stop::bad_call);
    t.m.stack = {lo, hi};
    pointer(t.m, sp + 1);
    store(t.m.ram, sp + 1, n);
    Frame unaligned(t.m, t.m.environment, plain);
    t.refuse(unaligned, Service::c_allocate, permits, Stop::bad_call);

    // Synthetic policy metadata only, not a guest call. The matching word 16
    // is actually the enclosing return; C can use S, aligned cannot use S+4.
    constexpr CallEdge edges[]{{0xb, 0x51, 0x10}};
    Client m{edges, 1, 0x8000, lo, hi, 41};
    m.stack = {lo, hi};
    const auto& e = edges[0];
    const auto entered = m.policy.call(CallKind::direct, e.site, e.target, e.resume, sp + 8);
    CHECK(entered.status == CallStatus::ok && entered.esp == sp + 4);
    CHECK(m.ram.map_page(plain, lo, GuestMemory::Rights::read_write) == Status::ok);
    store(m.ram, sp - 4, pending);
    store(m.ram, sp, n);
    store(m.ram, sp + 4, static_cast<u32>(e.resume));
    pointer(m, sp);
    Frame f(m, m.environment, aligned);
    try { reserve(m, f, Service::aligned_allocate, permits); std::abort(); }
    catch (const Fault& error) { CHECK(error.reason == Stop::bad_call && error.call == CallStatus::stack_bounds); }
    CHECK(!f.has_result() && m.policy.depth() == 1 && load(m.ram, sp + 4) == 16);
    Frame c(m, m.environment, plain);
    reserve(m, c, Service::c_allocate, permits);
    CHECK(c.result() == GuestHeap::base && load(m.ram, sp - 4) == pending && load(m.ram, sp + 4) == 16);

    // Argument and shadow checks pass; the pending return alone is read-only.
    Client ro{{}, 0x7000, 0x8000, lo, hi + GuestMemory::page_size, 39};
    ro.stack = {lo, hi + GuestMemory::page_size};
    CHECK(ro.ram.map_page(plain, lo, GuestMemory::Rights::read) == Status::ok);
    CHECK(ro.ram.map_page(plain, hi, GuestMemory::Rights::read_write) == Status::ok);
    pointer(ro, hi);
    store(ro.ram, hi, n);
    Frame no_return(ro, ro.environment, plain);
    try { reserve(ro, no_return, Service::c_allocate, permits); std::abort(); }
    catch (const Fault& error) { CHECK(error.reason == Stop::memory && error.memory == GuestMemory::denied); }
    const auto why = ro.ram.last_fault();
    CHECK(why && why->address == hi - 4 && why->size == 4 && why->access == GuestMemory::Access::store);
    CHECK(!no_return.has_result() && load(ro.ram, hi - 4) == 0 && !GuestHeap::storage_remaining(ro.ram, GuestHeap::base));
}

void heap_cannot_be_a_stack() {
    // Synthetically make a *live* heap block writable and satisfy the policy
    // ceiling there. Neither a writable pending return nor matching arguments
    // suffice: the configured thread stack must remain below the arena.
    constexpr u32 base = GuestHeap::base;
    Client m{{}, 0x7000, 0x8000, base, base + GuestMemory::page_size, 51};
    m.stack = {base, base + GuestMemory::page_size};
    u32 live;
    CHECK(GuestHeap::allocate(m.ram, plain, 12, live) == Status::ok && live == base);
    pointer(m, base + 4);
    store(m.ram, base, pending);
    store(m.ram, base + 4, n);
    store(m.ram, base + 8, 16);
    Frame f(m, m.environment, aligned);
    try { reserve(m, f, Service::aligned_allocate, permits); std::abort(); }
    catch (const Fault& e) { CHECK(e.pc == apc && e.reason == Stop::bad_call && e.call == CallStatus::stack_bounds); }
    CHECK(!f.has_result() && load(m.ram, base) == pending && load(m.ram, base + 4) == n && load(m.ram, base + 8) == 16);
    CHECK(GuestHeap::storage_remaining(m.ram, base) == 12 && !GuestHeap::storage_remaining(m.ram, base + GuestMemory::page_size));
}
} // namespace

int main() {
    metadata_and_identity();
    cached_frame_is_not_authority();
    word_width_and_success();
    return_slot_boundaries();
    heap_cannot_be_a_stack();
}
