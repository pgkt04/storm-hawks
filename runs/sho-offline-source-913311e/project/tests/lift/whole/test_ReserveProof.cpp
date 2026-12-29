// The checked-in rules supply boundary labels and literal shapes only. No image,
// generated owner, imported code or host input participates in this fixture.
#include "crt_reserve.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <optional>

namespace whole {
LocalInput sample_input() { std::abort(); }
}

namespace {
using namespace whole;
using crt_reserve_detail::Rule;
constexpr u32 page = GuestMemory::page_size, low = 0x40000, sp = low + page, high = sp + page;
constexpr u32 base = GuestHeap::base, sentinel = 0xabaddeedu;
constexpr Site setup{0x1010, 1, Site::whole_instruction};
constexpr CallEdge edges[]{{0x1100, 0x1200, 0x1105}};
constexpr const auto& edge = edges[0];
constexpr unsigned arithmetic[]{512, 514, 516, 518, 519, 523};

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "ReserveProof:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

struct Fixture : Client {
    const Service kind;
    const u32 outer;

    explicit Fixture(const Rule& r, u32 room = 8, bool writable = true)
        : Client(edges, 0x1000, 0x2000, low, high, 20),
          kind(r.alignment ? Service::aligned_allocate : Service::c_allocate), outer(sp + room) {
        stack = {low, high};
        using Rights = GuestMemory::Rights;
        CHECK(ram.map_page(setup, low, writable ? Rights::read_write : Rights::read) == Status::ok);
        CHECK(ram.map_page(setup, sp, Rights::read_write) == Status::ok);
        CHECK(policy.call(CallKind::direct, edge.site, edge.target, edge.resume, outer + 4).status == CallStatus::ok);
        if (writable) put(sp - 4, sentinel);
        put(sp, r.bytes);
        if (room == 8) put(sp + 4, 16);
        put(outer, u32(edge.resume));

        Step seed(*this, setup.va, 1);
        for (unsigned i = 0; i < 32; i += 4) seed.put(i, 4, 0xa5a50000u + i);
        seed.invalidate_gpr32<0>();
        seed.put(0, 2, 0x3333); // stale high EAX must be replaced, not retained
        seed.put(esp, 4, sp);
        for (auto flag : arithmetic) seed.set_flag(flag, 1);
        seed.set_flag(0x20a, 0);
        seed.retire();
        xmm[3] = {{1, 2, 3, 4}, xmm_all_lanes};
        X87Unit::Image image{};
        image.cw = 0x37f;
        image.known = FpStatus::conditions;
        CHECK(x87.restore(image) == Status::ok);
    }

    Status retire(u32 ptr) {
        return kind == Service::aligned_allocate ? GuestHeap::release_aligned(ram, setup, ptr)
                                                 : GuestHeap::release(ram, setup, ptr);
    }
    void put(u32 address, u32 value) { CHECK(ram.store(setup, address, value) == Status::ok); }
    u32 word(u32 address) {
        u32 value;
        CHECK(ram.load(setup, address, value) == Status::ok);
        return value;
    }
    void check_outer(Word calls) {
        CHECK(policy.depth() == 1 && policy.remaining() == calls && word(outer) == edge.resume);
        CHECK(policy.direct_frame(edge.site, edge.target, edge.resume, outer));
    }

    // A refusal must not publish even the already-staged return word. Preserve
    // definition masks, not just raw values which may still look plausible.
    void refuse(u32 pc, Service service, std::optional<Stop> why = {}, Status status = Status::ok) {
        const auto before = regs;
        const auto left = remaining, calls = policy.remaining();
        const auto old_xmm = xmm[3];
        const auto conditions = x87.snapshot().known;
        const auto pending = word(sp - 4), live = GuestHeap::storage_remaining(ram, base);
        try { local_call(*this, pc, service); std::abort(); }
        catch (const Blocked& b) { CHECK(!why && b.site == pc); }
        catch (const Fault& f) {
            CHECK(why && f.reason == *why && f.pc == pc && f.memory == status);
            CHECK(f.call == (*why == Stop::bad_call ? CallStatus::stack_bounds : CallStatus::unknown));
            if (*why == Stop::memory) {
                const auto fault = ram.last_fault();
                CHECK(fault && fault->status == status && fault->site.va == pc && fault->site.length == 6);
                CHECK(fault->site.op == Site::whole_instruction);
            }
        }
        CHECK(remaining == left && word(sp - 4) == pending && GuestHeap::storage_remaining(ram, base) == live);
        CHECK(regs.gpr == before.gpr && regs.gpr_known == before.gpr_known && regs.flags == before.flags);
        for (unsigned i = flags_base; i < flags_end; ++i) CHECK(regs.known.defined(i) == before.known.defined(i));
        CHECK(xmm[3].known == old_xmm.known && xmm[3].lanes == old_xmm.lanes && x87.snapshot().known == conditions);
        check_outer(calls);
    }
};

void retirement(const Rule& r) {
    Fixture f(r, r.alignment ? 8 : 4); // no spare word below the protected return
    const auto saved = f.regs.gpr;
    const auto calls = f.policy.remaining(), left = f.remaining;
    local_call(f, r.pc, f.kind);
    CHECK(f.remaining == left - 1 && f.word(sp - 4) == r.pc + 6 && f.word(sp) == r.bytes);
    CHECK(!r.alignment || f.word(sp + 4) == 16);
    f.check_outer(calls);
    const Step seen(f, setup.va, 1);
    const auto ptr = u32(seen.reg(0, 4));
    CHECK(ptr == base && (!r.alignment || ptr % 16 == 0) && seen.reg(esp, 4) == sp);
    CHECK(std::equal(saved.begin() + 12, saved.end(), f.regs.gpr.begin() + 12));
    CHECK(f.regs.gpr_known == (UINT32_MAX & ~0xff0u));
    for (auto flag : arithmetic) CHECK(!f.regs.known.defined(flag));
    CHECK(seen.flag(0x20a) == 0 && !f.xmm[3].known && !f.x87.snapshot().known);
    CHECK(GuestHeap::storage_remaining(f.ram, ptr) == r.bytes && !GuestHeap::live_scalar_size(f.ram, ptr));
    u8 value = 0x7d;
    CHECK(f.ram.load(setup, ptr + r.bytes - 1, value) == GuestMemory::uninitialized && value == 0x7d);
    CHECK(f.ram.store(setup, ptr + r.bytes, value) == (r.bytes % page ? GuestMemory::denied : GuestMemory::unmapped));
    CHECK(f.ram.store(setup, ptr, value) == Status::ok);
    CHECK(GuestHeap::release_new_storage(f.ram, setup, ptr) == (r.alignment ? GuestHeap::aligned_c_origin : GuestHeap::c_origin));

    // A subsequent refusal must not free or replace the previous live origin.
    f.put(sp - 4, sentinel);
    f.put(sp, 0);
    f.refuse(r.pc, f.kind);
    value = 0;
    CHECK(f.ram.load(setup, ptr, value) == Status::ok && value == 0x7d);
    CHECK(f.retire(ptr) == Status::ok && !GuestHeap::storage_remaining(f.ram, ptr));
    CHECK(f.ram.load(setup, ptr, value) == GuestMemory::unmapped);

    // Exactly one retirement left: even a fully defunct volatile register set
    // is not an input. The old origin stays retired on this same RAM snapshot.
    f.put(sp, r.bytes);
    f.regs.gpr_known &= ~0xfffu;
    f.remaining = 1;
    local_call(f, r.pc, f.kind);
    CHECK(!f.remaining && f.word(sp - 4) == r.pc + 6 && (f.regs.gpr_known & 0xfffu) == 0xfu);
    const u32 next = ptr + ((r.bytes + page - 1) / page) * page;
    CHECK(!GuestHeap::storage_remaining(f.ram, ptr) && GuestHeap::storage_remaining(f.ram, next) == r.bytes);
    CHECK(f.retire(ptr) == GuestHeap::retired_origin);
    f.put(sp - 4, sentinel);
    f.refuse(r.pc, f.kind, Stop::exhausted);
    CHECK(GuestHeap::storage_remaining(f.ram, next) == r.bytes);
}

void malformed(const Rule& r) {
    Fixture f(r);
    f.refuse(r.pc + 1, f.kind);
    f.refuse(r.pc, r.alignment ? Service::c_allocate : Service::aligned_allocate);
    for (u32 n : {0u, r.bytes + 1, r.bytes ^ 0x80000000u}) {
        f.put(sp, n);
        f.refuse(r.pc, f.kind);
        CHECK(f.word(sp) == n);
    }
    f.put(sp, r.bytes);
    if (r.alignment) {
        for (u32 a : {0u, 8u, 32u, 0x10010u, 0x80000010u}) {
            f.put(sp + 4, a);
            f.refuse(r.pc, f.kind);
            CHECK(f.word(sp + 4) == a);
        }
        f.put(sp + 4, 16);
    }
    for (u32 where : {sp, sp + 4}) {
        const auto n = f.word(where);
        const auto bytes = std::bit_cast<std::array<u8, 4>>(n);
        CHECK(f.ram.store_partial(setup, where, std::span{bytes}.first<3>(), 4) == Status::ok);
        f.refuse(r.pc, f.kind, Stop::memory, GuestMemory::uninitialized);
        const auto failure = f.ram.last_fault();
        CHECK(failure && failure->access == GuestMemory::Access::load && failure->failed_at == where + 3);
        CHECK(failure->address == where && failure->size == 4);
        f.put(where, n);
        if (!r.alignment) break;
    }
    // Rejections above may not have advanced the arena frontier, either.
    local_call(f, r.pc, f.kind);
    CHECK(Step(f, setup.va, 1).reg(0, 4) == base);
}

void stack_guards(const Rule& r) {
    Fixture f(r, r.alignment ? 8 : 4);
    for (u32 wrong : {sp - 1, sp + 4, low, UINT32_MAX - 3}) {
        Step change(f, setup.va, 1);
        change.put(esp, 4, wrong);
        change.retire();
        f.refuse(r.pc, f.kind, Stop::bad_call);
        CHECK(f.word(sp) == r.bytes);
    }
    Step partial(f, setup.va, 1);
    partial.put(esp, 4, sp); // stale backing still forms a valid pointer
    partial.invalidate_gpr32<esp>();
    partial.put(esp, 3, sp);
    partial.retire();
    f.refuse(r.pc, f.kind, Stop::undefined_gpr);

    Fixture ro(r, 8, false);
    ro.refuse(r.pc, ro.kind, Stop::memory, GuestMemory::denied);
    const auto failure = ro.ram.last_fault();
    CHECK(failure && failure->access == GuestMemory::Access::store && failure->address == sp - 4 && failure->size == 4);
}

void capacity(const Rule& r) {
    Fixture f(r);
    CHECK(f.ram.reserve_page(setup, base) == Status::ok);
    f.refuse(r.pc, f.kind, Stop::memory, GuestMemory::alias);
    const auto conflict = f.ram.last_fault();
    CHECK(conflict && conflict->access == GuestMemory::Access::heap && conflict->failed_at == base);
    CHECK(conflict->address == base && conflict->size == r.bytes);

    // Retiring the exact arena is not permission to recycle its addresses.
    Fixture full(r);
    u32 old;
    CHECK(GuestHeap::allocate(full.ram, setup, GuestHeap::arena_bytes, old) == Status::ok);
    CHECK(GuestHeap::release(full.ram, setup, old) == Status::ok);
    full.refuse(r.pc, full.kind, Stop::memory, GuestHeap::exhausted);
    const auto fault = full.ram.last_fault();
    CHECK(fault && fault->access == GuestMemory::Access::heap && fault->size == r.bytes);
    CHECK(fault->address == base + GuestHeap::arena_bytes && fault->failed_at == fault->address);
    CHECK(GuestHeap::release(full.ram, setup, old) == GuestHeap::retired_origin);
}
} // namespace

int main() {
    const std::span<const Rule> grants = crt_reserve_detail::rules;
    CHECK(!grants.empty());
    for (u32 alignment : {0u, 16u}) {
        const auto row = std::find_if(grants.begin(), grants.end(),
            [alignment](const Rule& r) { return r.alignment == alignment; });
        if (row == grants.end()) continue;
        retirement(*row);
        malformed(*row);
        stack_guards(*row);
        capacity(*row);
    }
}
