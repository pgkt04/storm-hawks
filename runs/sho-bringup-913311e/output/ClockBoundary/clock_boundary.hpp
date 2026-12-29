#pragma once

#include "service.hpp"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>

namespace whole {
namespace clock_boundary {

// FILETIME and LARGE_INTEGER are signed 64-bit quantities to their consumers.
inline constexpr std::uint64_t signed_limit = std::numeric_limits<std::int64_t>::max();
inline constexpr u32 win32_true = 1;

// STARTUPINFOA as laid out for x86. Pointers and handles are guest u32 values.
// Offline launch supplies no attributes: flags == 0 marks the geometry, show
// command and standard handles as absent, and null pointers name no strings.
struct StartupInfoA {
    u32 cb = sizeof(StartupInfoA);
    u32 reserved = 0;
    u32 desktop = 0;
    u32 title = 0;
    u32 x = 0;
    u32 y = 0;
    u32 x_size = 0;
    u32 y_size = 0;
    u32 x_count_chars = 0;
    u32 y_count_chars = 0;
    u32 fill_attribute = 0;
    u32 flags = 0;
    u16 show_window = 0;
    u16 reserved2_bytes = 0;
    u32 reserved2 = 0;
    u32 standard_input = 0;
    u32 standard_output = 0;
    u32 standard_error = 0;
};
static_assert(sizeof(StartupInfoA) == 0x44);
static_assert(offsetof(StartupInfoA, flags) == 0x2c);
static_assert(offsetof(StartupInfoA, show_window) == 0x30);
static_assert(offsetof(StartupInfoA, standard_error) == 0x40);

inline constexpr auto startup_record =
    std::bit_cast<std::array<u8, sizeof(StartupInfoA)>>(StartupInfoA{});

} // namespace clock_boundary

// Publishes values already sampled into Environment::input; never samples a clock.
// Each case checks its input, then performs at most one guest write, then sets EAX.
// The two void services set no result: their EAX is unspecified.
inline void clock_service(Frame& frame, Service service) {
    using namespace clock_boundary;
    const LocalInput& input = frame.environment.input;
    switch (service) {
    case Service::system_filetime:
        if (input.filetime == 0 || input.filetime > signed_limit)
            frame.reject("system time was not supplied or is out of range");
        frame.put64(frame.arg(0), input.filetime);
        return;
    case Service::process_id:
        if (input.process_id == 0) frame.reject("process id was not supplied");
        frame.set_result(input.process_id);
        return;
    case Service::thread_id:
        if (input.thread_id == 0) frame.reject("thread id was not supplied");
        frame.set_result(input.thread_id);
        return;
    case Service::tick_count:
        // Zero is a legal tick value, but not in a record that was never sampled.
        if (input.ticks_ms == 0 && input.filetime == 0) frame.reject("tick count was not supplied");
        // GetTickCount is defined modulo 2^32 milliseconds.
        frame.set_result(static_cast<u32>(input.ticks_ms));
        return;
    case Service::performance_counter:
        // Zero is a legal count, but a count without a frequency has no unit.
        if (input.frequency == 0 || input.frequency > signed_limit || input.counter > signed_limit)
            frame.reject("performance counter was not supplied or is out of range");
        frame.put64(frame.arg(0), input.counter);
        frame.set_result(win32_true);
        return;
    case Service::performance_frequency:
        if (input.frequency == 0 || input.frequency > signed_limit)
            frame.reject("performance frequency was not supplied or is out of range");
        frame.put64(frame.arg(0), input.frequency);
        frame.set_result(win32_true);
        return;
    case Service::startup_info:
        frame.write(frame.arg(0), startup_record);
        return;
    default:
        frame.reject("not a clock or startup service");
    }
}

} // namespace whole
