// Synthetic only. Link with whole/service.cpp and whole/program.cpp, never local_input.cpp:
// sample_input() below replays invented readings, so no host clock or process id is read.
#include "clock_units.hpp"
#include "service.hpp"

#include <array>
#include <cstdio>
#include <limits>
#include <span>

using namespace whole;

namespace {
std::span<const LocalInput> script;
std::size_t samples;
}

namespace whole {
// One reading per call; the last one repeats, which models a frozen clock.
LocalInput sample_input() {
    const auto at = samples < script.size() ? samples : script.size() - 1;
    ++samples;
    return script[at];
}
}

namespace {
namespace units = whole::clock_units;
using std::chrono::microseconds, std::chrono::milliseconds, std::chrono::nanoseconds, std::chrono::seconds;

// Published constants, independent of the conversion's own epoch arithmetic.
static_assert(units::filetime(seconds{0}) == 116'444'736'000'000'000ULL);
static_assert(units::filetime(seconds{-11'644'473'600}) == 0);
static_assert(units::filetime(microseconds{1}) - units::filetime(microseconds{0}) == 10);
static_assert(units::filetime(seconds{951'782'400}) == 125'962'560'000'000'000ULL);  // 2000-02-29
static_assert(units::counter(seconds{1}) == units::counter_frequency);
static_assert(units::counter(milliseconds{1}) * 1000 == units::counter_frequency);
static_assert(units::counter(nanoseconds{99}) == 0 && units::counter(nanoseconds{100}) == 1);
static_assert(units::counter(nanoseconds::max()) <= std::uint64_t(std::numeric_limits<std::int64_t>::max()));

constexpr bool never_decreases() {
    for (const std::int64_t base : {std::int64_t{0}, std::int64_t{4'294'967'296} * 100, std::int64_t{1} << 53}) {
        auto previous = units::counter(nanoseconds{base});
        for (std::int64_t step = 1; step <= 1000; ++step) {
            const auto now = units::counter(nanoseconds{base + step});
            if (now < previous || now - previous > 1) return false;
            previous = now;
        }
    }
    return true;
}
static_assert(never_decreases());

// Low-word signed delta. Three seconds is representable here but not at 1 ns per count.
constexpr std::int32_t narrow(std::uint64_t from, std::uint64_t to) {
    return static_cast<std::int32_t>(static_cast<u32>(to) - static_cast<u32>(from));
}
constexpr std::uint64_t near_wrap = 0xffff'fff0ULL;
static_assert(narrow(near_wrap, near_wrap + units::counter(seconds{3})) == 30'000'000);
static_assert(narrow(near_wrap, near_wrap + 3'000'000'000ULL) < 0);

constexpr u32 entry = 0x1100, stack_lo = 0x3000, stack_hi = 0x5000, top = 0x4000, data = 0x8000;
constexpr Site setup{entry, 1, Site::whole_instruction};

LocalInput reading(std::uint64_t counter, std::uint64_t ticks = 1, std::uint64_t filetime = 1) {
    LocalInput result{};
    result.filetime = filetime;
    result.ticks_ms = ticks;
    result.counter = counter;
    result.frequency = units::counter_frequency;
    result.process_id = 21;
    result.thread_id = 22;
    return result;
}

struct World {
    Client client{std::span<const CallEdge>{}, 0x1000, 0x2000, stack_lo, stack_hi, 1000};

    explicit World(std::span<const LocalInput> readings) {
        script = readings;
        samples = 0;
        initialize_thread(client, stack_lo, stack_hi, entry);
        if (client.ram.map_page(setup, data, GuestMemory::Rights::read_write) != Status::ok)
            throw Fault{Stop::memory, entry};
    }

    template<class T>
    T peek(u32 address) {
        T value{};
        if (client.ram.load(setup, address, value) != Status::ok) throw Fault{Stop::memory, address};
        return value;
    }

    void enter(u32 pointer) {
        Step step(client, entry, 1);
        step.put(esp, 4, pointer);
        step.retire();
    }

    void call(Service service) {
        enter(top);
        if (client.ram.store(setup, top, data) != Status::ok) throw Fault{Stop::memory, top};
        local_call(client, entry, service);
    }

    std::uint64_t output(Service service) {
        call(service);
        return peek<std::uint64_t>(data);
    }

    u32 result(Service service) {
        call(service);
        u32 value = 0;
        for (unsigned i = 0; i < 4; ++i) value |= u32(client.regs.gpr[i]) << (8 * i);
        return value;
    }

    bool refuses(Service service) {
        try {
            local_call(client, entry, service);
        } catch (const Blocked&) {
            return true;
        } catch (const Fault&) {
            return true;
        }
        return false;
    }
};

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); return 1; } } while (false)

int counter_calls() {
    // Zero, a plateau, a low-word carry and a large jump arrive unchanged, one sample per call.
    const std::array readings{reading(0), reading(7), reading(7), reading(0xffff'ffff), reading(0x1'0000'0000),
                              reading(0x7fff'ffff'ffff'ffff)};
    World world(readings);
    for (std::size_t i = 0; i < readings.size(); ++i) {
        CHECK(world.output(Service::performance_counter) == readings[i].counter);
        CHECK(samples == i + 1);
    }
    CHECK(world.output(Service::performance_frequency) == units::counter_frequency);
    return 0;
}

// A caller may poll until two readings differ. Equal readings are legal; only a
// later sample may end the loop, and a frozen source must not look like progress.
int polling() {
    const std::array moving{reading(50), reading(50), reading(50), reading(51)};
    World world(moving);
    const auto first = world.output(Service::performance_counter);
    unsigned polls = 1;
    while (polls < 10 && world.output(Service::performance_counter) == first) ++polls;
    CHECK(polls == 3 && samples == 4);

    const std::array frozen{reading(50)};
    World stuck(frozen);
    for (unsigned i = 0; i < 10; ++i) CHECK(stuck.output(Service::performance_counter) == 50);
    CHECK(samples == 10);
    return 0;
}

int independent_clocks() {
    // Ticks wrap modulo 2^32. Wall time may step back without disturbing the counter.
    const std::array readings{reading(10, 0xffff'ffff, 900), reading(11, 0x1'0000'0000, 900),
                              reading(12, 0x1'0000'0001, 900), reading(13, 0x1'0000'0002, 400),
                              reading(14, 0x1'0000'0003, 400)};
    World world(readings);
    const u32 before = world.result(Service::tick_count);
    const u32 after = world.result(Service::tick_count);
    CHECK(before == 0xffff'ffff && after == 0 && after - before == 1);
    CHECK(world.output(Service::system_filetime) == 900);
    CHECK(world.output(Service::system_filetime) == 400);
    CHECK(world.output(Service::performance_counter) == 14);
    return 0;
}

int sampling_surface() {
    // Constant services and calls refused before the service body never consult the host.
    const std::array readings{reading(1)};
    World world(readings);
    world.call(Service::startup_info);
    CHECK(world.peek<u32>(data) == 0x44 && samples == 0);
    world.enter(top);
    CHECK(world.refuses(Service::command_line) && samples == 0);
    // The thread alone has no command line. Supply a guest-owned, NUL-terminated fixture.
    constexpr u32 line = data + 0x100;
    CHECK(world.client.ram.store(setup, line, u32{'s'}) == Status::ok);
    world.client.environment.command_line_address = line;
    CHECK(world.result(Service::command_line) == line && samples == 0);
    world.enter(top);
    CHECK(world.refuses(Service::string_length) && samples == 0);
    world.enter(stack_hi);
    CHECK(world.refuses(Service::performance_counter) && samples == 0);
    world.enter(top);
    world.client.remaining = 0;
    CHECK(world.refuses(Service::performance_counter) && samples == 0);
    return 0;
}
}

int main() {
    if (counter_calls() || polling() || independent_clocks() || sampling_surface()) return 1;
    std::puts("virtual_time: ok");
}
