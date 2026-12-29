// Real fused service boundary, synthetic Client and stack. Only the permit
// labels are real; no generated owners, loader, sampler or dispatch are linked.
#include "service.hpp"
#include "mutex_sites.hpp"
#include "semaphore_sites.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <optional>
#include <utility>

namespace whole {
LocalInput sample_input() { std::abort(); }
}

namespace {
using namespace whole;
using Rights = GuestMemory::Rights;
constexpr auto rw = Rights::read_write;
constexpr u32 page = GuestMemory::page_size, seam = 0x39000, thread = 97, mark = 0xdeb1cafe;
constexpr Site seed{0x1410, 5, Site::whole_instruction};
constexpr CallEdge caller{0x1500, 0x1700, 0x1505};
constexpr auto sem = semaphore_guest::rules[0], other = semaphore_guest::rules[1];
constexpr auto mutex = mutex_guest::rules[std::size(mutex_guest::rules) - 1];
constexpr auto semaphore_call = Service::semaphore_create, mutex_call = Service::mutex_create;
constexpr u32 base(u32 address) { return address - address % page; }
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "FrameCheck:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

struct Probe : Client {
    u32 sp = seam;
    explicit Probe(Rights below = rw)
        : Client({&caller, 1}, 0x1000, 0x2000, seam - page, seam + page, 32) {
        stack = {seam - page, seam + page};
        CHECK(ram.map_page(seed, seam - page, below) == Status::ok);
        CHECK(ram.map_page(seed, seam, rw) == Status::ok);
        CHECK(ram.map_page(seed, base(sem.cell), rw) == Status::ok);
        if (base(other.cell) != base(sem.cell))
            CHECK(ram.map_page(seed, base(other.cell), rw) == Status::ok);
        if (base(mutex.cell) != base(sem.cell) && base(mutex.cell) != base(other.cell))
            CHECK(ram.map_page(seed, base(mutex.cell), rw) == Status::ok);
        mutexes.emplace(ram);
        CHECK(mutexes->ready(ram));
        environment.input = {1, 2, 3, 4, 5, thread};
        regs.gpr.fill(0x6d);
        regs.gpr_known &= ~0xfu; // prior EAX is not an input
        regs.known.define(512); // CF
        regs.known.define(522); // DF
        xmm[1].known = xmm_all_lanes;
        xmm[1].lanes.fill(mark);
        prepare(semaphore_call);
    }
    u32 raw(unsigned offset) const {
        u32 value;
        std::memcpy(&value, regs.gpr.data() + offset, sizeof(value));
        return value;
    }
    u32 word(u32 at) {
        u32 value{};
        CHECK(ram.load(seed, at, value) == Status::ok);
        return value;
    }
    void put(u32 at, u32 value) { CHECK(ram.store(seed, at, value) == Status::ok); }
    void prepare(Service service) {
        std::memcpy(regs.gpr.data() + esp, &sp, sizeof(sp));
        put(sp, 0); put(sp + 4, 0);
        put(sp + 8, service == semaphore_call ? 0x7fff : 0);
        put(sp + 12, service == semaphore_call ? 0 : mark);
        put(sp + 16, ~mark);
    }
    auto frame() {
        // Include the pending return, both guards and undefined argument bytes.
        std::array<std::pair<Status, u8>, 28> bytes{};
        for (u32 i = 0; i < bytes.size(); ++i)
            bytes[i].first = ram.load(seed, sp - 8 + i, bytes[i].second);
        return bytes;
    }
    auto cells() {
        const auto state = [&](u32 at) { return std::pair{word(at), ram.can_watch_word(at)}; };
        return std::array{state(sem.cell), state(other.cell), state(mutex.cell)};
    }
    void refuse(u32 pc, Service service, std::optional<Stop> fault = {}, Status status = Status::ok) {
        const auto before = regs;
        const auto bytes = frame();
        const auto data = cells();
        const auto lane = xmm[1];
        const auto budget = remaining, shadow = policy.remaining();
        const auto depth = policy.depth();
        const auto tid = environment.input.thread_id;
        try { local_call(*this, pc, service); CHECK(false); }
        catch (const Blocked& b) { CHECK(!fault && b.site == pc); }
        catch (const Fault& f) {
            CHECK(fault == f.reason && f.pc == pc && f.memory == status);
            if (f.reason == Stop::bad_call) CHECK(f.call == CallStatus::stack_bounds);
        }
        CHECK(frame() == bytes && cells() == data);
        CHECK(regs.gpr == before.gpr && regs.gpr_known == before.gpr_known && regs.flags == before.flags);
        for (unsigned i = flags_base; i < flags_end; ++i) CHECK(regs.known.defined(i) == before.known.defined(i));
        CHECK(xmm[1].known == lane.known && xmm[1].lanes == lane.lanes);
        CHECK(remaining == budget && policy.remaining() == shadow && policy.depth() == depth);
        CHECK(environment.input.thread_id == tid);
    }
    u32 issue(u32 pc, Service service, u32 cell) {
        const auto bytes = frame();
        const auto before = regs;
        const auto budget = remaining, shadow = policy.remaining();
        const auto depth = policy.depth();
        CHECK(ram.can_watch_word(cell) && !word(cell));
        local_call(*this, pc, service);
        CHECK(raw(esp) == sp + (service == semaphore_call ? 16 : 12));
        CHECK(word(sp - 4) == pc + 6);
        const auto after = frame();
        for (unsigned i = 0; i < bytes.size(); ++i) if (i < 4 || i >= 8) CHECK(after[i] == bytes[i]);
        CHECK(remaining == budget - 1 && policy.remaining() == shadow && policy.depth() == depth);
        CHECK(regs.gpr_known == ((before.gpr_known & ~0xfffu) | 0xfu));
        for (unsigned i = 12; i < regs.gpr.size(); ++i)
            if (i < esp || i >= esp + 4) CHECK(regs.gpr[i] == before.gpr[i]);
        CHECK(!regs.known.defined(512) && regs.known.defined(522) && !xmm[1].known);
        CHECK(environment.input.thread_id == thread && !ram.can_watch_word(cell) && !word(cell));
        const auto result = raw(0);
        CHECK(result > GuestMemory::mutex_band_begin && result < GuestMemory::mutex_band_end && !(result % 4));
        return result;
    }
};

// Artificial watches distinguish untouched operands from equal-value rewrites.
// Only the pending return may lose its original store provenance at retirement.
u32 exact_frame(Service service, u32 pc, u32 cell, u32 extent) {
    Probe p;
    const u32 slot = p.sp + extent;
    CHECK(p.policy.call(CallKind::direct, caller.site, caller.target, caller.resume, slot + 4).status == CallStatus::ok);
    if (service == mutex_call) {
        p.refuse(sem.pc, semaphore_call, Stop::bad_call); // fourth word overlaps the protected slot
        p.prepare(mutex_call);
    }
    p.put(slot, u32(caller.resume));
    p.put(p.sp - 4, mark);
    for (u32 at = p.sp - 8; at <= p.sp + 16; at += 4) {
        CHECK(p.ram.can_watch_word(at));
        p.ram.watch_word(at, seed.va, p.word(at));
        p.put(at, p.word(at));
    }
    p.refuse(pc + 1, service);
    p.refuse(service == semaphore_call ? mutex.pc : sem.pc, service);
    CHECK(p.ram.witnessed_word(p.sp - 4, seed.va, mark));
    const auto result = p.issue(pc, service, cell);
    for (u32 at = p.sp - 8; at <= p.sp + 16; at += 4)
        if (at != p.sp - 4) CHECK(p.ram.witnessed_word(at, seed.va, p.word(at)));
    CHECK(!p.ram.witnessed_word(p.sp - 4, seed.va, mark));
    CHECK(p.policy.direct_frame(caller.site, caller.target, caller.resume, slot));
    return result;
}

void preflight(u32 first) {
    {
        Probe p(Rights::read);
        p.refuse(sem.pc, semaphore_call, Stop::memory, GuestMemory::denied);
        const auto f = p.ram.last_fault();
        CHECK(f && f->access == GuestMemory::Access::store && f->address == p.sp - 4 && f->size == 4);
        p.sp += 32;
        p.prepare(semaphore_call);
        CHECK(p.issue(sem.pc, semaphore_call, sem.cell) == first);
    }
    Probe p;
    p.environment.input.thread_id = 0;
    p.refuse(sem.pc, semaphore_call);
    p.environment.input.thread_id = thread + 1;
    for (u32 i = 3; i < 16; i += 4) {
        CHECK(p.ram.store_partial(seed, p.sp + i, {}, 1) == Status::ok);
        p.refuse(sem.pc, semaphore_call, Stop::memory, GuestMemory::uninitialized);
        CHECK(p.ram.store(seed, p.sp + i, u8{}) == Status::ok);
    }
    for (const u32 count : {0u, 0x7ffeu, 0x8000u, 0xffff7fffu}) {
        p.put(p.sp + 8, count);
        p.refuse(sem.pc, semaphore_call);
    }
    p.prepare(semaphore_call);
    p.put(sem.cell, mark);
    p.refuse(sem.pc, semaphore_call);
    p.put(sem.cell, 0);
    p.environment.input.thread_id = thread;
    CHECK(p.issue(sem.pc, semaphore_call, sem.cell) == first); // refusals did not bind or spend
}

void provenance() {
    Probe p;
    const auto a = p.issue(sem.pc, semaphore_call, sem.cell);
    const auto seen = [&] { return p.mutexes->witnessed_semaphore(p.ram, thread, sem.pc, sem.save, sem.cell); };
    CHECK(!seen());
    p.prepare(semaphore_call);
    p.refuse(sem.pc, semaphore_call); // spent even before the first observation
    // A trusted store label is only metadata for the real RAM observer.
    CHECK(p.ram.store({sem.save, 5, Site::whole_instruction}, sem.cell, a) == Status::ok);
    CHECK(seen() && !p.mutexes->witnessed(p.ram, thread, sem.pc, sem.save, sem.cell));
    p.environment.input.thread_id = thread + 1;
    p.refuse(other.pc, semaphore_call);
    p.prepare(mutex_call);
    p.refuse(mutex.pc, mutex_call);
    CHECK(seen());
    p.environment.input.thread_id = thread;
    const auto b = p.issue(mutex.pc, mutex_call, mutex.cell);
    CHECK(b != a && seen());
    CHECK(p.ram.store({mutex.save, 5, Site::whole_instruction}, mutex.cell, b) == Status::ok);
    CHECK(p.mutexes->witnessed(p.ram, thread, mutex.pc, mutex.save, mutex.cell));
    CHECK(!p.mutexes->witnessed_semaphore(p.ram, thread, mutex.pc, mutex.save, mutex.cell));
    p.put(sem.cell, a); // same bits, different store origin
    CHECK(!seen());
    p.prepare(semaphore_call);
    p.ram = GuestMemory(p.ram);
    CHECK(!p.mutexes->witnessed(p.ram, thread, mutex.pc, mutex.save, mutex.cell));
    p.refuse(other.pc, semaphore_call); // unused tuple, same address, replacement epoch
}
} // namespace

int main() {
    const auto first = exact_frame(semaphore_call, sem.pc, sem.cell, 16);
    exact_frame(semaphore_call, other.pc, other.cell, 16); // positive control for thread and epoch refusals
    exact_frame(mutex_call, mutex.pc, mutex.cell, 12);
    preflight(first);
    provenance();
}
