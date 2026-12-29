// Synthetic service-frame fixtures only: no client image, row, or operation is executed.
#include "scale_storage.hpp"

#include <cstdio>
#include <cstdlib>

namespace whole {
LocalInput sample_input() { std::abort(); }
}

namespace {
using namespace whole;
namespace scaled = whole::scale_storage;
constexpr u32 low = 0x12000, high = low + 4096, sp = low + 512;
constexpr u32 saved = 0xabcd1234;
constexpr Site setup{0x405000, 1, Site::whole_instruction};
constexpr CallEdge edges[]{{scaled::entry_call, scaled::owner, scaled::entry_resume},
                           {0x680000, scaled::owner, 0x680005},
                           {scaled::entry_call, 0x761000, scaled::entry_resume}};
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); std::abort(); } } while (false)

struct Fixture : Client {
    explicit Fixture(const CallEdge* edge = &edges[0], u32 slot = sp + 16, u32 top = high)
        : Client(edges, 0x400000, 0x900000, low, top, 50) {
        CHECK(ram.map_page(setup, low, GuestMemory::Rights::read_write) == Status::ok);
        if (edge) {
            CHECK(policy.call(CallKind::direct, edge->site, edge->target, edge->resume, slot + 4).status == CallStatus::ok);
            callers[0] = scaled::caller;
        }
        put(sp-4, saved);
        put(sp+16, scaled::entry_resume);
        put(sp+24, 0);
        setup_count(7, 28);
    }
    void setup_count(u32 count, u32 extent) {
        put(sp, extent);
        put(sp+20, count);
        Step s(*this, setup.va, setup.length);
        s.put(esp, 4, sp);
        s.put(0, 4, 0x11223344);
        s.put(4, 4, count);
        s.put(8, 4, extent);
        s.put(28, 4, count);
        s.set_flag(512, 1);
        s.retire();
    }
    void put(u32 va, u32 value) { CHECK(ram.store(setup, va, value) == Status::ok); }
    u32 get(u32 va) {
        u32 value;
        CHECK(ram.load(setup, va, value) == Status::ok);
        return value;
    }
    void reg(unsigned off, u32 value) {
        Step s(*this, setup.va, setup.length);
        s.put(off, 4, value);
        s.retire();
    }
    void forget(u32 address) { CHECK(ram.store_partial(setup, address, {}, 4) == Status::ok); }
    void refused(Stop why = Stop::unsupported, Status mem = Status::ok,
                 Service service = Service::allocate_new, u32 pc = scaled::call_site) {
        const auto before = regs;
        const auto steps = remaining, calls = policy.remaining();
        const auto depth = policy.depth();
        try { local_call(*this, pc, service); std::abort(); }
        catch (const Blocked& e) { CHECK(why == Stop::unsupported && e.site == pc); }
        catch (const Fault& e) { CHECK(why != Stop::unsupported && e.pc == pc && e.reason == why && e.memory == mem); }
        CHECK(remaining == steps && policy.remaining() == calls && policy.depth() == depth);
        CHECK(regs.gpr == before.gpr && regs.gpr_known == before.gpr_known && regs.flags == before.flags);
        CHECK(regs.known.defined(512) && get(sp-4) == saved);
        CHECK(GuestHeap::storage_remaining(ram, GuestHeap::base) == 0);
        u8 value;
        CHECK(ram.load(setup, GuestHeap::base, value) == GuestMemory::unmapped);
    }
};

void successful(u32 count) {
    Fixture m;
    const u32 bytes = count * 4;
    m.setup_count(count, bytes);
    const auto budget = m.remaining, calls = m.policy.remaining();
    local_call(m, scaled::call_site, Service::allocate_new);
    Step state(m, setup.va, setup.length);
    const auto ptr = u32(state.reg(0, 4));
    CHECK(ptr != 0 && GuestHeap::storage_remaining(m.ram, ptr) == bytes);
    CHECK(GuestHeap::release_new_array_storage(m.ram, setup, ptr) == GuestHeap::cpp_scalar_origin);
    u8 marker = 0x54;
    CHECK(m.ram.load(setup, ptr + bytes - 1, marker) == GuestMemory::uninitialized && marker == 0x54);
    CHECK(m.ram.store(setup, ptr + bytes, marker) == GuestMemory::denied);
    CHECK(m.ram.store(setup, ptr + bytes - 1, marker) == Status::ok);
    CHECK(m.get(sp-4) == scaled::call_site + 5 && m.get(sp) == bytes && m.get(sp+16) == scaled::entry_resume);
    CHECK(m.get(sp+20) == count && m.get(sp+24) == 0 && state.reg(esp, 4) == sp && state.reg(28, 4) == count);
    CHECK((m.regs.gpr_known & 0xfff) == 0xf && !m.regs.known.defined(512));
    CHECK(m.remaining == budget-1 && m.policy.remaining() == calls && m.policy.depth() == 1);
}
} // namespace

int main() {
    for (u32 n : {1u, 7u, 1030u}) successful(n);
    { Fixture m; m.setup_count(0, 0); m.refused(); }
    { Fixture m; m.setup_count(0x40000001u, 4); m.refused(); } // wrapped low dword would match
    { Fixture m; m.setup_count(GuestHeap::arena_bytes / 4 + 1, GuestHeap::arena_bytes + 4);
      m.refused(Stop::memory, GuestHeap::exhausted); }
    { Fixture m(nullptr); m.refused(); }
    { Fixture m(&edges[1]); m.put(sp+16, u32(edges[1].resume)); m.refused(); }
    { Fixture m(&edges[2]); m.refused(); }
    { Fixture m(&edges[0], sp+20); m.refused(); }
    { Fixture m(&edges[0], sp+16, sp+24); m.refused(); } // second caller word exceeds shadow ceiling, RAM exists
    { Fixture m; m.callers[0] ^= 1; m.refused(); }
    { Fixture m; const auto hold = m.policy.hold_return(); CHECK(m.policy.holds(hold)); m.refused(); }
    { Fixture m; m.put(sp+16, scaled::entry_resume+1); m.refused(); }
    { Fixture m; m.put(sp+24, 1); m.refused(); }
    { Fixture m; m.put(sp+20, 9); m.refused(); }
    { Fixture m; m.put(sp, 29); m.refused(); }
    { Fixture m; m.reg(28, 8); m.refused(); }
    { Fixture m; m.reg(4, 8); m.refused(); }
    { Fixture m; m.reg(8, 29); m.refused(); }
    for (unsigned byte : {4u, 9u, 30u}) {
        Fixture m; m.regs.gpr_known &= ~(u32{1} << byte); m.refused(Stop::undefined_gpr);
    }
    for (u32 offset : {0u, 16u, 20u, 24u}) {
        Fixture m; m.forget(sp+offset); m.refused(Stop::memory, GuestMemory::uninitialized);
    }
    { Fixture m; m.refused(Stop::unsupported, Status::ok, Service::allocate_array); }
    { Fixture m; m.refused(Stop::unsupported, Status::ok, Service::allocate_new, scaled::call_site+1); }
}
