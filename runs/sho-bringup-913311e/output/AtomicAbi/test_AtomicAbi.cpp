#include "atomic_abi.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace whole;
using namespace pcode::integer;
using Rights = GuestMemory::Rights;
using Access = GuestMemory::Access;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); std::abort(); } } while (false)

constexpr Site site{0x1111, 6, 0};
constexpr u32 stack_page = 0x3000, arg_base = stack_page + 0x40, data_page = 0x6000;
constexpr u32 destination = data_page + 4, original = 0x80000001u, replacement = 0x7f00beefu;
constexpr auto compare = Service::interlocked_compare_exchange, exchange = Service::interlocked_exchange;

struct Fixture {
    Machine machine{{}, 0x1000, 0x2000, stack_page, stack_page + 2 * GuestMemory::page_size, 32};
    Environment env{};

    Fixture() {
        map(stack_page, Rights::read_write);
        set_sp(arg_base);
    }
    void map(u32 page, Rights rights) { CHECK(machine.ram.map_page(site, page, rights) == Status::ok); }
    void set_sp(u32 sp) {
        Step setup(machine, site.va, 1);
        setup.put(esp, sizeof(sp), sp);
        setup.retire();
    }
    void put(u32 address, u32 word) { CHECK(machine.ram.store(site, address, word) == Status::ok); }
    u32 get(u32 address) {
        u32 word;
        CHECK(machine.ram.load(site, address, word) == Status::ok);
        return word;
    }
    void args(u32 target, u32 next, u32 comparand) {
        put(arg_base, target);
        put(arg_base + 4, next);
        put(arg_base + 8, comparand);
    }
    u32 call(Service service) {
        Frame frame(machine, env, site);
        atomic_service(frame, service);
        CHECK(frame.has_result());
        return frame.result();
    }
    // The public Frame contract specifies refusal, not an exception class. Check
    // the guest fault record separately where the refusal comes from GuestMemory.
    void refused(Service service, Status required_status = Status::ok) {
        Frame frame(machine, env, site);
        try {
            atomic_service(frame, service);
        } catch (const Fault& fault) {
            CHECK(fault.pc == site.va && !frame.has_result());
            if (required_status != Status::ok)
                CHECK(fault.reason == Stop::memory && fault.memory == required_status);
            return;
        } catch (...) {
            CHECK(required_status == Status::ok && !frame.has_result());
            return;
        }
        CHECK(false);
    }
    void memory_fault(Access access, Status status, u32 address) {
        const auto f = machine.ram.last_fault();
        CHECK(f && f->site.va == site.va && f->status == status && f->access == access);
        CHECK(f->address == address && f->failed_at == address);
    }
};

void outcomes() {
    Fixture f;
    f.map(data_page, Rights::read_write);
    f.put(data_page, 0x11223344);
    f.put(destination, original);
    f.put(destination + 4, 0x88776655);
    // Differ only in the high bit: a partial-width compare would write.
    f.args(destination, replacement, original ^ 0x80000000u);
    CHECK(f.call(compare) == original && f.get(destination) == original);
    f.args(destination, replacement, original);
    CHECK(f.call(compare) == original && f.get(destination) == replacement);
    f.args(destination, 0, 0);
    CHECK(f.call(exchange) == replacement && f.get(destination) == 0);
    CHECK(f.get(data_page) == 0x11223344 && f.get(destination + 4) == 0x88776655);

    f.args(destination, replacement, 0);
    f.refused(Service::tick_count);
    CHECK(f.get(destination) == 0);
    for (auto service : {compare, exchange}) {
        f.args(destination + 1, replacement, 0);
        f.refused(service, GuestMemory::bad_alignment);
        CHECK(f.get(destination) == 0 && f.get(destination + 4) == 0x88776655);
    }
}

void rights_and_invalid_addresses() {
    // Zero-initialized read-only word: matching and nonmatching CAS both need
    // write permission; exchange cannot read its old value and then succeed.
    for (u32 comparand : {0u, 1u}) {
        Fixture f;
        f.map(data_page, Rights::read);
        f.args(destination, replacement, comparand);
        f.refused(compare);
        f.memory_fault(Access::store, GuestMemory::denied, destination);
        CHECK(f.get(destination) == 0);
    }
    Fixture read_only;
    read_only.map(data_page, Rights::read);
    read_only.args(destination, replacement, 0);
    read_only.refused(exchange);
    read_only.memory_fault(Access::store, GuestMemory::denied, destination);
    CHECK(read_only.get(destination) == 0);

    for (auto service : {compare, exchange}) {
        Fixture unreadable;
        unreadable.map(data_page, Rights::write);
        unreadable.args(destination, replacement, original);
        unreadable.refused(service);
        unreadable.memory_fault(Access::load, GuestMemory::denied, destination);

        Fixture unmapped;
        constexpr u32 missing_page = data_page + GuestMemory::page_size;
        unmapped.args(missing_page, replacement, 0);
        unmapped.refused(service);
        unmapped.memory_fault(Access::load, GuestMemory::unmapped, missing_page);
    }
}

void two_word_argument_boundary() {
    Fixture f;
    constexpr u32 end = stack_page + GuestMemory::page_size;
    constexpr u32 last_page = 0xfffff000u, last_word = 0xfffffffcu;
    f.map(last_page, Rights::read_write);
    f.put(last_word, original);
    f.set_sp(end - 8);
    f.put(end - 8, last_word);
    f.put(end - 4, replacement);
    // Adjacent arg2 is unmapped. CAS faults without publishing anything; exchange
    // must not fetch arg2. Last aligned guest dword has all four bytes in range.
    f.refused(compare);
    f.memory_fault(Access::load, GuestMemory::unmapped, end);
    CHECK(f.get(last_word) == original);
    CHECK(f.call(exchange) == original && f.get(last_word) == replacement);
}
}  // namespace

int main() {
    outcomes();
    rights_and_invalid_addresses();
    two_word_argument_boundary();
}
