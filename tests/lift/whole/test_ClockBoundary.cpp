// Synthetic guest memory only; every address and value below is invented.
#include "clock_boundary.hpp"

#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <span>

namespace {
using namespace whole;

constexpr u32 page = GuestMemory::page_size;
constexpr u32 text = 0x1000, stack = 0x10000, stack_top = stack + page;
constexpr u32 argument_slot = stack_top - 0x40;
constexpr u32 data = 0x20000, data_end = data + 2 * page;   // next page is unmapped
constexpr u32 read_only = 0x30000;
constexpr u32 top_page = 0xfffff000, last_word = 0xfffffffc;
constexpr u8 filler = 0xa5;
constexpr Site call_site{0x1111, 6, 0};
constexpr Site probe{0x1200, 1, Site::whole_instruction};

constexpr LocalInput sample{
    .filetime = 0x01dc'7856'3412'f0deULL,
    .ticks_ms = 0x0000'0003'8000'0005ULL,
    .counter = 0x0000'0009'fedc'ba98ULL,
    .frequency = 0x0000'0001'0098'9680ULL,
    .process_id = 0x1234,
    .thread_id = 0x5678,
};

void check(bool ok, const char* what) {
    if (ok) return;
    std::fprintf(stderr, "FAIL: %s\n", what);
    std::exit(1);
}

struct World {
    Machine machine{{}, text, text + page, stack, stack_top, 100};
    Environment environment{sample, 0, 0};

    explicit World(u32 argument) {
        std::array<u8, page> fill;
        fill.fill(filler);
        map(stack, GuestMemory::Rights::read_write, fill);
        map(data, GuestMemory::Rights::read_write, fill);
        map(data + page, GuestMemory::Rights::read_write, fill);
        map(read_only, GuestMemory::Rights::read, fill);
        map(top_page, GuestMemory::Rights::read_write, fill);
        for (unsigned i = 0; i < 4; ++i)
            machine.regs.gpr[esp + i] = static_cast<u8>(argument_slot >> (8 * i));
        check(machine.ram.store(probe, argument_slot, argument) == Status::ok, "argument setup");
    }

    void map(u32 base, GuestMemory::Rights rights, std::span<const u8> bytes) {
        check(machine.ram.map_page(probe, base, rights, bytes) == Status::ok, "page setup");
    }

    u8 byte(u32 address) {
        u8 value{};
        check(machine.ram.load(probe, address, value) == Status::ok, "byte probe");
        return value;
    }

    // Every mapped non-stack byte except [begin, begin + size) must be filler.
    void only_changed(u32 begin, u32 size, const char* what) {
        for (u32 at = data; at < data_end; ++at)
            if (at < begin || at - begin >= size) check(byte(at) == filler, what);
        for (const u32 base : {read_only, top_page})
            for (u32 offset = 0; offset < page; ++offset) check(byte(base + offset) == filler, what);
    }

    void bytes(u32 address, std::span<const u8> expected, const char* what) {
        for (u32 i = 0; i < expected.size(); ++i) check(byte(address + i) == expected[i], what);
    }
};

void returns(World& world, Service service, u32 expected, const char* what) {
    const auto before = world.machine.regs.gpr;
    Frame frame(world.machine, world.environment, call_site);
    clock_service(frame, service, world.environment.input);
    check(frame.has_result() && frame.result() == expected, what);
    check(world.machine.regs.gpr == before, "service left register commit to the parent");
}

void returns_void(World& world, Service service, const char* what) {
    const auto before = world.machine.regs.gpr;
    Frame frame(world.machine, world.environment, call_site);
    clock_service(frame, service, world.environment.input);
    check(!frame.has_result(), what);
    check(world.machine.regs.gpr == before, "service left register commit to the parent");
}

// The fault type belongs to service.hpp. Every caller differs from an accepted
// control in one input, so the refusal is attributable to that input.
void refuses(World& world, Service service, const char* what) {
    Frame frame(world.machine, world.environment, call_site);
    bool refused = false;
    try {
        clock_service(frame, service, world.environment.input);
    } catch (...) {
        refused = true;
    }
    check(refused, what);
    check(!frame.has_result(), "refusal set a result");
    world.only_changed(data, 0, "refusal changed guest memory");
}

void values() {
    constexpr std::array<u8, 8> filetime{0xde, 0xf0, 0x12, 0x34, 0x56, 0x78, 0xdc, 0x01};
    constexpr std::array<u8, 8> counter{0x98, 0xba, 0xdc, 0xfe, 0x09, 0, 0, 0};
    constexpr std::array<u8, 8> frequency{0x80, 0x96, 0x98, 0x00, 0x01, 0, 0, 0};
    // Aligned, unaligned, page-crossing and final mapped destinations.
    for (const u32 out : {data + 0x20, data + 0x21, data + page - 3, data_end - 8}) {
        World time(out);
        returns_void(time, Service::system_filetime, "FILETIME has no result");
        time.bytes(out, filetime, "FILETIME low dword precedes high dword");
        time.only_changed(out, 8, "FILETIME writes exactly eight bytes");

        World count(out);
        returns(count, Service::performance_counter, 1, "counter returns TRUE");
        count.bytes(out, counter, "counter bytes");
        count.only_changed(out, 8, "counter writes exactly eight bytes");

        World rate(out);
        returns(rate, Service::performance_frequency, 1, "frequency returns TRUE");
        rate.bytes(out, frequency, "frequency bytes");
        rate.only_changed(out, 8, "frequency writes exactly eight bytes");
    }
    // Services without parameters must ignore whatever the caller's stack holds.
    World plain(0);
    returns(plain, Service::process_id, 0x1234, "process id");
    returns(plain, Service::thread_id, 0x5678, "thread id");
    returns(plain, Service::tick_count, 0x80000005, "tick count is modulo 2^32");
    plain.only_changed(data, 0, "value-only services do not write");
}

void startup_layout() {
    std::array<u8, 68> expected{};
    expected[0] = 68;
    for (const u32 out : {data + 0x40, data + page - 0x2e, data_end - 68}) {
        World world(out);
        returns_void(world, Service::startup_info, "startup info has no result");
        world.bytes(out, expected, "startup record: cb and no supplied attributes");
        world.only_changed(out, 68, "startup info writes exactly 68 bytes");
    }
}

// The caller resamples between calls; the service must not latch or advance.
void sampling() {
    World world(data);
    for (const std::uint64_t now : {std::uint64_t{0}, std::uint64_t{7}, std::uint64_t{7}, std::uint64_t{0x1'0000'0000}}) {
        world.environment.input.counter = now;
        returns(world, Service::performance_counter, 1, "resampled counter");
        std::uint64_t seen{};
        check(world.machine.ram.load(probe, data, seen) == Status::ok && seen == now, "counter follows input");
        check(world.environment.input.counter == now, "service does not advance its input");
    }
    world.environment.input.ticks_ms = 0;
    returns(world, Service::tick_count, 0, "zero tick in a sampled record");
}

void missing_inputs() {
    constexpr std::uint64_t negative = std::uint64_t{1} << 63;
    const auto refuse = [](Service service, auto change, const char* what) {
        World world(data);
        change(world.environment.input);
        refuses(world, service, what);
    };
    refuse(Service::system_filetime, [](LocalInput& in) { in.filetime = 0; }, "missing time");
    refuse(Service::system_filetime, [](LocalInput& in) { in.filetime = negative; }, "negative time");
    refuse(Service::process_id, [](LocalInput& in) { in.process_id = 0; }, "missing process id");
    refuse(Service::thread_id, [](LocalInput& in) { in.thread_id = 0; }, "missing thread id");
    refuse(Service::tick_count, [](LocalInput& in) { in.ticks_ms = in.filetime = 0; }, "unsampled ticks");
    refuse(Service::performance_counter, [](LocalInput& in) { in.frequency = 0; }, "counter without unit");
    refuse(Service::performance_counter, [](LocalInput& in) { in.counter = negative; }, "negative counter");
    refuse(Service::performance_frequency, [](LocalInput& in) { in.frequency = 0; }, "missing frequency");
    refuse(Service::performance_frequency, [](LocalInput& in) { in.frequency = negative; }, "negative frequency");
    refuse(Service::memory_set, [](LocalInput&) {}, "foreign service");
}

void bad_destinations() {
    for (const Service service : {Service::system_filetime, Service::performance_counter,
                                  Service::performance_frequency, Service::startup_info})
        // Null, read-only, one byte short at an unmapped page, and address wrap.
        for (const u32 out : {u32{0}, read_only, data_end - 7, last_word}) {
            World world(out);
            refuses(world, service, "bad destination");
        }
}

} // namespace

int main() {
    values();
    startup_layout();
    sampling();
    missing_inputs();
    bad_destinations();
    std::puts("clock_boundary: ok");
}
