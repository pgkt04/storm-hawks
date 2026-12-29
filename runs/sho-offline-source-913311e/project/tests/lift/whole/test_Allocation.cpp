#include "allocation.hpp"

#include <cstdio>
#include <cstdlib>

namespace whole {
LocalInput sample_input() { std::abort(); }
}

namespace {
using namespace whole;
constexpr u32 low = 0x10000, high = 0x11000, pre = high - 4 - 0x170;
constexpr u32 array_site = 0x401212;
constexpr Site site{0x401010, 1, Site::whole_instruction};
constexpr CallEdge edges[]{{site.va, 0x401020, site.va + 5}};

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

struct Fixture : Client {
    Fixture() : Client(edges, 0x401000, 0x900000, low, high, 50) {
        static constexpr StorageRule rules[]{
            {0x402000, 0x31, Service::allocate_array}, {0x402100, 0, Service::release_new},
            {0x402200, 0, Service::release_array}, {0x41f14f, 0x31138, Service::allocate_new},
            {0x62317e, 0x200, Service::allocate_new}, {0x811b82, 0x30, Service::allocate_new}};
        storage = rules;
        stack = {low, high};
        CHECK(ram.map_page(site, low, GuestMemory::Rights::read_write) == Status::ok);
        const auto& edge = edges[0];
        CHECK(policy.call(CallKind::direct, edge.site, edge.target, edge.resume, high).status == CallStatus::ok);
        Step setup(*this, site.va, 1);
        setup.put(esp, 4, pre);
        setup.store(high - 4, 4, edge.resume);
        setup.retire();
    }
    u32 get(u32 address) {
        u32 word;
        CHECK(ram.load(site, address, word) == Status::ok);
        return word;
    }
    void argument(u32 n) { CHECK(ram.store(site, pre, n) == Status::ok); }
    void refused(u32 pc, Service service) {
        const auto before = regs.gpr;
        auto budget = remaining;
        CHECK(ram.store(site, pre-4, u32{123}) == Status::ok);
        try {
            local_call(*this, pc, service);
            std::abort();
        } catch (const Blocked& error) {
            CHECK(error.site == pc && regs.gpr == before && remaining == budget && get(pre-4) == 123);
        }
        u8 b;
        CHECK(ram.load(site, GuestHeap::base, b) == GuestMemory::unmapped);
    }
    void reserve(u32 pc, Service service, u32 n) {
        argument(n);
        local_call(*this, pc, service);
        Step state(*this, site.va, 1);
        const auto ptr = u32(state.reg(0, 4));
        CHECK(ptr && get(pre-4) == pc + 5 && get(pre) == n && state.reg(esp, 4) == pre);
        CHECK(policy.depth() == 1 && get(high-4) == edges[0].resume);
        const auto origin = service == Service::allocate_array ? GuestHeap::cpp_array_origin : GuestHeap::cpp_scalar_origin;
        CHECK(GuestHeap::live_scalar_size(ram, ptr) == (service == Service::allocate_new ? n : 0));
        CHECK(GuestHeap::live_scalar_size(ram, ptr + 1) == 0);
        CHECK(GuestHeap::release(ram, site, ptr) == origin);
        u8 value = 0x5e;
        CHECK(ram.load(site, ptr + n - 1, value) == GuestMemory::uninitialized && value == 0x5e);
        CHECK(ram.store(site, ptr+n, u8{1}) == GuestMemory::denied);
        CHECK(ram.store(site, ptr+n-1, u8{2}) == Status::ok);
        CHECK(ram.load(site, ptr+n-1, value) == Status::ok && value == 2);
    }
};
} // namespace

int main() {
    for (auto [pc, size] : {std::pair{0x811b82u, 0x30u}, std::pair{0x62317eu, 0x200u},
                            std::pair{0x41f14fu, 0x31138u}}) {
        Fixture m;
        m.argument(size+1);
        m.refused(pc, Service::allocate_new);
        m.argument(size);
        m.refused(pc, Service::allocate_array);
        m.refused(pc+1, Service::allocate_new);
        m.reserve(pc, Service::allocate_new, size);
    }
    for (bool array : {false, true}) {
        Fixture m;
        const auto allocate = array ? Service::allocate_array : Service::allocate_new;
        const auto release = array ? Service::release_array : Service::release_new;
        const auto pc = array ? 0x402200u : 0x402100u;
        const auto size = array ? 0x31u : 0x30u;
        const auto call = array ? 0x402000u : 0x811b82u;
        m.argument(size + 1);
        m.refused(call, allocate);
        m.reserve(call, allocate, size);
        const auto ptr = u32(Step(m, site.va, 1).reg(0, 4));
        m.argument(ptr);
        const auto budget = m.remaining;
        try { local_call(m, pc+1, release); std::abort(); } catch (const Blocked&) {}
        try { local_call(m, pc, array ? Service::release_new : Service::release_array); std::abort(); }
        catch (const Blocked&) {}
        CHECK(m.remaining == budget && m.get(pre-4) == call+5 && GuestHeap::storage_remaining(m.ram, ptr) == size);
        local_call(m, pc, release);
        CHECK(m.remaining == budget-1 && m.get(pre-4) == pc+5 && m.get(pre) == ptr);
        CHECK(GuestHeap::storage_remaining(m.ram, ptr) == 0 && (m.regs.gpr_known & 0xfff) == 0);
        CHECK(GuestHeap::live_scalar_size(m.ram, ptr) == 0);
        CHECK(Step(m, pc, 1).reg(esp, 4) == pre);
        try { local_call(m, pc, release); std::abort(); }
        catch (const Fault& fault) { CHECK(fault.memory == GuestHeap::retired_origin); }
        CHECK(m.remaining == budget-1 && m.get(pre-4) == pc+5);
    }
    for (const u32 count : {1u, 2u, 259u, 260u}) {
        Fixture m;
        for (u32 i = 0; i < count - 1; ++i)
            CHECK(m.ram.store(site, pre + 0x68 + i, u8{65}) == Status::ok);
        CHECK(m.ram.store(site, pre + 0x16c, u32{0xfeed1234}) == Status::ok);
        for (u32 invalid : {0u, count - 1, count + 1, 261u, UINT32_MAX}) {
            m.argument(invalid);
            m.refused(array_site, Service::allocate_array);
        }
        m.reserve(array_site, Service::allocate_array, count);
        CHECK(m.get(pre + 0x16c) == 0xfeed1234);
    }
}
